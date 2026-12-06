# Website Monitor

A lightweight C++ website monitoring tool that periodically checks website availability using libcurl and logs the results. It runs as a systemd user service and automatically restarts if it crashes.

## Features

- Periodically checks website availability.
- Uses HTTP status codes to determine whether a website is reachable.
- Logs monitoring results with timestamps.
- Runs in the background as a systemd service.
- Automatically restarts after unexpected failures.
- Supports graceful shutdown.

## Requirements

- Ubuntu/Debian Linux
- C++17-compatible compiler (`g++`)
- libcurl development library
- systemd

The installation script installs the required compilation dependencies.

## Installation
```bash
cd Website-monitor
```
Make the installation script executable:
```bash
chmod +x install.sh
```
Run the installer:
```bash
./install.sh
```

The installer compiles the application, generates the systemd service file using the project's actual installation path, and enables and starts the service.

## Configuration

Edit `config.conf` to configure the website, request timeout, monitoring interval, and log file.

Example:
```text
url=https://google.com 
timeout=10 
intervalSeconds=60 
log_file=logs/website.log
```

Use the parameter names and format expected by your version of `Config.cpp`.

Restart the service after changing the configuration:
```bash
systemctl --user restart website-monitor
```
## Service Management

Check the service status:
```bash
systemctl --user status website-monitor
```
Stop monitoring:
```bash
systemctl --user stop website-monitor
```
Start monitoring:
```bash
systemctl --user start website-monitor
```
Restart the service:
```bash
systemctl --user restart website-monitor
```
Enable automatic startup for your user service:
```bash
systemctl --user enable website-monitor
```
## Logs

View the monitoring log:
```bash
tail -f logs/website.log
````
e.g. : [2026-12-06 17:14:31] REACHABLE: 1 STATUS CODE: 301

View service logs:
```bash
journalctl --user -u website-monitor -f
```

## Project Structure
```text
Website-monitor/ 
├── include/ 			# Header files 
├── src/ 		        # C++ source files 
│   │ 
│   ├── main.cpp 
│   │ 
│   ├── Config.cpp 
│   │ 
│   ├── Logger.cpp 
│   │ 
│   └── WebsiteChecker.cpp 
├── bin/ 	        	# Compiled executable 
├── logs/ 			    # Monitoring logs 
├── config.conf 		# Monitoring configuration 
├── install.sh 			# Installation script 
└── README.md
```

## Future Improvements

I am working on that, i want to save the html body' hash to determine whether the content has changed or not ... .

:)
