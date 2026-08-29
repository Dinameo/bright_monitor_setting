#ifndef MONITOR_CONTROL_H
#define MONITOR_CONTROL_H

#include <QString>

class MonitorControl
{
public:
    MonitorControl();

    void setTarget(const QString &target);

    int getBrightness();
    bool setBrightness(int value);

    int getContrast();
    bool setContrast(int value);

    int getVolume();
    bool setVolume(int value);

private:
    QString target;
};

#endif
