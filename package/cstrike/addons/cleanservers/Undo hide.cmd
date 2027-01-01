@echo off
rem Restart once as administrator. The "admin" argument makes sure it can never restart twice.
if /i "%~1"=="admin" goto run
powershell -NoProfile -Command "Start-Process -FilePath $env:ComSpec -ArgumentList ('/c \"\"' + '%~f0' + '\" admin\"') -Verb RunAs"
exit /b
:run
powershell -NoProfile -Command "$ErrorActionPreference='Stop'; Get-NetFirewallRule -DisplayName 'CleanServers CS1.6' -ErrorAction SilentlyContinue | Remove-NetFirewallRule; 'Firewall rule removed.'"
pause
