# Setting bright, constract for monitor

## Setup
Ubuntu/Debian:

install Qt:
```bash
sudo apt update
sudo apt install qt6-base-dev qt6-tools-dev qtcreator
```
Check install complete:
```bash
qmake6 --version
```

## Build
```bash
mkdir build
cd build
cmake ..
make
```

## Run
```bash
./screen_panel
```
