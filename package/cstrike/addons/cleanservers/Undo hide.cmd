@echo off
net session >nul 2>&1 || (powershell -NoProfile -Command "Start-Process -FilePath $env:ComSpec -ArgumentList ('/c \"\"' + '%~f0' + '\"\"') -Verb RunAs" & exit /b)
powershell -NoProfile -Command "Get-NetFirewallRule -DisplayName 'CleanServers CS1.6' -ErrorAction SilentlyContinue | Remove-NetFirewallRule; 'Firewall rule removed.'"
pause
