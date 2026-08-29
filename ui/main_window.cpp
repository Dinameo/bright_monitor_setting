#include "main_window.h"
#include "../monitor/monitor_control.h"

#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QSlider>
#include <QLabel>
#include <QProcess>
#include <QRegularExpression>
#include <QPushButton>
#include <QComboBox>
#include <QStringList>
#include <QDir>
#include <QFile>
#include <QTextStream>

// =====================================================
// Detect monitors
// =====================================================

void MainWindow::detectMonitors()
{
    devices_combobox->clear();


    // =================================================
    // 1. Detect external monitors with ddcutil
    // =================================================

    QProcess process;

    process.start(
        "ddcutil",
        {
            "detect"
        }
    );

    if (process.waitForFinished(3000))
    {
        QString output =
            process.readAllStandardOutput();

        QStringList lines =
            output.split('\n');

        int currentBus = -1;
        QString currentModel;
        QString currentConnector;
        bool validDisplay = false;

        for (const QString &line : lines)
        {
            QString trimmed =
                line.trimmed();


            // -----------------------------------------
            // New valid display
            // -----------------------------------------

            if (trimmed.startsWith("Display "))
            {
                currentBus = -1;
                currentModel.clear();
                currentConnector.clear();

                validDisplay = true;

                continue;
            }


            // -----------------------------------------
            // Invalid display
            //
            // It is the laptop display, so we do NOT
            // add it as a ddc monitor here.
            // We add the laptop display separately
            // using /sys/class/backlight below.
            // -----------------------------------------

            if (trimmed == "Invalid display")
            {
                validDisplay = false;

                continue;
            }


            if (!validDisplay)
                continue;


            // -----------------------------------------
            // I2C bus
            // -----------------------------------------

            QRegularExpression busRegex(
                R"(I2C bus:\s*/dev/i2c-(\d+))"
            );

            QRegularExpressionMatch busMatch =
                busRegex.match(trimmed);

            if (busMatch.hasMatch())
            {
                currentBus =
                    busMatch.captured(1).toInt();

                continue;
            }


            // -----------------------------------------
            // DRM connector
            // -----------------------------------------

            QRegularExpression connectorRegex(
                R"(DRM connector:\s+(.+))"
            );

            QRegularExpressionMatch connectorMatch =
                connectorRegex.match(trimmed);

            if (connectorMatch.hasMatch())
            {
                currentConnector =
                    connectorMatch.captured(1).trimmed();

                continue;
            }


            // -----------------------------------------
            // Model
            // -----------------------------------------

            QRegularExpression modelRegex(
                R"(Model:\s*(.*))"
            );

            QRegularExpressionMatch modelMatch =
                modelRegex.match(trimmed);

            if (modelMatch.hasMatch())
            {
                currentModel =
                    modelMatch.captured(1).trimmed();

                continue;
            }


            // -----------------------------------------
            // Add external monitor
            // -----------------------------------------

            if (
                currentBus >= 0 &&
                !currentModel.isEmpty() &&
                !currentConnector.isEmpty()
            )
            {
                devices_combobox->addItem(
                    currentModel,
                    QString(
                        "ddc:%1"
                    ).arg(currentBus)
                );

                currentBus = -1;
                currentModel.clear();
                currentConnector.clear();
            }
        }
    }


    // =================================================
    // 2. Detect laptop backlight
    // =================================================

    QDir backlightDir(
        "/sys/class/backlight"
    );

    QStringList backlights =
        backlightDir.entryList(
            QDir::Dirs |
            QDir::NoDotAndDotDot
        );


    for (const QString &backlight : backlights)
    {
        QString path =
            backlightDir.absoluteFilePath(
                backlight
            );

        devices_combobox->addItem(
            "Laptop Display",
            "backlight:" + path
        );
    }
}


// =====================================================
// Monitor changed
// =====================================================

