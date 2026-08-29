#ifndef MAIN_WINDOW_H
#define MAIN_WINDOW_H

#include <QMainWindow>

class QSlider;
class QLabel;
class QComboBox;
class QPushButton;
class MonitorControl;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);

private:
    QSlider *slider_bright;
    QLabel *bright_slider_value_label;
    QPushButton *bright_apply_button;

    QSlider *slider_contrast;
    QLabel *contrast_slider_value_label;
    QPushButton *contrast_apply_button;

    QSlider *slider_volume;
    QLabel *volume_slider_value_label;
    QPushButton *volume_apply_button;

    QComboBox *devices_combobox;

    MonitorControl *monitor;

    int bright_value = 0;
    int contrast_value = 0;
    int volume_value = 0;

    void detectMonitors();

    void onMonitorChanged(int index);
    void onSliderBrightChanged(int value);
    void onButtonBrightApplyClicked();

    void onSliderContrastChanged(int value);
    void onButtonContrastApplyClicked();

    void onSliderVolumeChanged(int value);
    void onButtonVolumeApplyClicked();
};

#endif
