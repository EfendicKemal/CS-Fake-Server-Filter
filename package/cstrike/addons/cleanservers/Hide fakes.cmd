@echo off
rem Blocks the IPs in blocklist.txt with one Windows Firewall rule. Nothing is loaded into the game. Run again after editing the list.
set "CS_LIST=%~dp0blocklist.txt"
if /i "%~1"=="check" goto run
rem Restart once as administrator. The "admin" argument makes sure it can never restart twice.
if /i "%~1"=="admin" goto run
powershell -NoProfile -Command "Start-Process -FilePath $env:ComSpec -ArgumentList ('/c \"\"' + '%~f0' + '\" admin\"') -Verb RunAs"
exit /b
:run
powershell -NoProfile -Command "$ErrorActionPreference='Stop'; $ips=@(Get-Content -LiteralPath $env:CS_LIST | ForEach-Object { $_.Trim() } | Where-Object { $_ -match '^(\d{1,3}\.){3}\d{1,3}$' -and $_ -notmatch '^(0|10|127|169\.254|192\.168|172\.(1[6-9]|2\d|3[01])|22[4-9]|2[3-5]\d)\.' } | Select-Object -Unique); if(-not $ips){ throw 'blocklist.txt has no usable IPs' }; if('%~1' -eq 'check'){ \"$($ips.Count) IPs would be blocked\"; exit }; Get-NetFirewallRule -DisplayName 'CleanServers CS1.6' -ErrorAction SilentlyContinue | Remove-NetFirewallRule; New-NetFirewallRule -DisplayName 'CleanServers CS1.6' -Direction Outbound -Action Block -RemoteAddress $ips | Out-Null; \"Done: $($ips.Count) fake-server IPs blocked. Refresh the server list in CS.\""
if /i not "%~1"=="check" pause
