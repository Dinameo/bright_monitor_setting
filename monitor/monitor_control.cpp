#include "monitor_control.h"
#include <QFile>
#include <QProcess>
#include <QRegularExpression>

MonitorControl::MonitorControl()
{
}


void MonitorControl::setTarget(const QString &target)
{
    this->target = target;
}


// =====================================================
// Get brightness
// =====================================================

int MonitorControl::getBrightness()
{
    // -------------------------------------------------
    // External monitor: ddcutil
    // target format: ddc:4
    // -------------------------------------------------

    if (target.startsWith("ddc:"))
    {
        int bus = target.mid(4).toInt();

        QProcess process;

        process.start(
            "ddcutil",
            {
                "--bus",
                QString::number(bus),
                "getvcp",
                "10"
            }
        );

        if (!process.waitForFinished(2000))
            return -1;

        QString output =
            process.readAllStandardOutput();

        QRegularExpression regex(
            R"(current value\s*=\s*(\d+))"
        );

        QRegularExpressionMatch match =
            regex.match(output);

        if (!match.hasMatch())
            return -1;

        return match.captured(1).toInt();
    }


    // -------------------------------------------------
    // Laptop display: /sys/class/backlight
    // target format:
    // backlight:/sys/class/backlight/intel_backlight
    // -------------------------------------------------

    if (target.startsWith("backlight:"))
    {
        QString path =
            target.mid(QString("backlight:").length());

        QFile brightnessFile(
            path + "/brightness"
        );

        QFile maxFile(
            path + "/max_brightness"
        );

        if (!brightnessFile.open(QIODevice::ReadOnly))
            return -1;

        if (!maxFile.open(QIODevice::ReadOnly))
            return -1;

        bool ok1 = false;
        bool ok2 = false;

        int brightness =
            QString::fromUtf8(
                brightnessFile.readAll()
            ).trimmed().toInt(&ok1);

        int maxBrightness =
            QString::fromUtf8(
                maxFile.readAll()
            ).trimmed().toInt(&ok2);

        if (!ok1 || !ok2 || maxBrightness <= 0)
            return -1;

        // Convert hardware value -> 0..100
        return qRound(
            (brightness * 100.0) /
            maxBrightness
        );
    }

    return -1;
}


// =====================================================
// Set brightness
// =====================================================

bool MonitorControl::setBrightness(int value)
{
    if (value < 0 || value > 100)
        return false;


    // -------------------------------------------------
    // External monitor
    // -------------------------------------------------

    if (target.startsWith("ddc:"))
    {
        int bus =
            target.mid(4).toInt();

        QProcess process;

        process.start(
            "ddcutil",
            {
                "--bus",
                QString::number(bus),
                "setvcp",
                "10",
                QString::number(value)
            }
        );

        if (!process.waitForFinished(3000))
            return false;

        return process.exitCode() == 0;
    }


    // -------------------------------------------------
    // Laptop display
    // -------------------------------------------------

    if (target.startsWith("backlight:"))
    {
        QString path =
            target.mid(QString("backlight:").length());

        QFile maxFile(
            path + "/max_brightness"
        );

        if (!maxFile.open(QIODevice::ReadOnly))
            return false;

        bool ok = false;

        int maxBrightness =
            QString::fromUtf8(
                maxFile.readAll()
            ).trimmed().toInt(&ok);

        if (!ok || maxBrightness <= 0)
            return false;

        int hardwareValue =
            qRound(
                (value / 100.0) *
                maxBrightness
            );

        /*
         * /sys/class/backlight usually requires root.
         * pkexec asks for the user's authentication
         * through the desktop environment.
         */

        QString command =
            QString("echo %1 > %2")
                .arg(
                    hardwareValue
                )
                .arg(
                    path + "/brightness"
                );

        QProcess process;

        process.start(
            "pkexec",
            {
                "sh",
                "-c",
                command
            }
        );

        if (!process.waitForFinished(5000))
            return false;

        return process.exitCode() == 0;
    }

    return false;
}


// =====================================================
// Contrast
// =====================================================

int MonitorControl::getContrast()
{
    if (!target.startsWith("ddc:"))
        return -1;

    int bus =
        target.mid(4).toInt();

    QProcess process;

    process.start(
        "ddcutil",
        {
            "--bus",
            QString::number(bus),
            "getvcp",
            "12"
        }
    );

    if (!process.waitForFinished(3000))
        return -1;

    QString output =
        process.readAllStandardOutput();

    QRegularExpression regex(
        R"(current value\s*=\s*(\d+))"
    );

    QRegularExpressionMatch match =
        regex.match(output);

    if (!match.hasMatch())
        return -1;

    return match.captured(1).toInt();
}


bool MonitorControl::setContrast(int value)
{
    if (!target.startsWith("ddc:"))
        return false;

    if (value < 0 || value > 100)
        return false;

    int bus =
        target.mid(4).toInt();

    QProcess process;

    process.start(
        "ddcutil",
        {
            "--bus",
            QString::number(bus),
            "setvcp",
            "12",
            QString::number(value)
        }
    );

    if (!process.waitForFinished(3000))
        return false;

    return process.exitCode() == 0;
}


// =====================================================
// Volume
// =====================================================

int MonitorControl::getVolume()
{
    if (!target.startsWith("ddc:"))
        return -1;

    int bus =
        target.mid(4).toInt();

    QProcess process;

    process.start(
        "ddcutil",
        {
            "--bus",
            QString::number(bus),
            "getvcp",
            "62"
        }
    );

    if (!process.waitForFinished(3000))
        return -1;

    QString output =
        process.readAllStandardOutput();

    QRegularExpression regex(
        R"(current value\s*=\s*(\d+))"
    );

    QRegularExpressionMatch match =
        regex.match(output);

    if (!match.hasMatch())
        return -1;

    return match.captured(1).toInt();
}


bool MonitorControl::setVolume(int value)
{
    if (!target.startsWith("ddc:"))
        return false;

    if (value < 0 || value > 100)
        return false;

    int bus =
        target.mid(4).toInt();

    QProcess process;

    process.start(
        "ddcutil",
        {
            "--bus",
            QString::number(bus),
            "setvcp",
            "62",
            QString::number(value)
        }
    );

    if (!process.waitForFinished(3000))
        return false;

    return process.exitCode() == 0;
}