void MainWindow::onMonitorChanged(int index)
{
    if (index < 0)
        return;

    QString target =
        devices_combobox->itemData(index).toString();

    monitor->setTarget(target);

    int value =
        monitor->getBrightness();

    if (value >= 0)
    {
        bright_value = value;

        slider_bright->blockSignals(true);

        slider_bright->setValue(value);

        slider_bright->blockSignals(false);

        bright_slider_value_label->setText(
            QString::number(value)
        );
    }
    else
    {
        bright_slider_value_label->setText(
            "--"
        );
    }

    int contrast =
        monitor->getContrast();

    if (contrast >= 0)
    {
        contrast_value = contrast;

        slider_contrast->blockSignals(true);

        slider_contrast->setValue(
            contrast
        );

        slider_contrast->blockSignals(false);

        contrast_slider_value_label->setText(
            QString::number(contrast)
        );
    }
    else
    {
        contrast_slider_value_label->setText(
            "--"
        );
    }

    int volume =
        monitor->getVolume();

    if (volume >= 0)
    {
        volume_value = volume;

        slider_volume->blockSignals(true);

        slider_volume->setValue(
            volume
        );

        slider_volume->blockSignals(false);

        volume_slider_value_label->setText(
            QString::number(volume)
        );
    }
    else
    {
        volume_slider_value_label->setText(
            "--"
        );
    }
}


// =====================================================
// Slider
// =====================================================

void MainWindow::onSliderBrightChanged(int value)
{
    bright_value = value;

    bright_slider_value_label->setText(
        QString::number(value)
    );
}


// =====================================================
// Apply
// =====================================================

void MainWindow::onButtonBrightApplyClicked()
{
    bool success =
        monitor->setBrightness(
            bright_value
        );

    if (!success)
    {
        bright_slider_value_label->setText(
            "Error"
        );
    }
}
void MainWindow::onSliderContrastChanged(int value)
{
    contrast_value = value;

    contrast_slider_value_label->setText(
        QString::number(value)
    );
}

void MainWindow::onButtonContrastApplyClicked()
{
    bool success =
        monitor->setContrast(
            contrast_value
        );

    if (!success)
    {
        contrast_slider_value_label->setText(
            "Error"
        );
    }
}

void MainWindow::onSliderVolumeChanged(int value)
{
    volume_value = value;

    volume_slider_value_label->setText(
        QString::number(value)
    );
}

void MainWindow::onButtonVolumeApplyClicked()
{
    bool success =
        monitor->setVolume(
            volume_value
        );

    if (!success)
    {
        volume_slider_value_label->setText(
            "Error"
        );
    }
}

