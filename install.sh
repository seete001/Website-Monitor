#!/bin/bash

# Stop if any command fails
set -e

# configuration
SERVICENAME="website-monitor"
PROJECT_DIR="$(pwd)"
SERVICEDIR="$HOME/.config/systemd/user"
SERVICE_FILE="$SERVICEDIR/$SERVICENAME.service"

# Install dependencies
sudo apt update
sudo apt install g++ libcurl4-openssl-dev

# Create directories
mkdir -p "bin"
mkdir -p "logs"

# Compile
g++ -std=c++17 -I include src/*.cpp -o bin/website-monitor -lcurl -pthread

# systemd service file
mkdir -p "$SERVICEDIR"

cat > "$SERVICE_FILE" <<EOF
[Unit]
Description=Website Monitor
After=network-online.target

[Service]
Type=simple
WorkingDirectory=$PROJECT_DIR
ExecStart=$PROJECT_DIR/bin/$SERVICENAME
Restart=on-failure
RestartSec=5

[Install]
WantedBy=default.target
EOF

# Reload systemd and enable the service and restart and check the status
systemctl --user daemon-reload
systemctl --user enable "$SERVICENAME"

#Check status: systemctl --user status $SERVICENAME"
#View logs:    journalctl --user -u $SERVICENAME -f"
#Stop:         systemctl --user stop $SERVICENAME"
#Restart:      systemctl --user restart $SERVICENAME"
#Disable:      systemctl --user disable --now $SERVICENAME"