// =====================================================
// Constructor
// =====================================================

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    monitor =
        new MonitorControl();


    // =================================================
    // Central
    // =================================================

    QWidget *central =
        new QWidget(this);

    QVBoxLayout *layout =
        new QVBoxLayout();


    // =================================================
    // Device
    // =================================================

    QWidget *devices_widget =
        new QWidget();

    QVBoxLayout *devices_layout =
        new QVBoxLayout();

    QLabel *devices_label =
        new QLabel();

    devices_label->setText(
        "Monitor"
    );

    devices_combobox =
        new QComboBox();


    devices_layout->addWidget(
        devices_label
    );

    devices_layout->addWidget(
        devices_combobox
    );

    devices_widget->setLayout(
        devices_layout
    );


    // =================================================
    // Brightness
    // =================================================

    QWidget *bright_widget =
        new QWidget();

    QVBoxLayout *bright_layout =
        new QVBoxLayout();


    QLabel *bright_label =
        new QLabel();

    bright_label->setText(
        "Brightness"
    );


    QWidget *bright_slider_widget =
        new QWidget();

    QHBoxLayout *bright_slider_layout =
        new QHBoxLayout();


    slider_bright =
        new QSlider(
            Qt::Horizontal
        );

    slider_bright->setMinimum(0);

    slider_bright->setMaximum(100);


    bright_slider_value_label =
        new QLabel();

    bright_slider_value_label->setMinimumWidth(
        30
    );


    bright_slider_layout->addWidget(
        slider_bright
    );

    bright_slider_layout->addWidget(
        bright_slider_value_label
    );


    bright_slider_widget->setLayout(
        bright_slider_layout
    );


    bright_apply_button =
        new QPushButton();

    bright_apply_button->setText(
        "Apply"
    );


    bright_layout->addWidget(
        bright_label
    );

    bright_layout->addWidget(
        bright_slider_widget
    );

    bright_layout->addWidget(
        bright_apply_button,
        0,
        Qt::AlignRight
    );


    bright_widget->setLayout(
        bright_layout
    );


    // =================================================
    // Contrast
    // =================================================

    QWidget *contrast_widget =
        new QWidget();

    QVBoxLayout *contrast_layout =
        new QVBoxLayout();


    QLabel *contrast_label =
        new QLabel();

    contrast_label->setText(
        "Contrast"
    );


    QWidget *contrast_slider_widget =
        new QWidget();

    QHBoxLayout *contrast_slider_layout =
        new QHBoxLayout();


    slider_contrast =
        new QSlider(
            Qt::Horizontal
        );

    slider_contrast->setMinimum(0);

    slider_contrast->setMaximum(100);


    contrast_slider_value_label =
        new QLabel();

    contrast_slider_value_label->setMinimumWidth(
        30
    );


    contrast_slider_layout->addWidget(
        slider_contrast
    );

    contrast_slider_layout->addWidget(
        contrast_slider_value_label
    );


    contrast_slider_widget->setLayout(
        contrast_slider_layout
    );


    contrast_apply_button =
        new QPushButton();

    contrast_apply_button->setText(
        "Apply"
    );


    contrast_layout->addWidget(
        contrast_label
    );

    contrast_layout->addWidget(
        contrast_slider_widget
    );

    contrast_layout->addWidget(
        contrast_apply_button,
        0,
        Qt::AlignRight
    );


    contrast_widget->setLayout(
        contrast_layout
    );


    // =================================================
    // Volume
    // =================================================

    QWidget *volume_widget =
        new QWidget();

    QVBoxLayout *volume_layout =
        new QVBoxLayout();


    QLabel *volume_label =
        new QLabel();

    volume_label->setText(
        "Volume"
    );


    QWidget *volume_slider_widget =
        new QWidget();

    QHBoxLayout *volume_slider_layout =
        new QHBoxLayout();


    slider_volume =
        new QSlider(
            Qt::Horizontal
        );

    slider_volume->setMinimum(0);

    slider_volume->setMaximum(100);


    volume_slider_value_label =
        new QLabel();

    volume_slider_value_label->setMinimumWidth(
        30
    );


    volume_slider_layout->addWidget(
        slider_volume
    );

    volume_slider_layout->addWidget(
        volume_slider_value_label
    );


    volume_slider_widget->setLayout(
        volume_slider_layout
    );


    volume_apply_button =
        new QPushButton();

    volume_apply_button->setText(
        "Apply"
    );


    volume_layout->addWidget(
        volume_label
    );

    volume_layout->addWidget(
        volume_slider_widget
    );

    volume_layout->addWidget(
        volume_apply_button,
        0,
        Qt::AlignRight
    );


    volume_widget->setLayout(
        volume_layout
    );


    // =================================================
    // Add widgets
    // =================================================

    layout->addWidget(
        devices_widget
    );

    layout->addWidget(
        bright_widget
    );

    layout->addWidget(
        contrast_widget
    );

    layout->addWidget(
        volume_widget
    );


    central->setLayout(
        layout
    );

    setCentralWidget(
        central
    );


    // =================================================
    // Signals
    // =================================================

    connect(
        devices_combobox,
        QOverload<int>::of(
            &QComboBox::currentIndexChanged
        ),
        this,
        &MainWindow::onMonitorChanged
    );


    connect(
        slider_bright,
        &QSlider::valueChanged,
        this,
        &MainWindow::onSliderBrightChanged
    );


    connect(
        bright_apply_button,
        &QPushButton::clicked,
        this,
        &MainWindow::onButtonBrightApplyClicked
    );


    connect(
        slider_contrast,
        &QSlider::valueChanged,
        this,
        &MainWindow::onSliderContrastChanged
    );


    connect(
        contrast_apply_button,
        &QPushButton::clicked,
        this,
        &MainWindow::onButtonContrastApplyClicked
    );


    connect(
        slider_volume,
        &QSlider::valueChanged,
        this,
        &MainWindow::onSliderVolumeChanged
    );


    connect(
        volume_apply_button,
        &QPushButton::clicked,
        this,
        &MainWindow::onButtonVolumeApplyClicked
    );


    // =================================================
    // Detect monitors
    // =================================================

    detectMonitors();


    // Select first monitor
    if (devices_combobox->count() > 0)
    {
        devices_combobox->setCurrentIndex(0);
    }

    if (monitor->getContrast() >= 0)
    {
        contrast_value =
            monitor->getContrast();

        slider_contrast->setValue(
            contrast_value
        );

        contrast_slider_value_label->setText(
            QString::number(contrast_value)
        );
    }
    else
    {
        contrast_slider_value_label->setText(
            "--"
        );
    }

    if (monitor->getVolume() >= 0)
    {
        volume_value =
            monitor->getVolume();

        slider_volume->setValue(
            volume_value
        );

        volume_slider_value_label->setText(
            QString::number(volume_value)
        );
    }
    else
    {
        volume_slider_value_label->setText(
            "--"
        );
    }
}
