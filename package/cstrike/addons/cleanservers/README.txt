CS Fake Server Filter
https://github.com/EfendicKemal/CS-Fake-Server-Filter

FIREWALL VERSION - works on VAC-secured servers, loads nothing into the game
1. Drag the cstrike folder into your Half-Life folder (the one with hl.exe).
2. Open cstrike\addons\cleanservers, double-click "Hide fakes.cmd" and click Yes.
3. Refresh the server list in CS.
The listed IPs are blocked for every program on your PC. "Undo hide.cmd" turns it off.

ADDON VERSION - does NOT work on VAC-secured servers
1. Close CS. Drag CleanServers.asi and the cstrike folder into your Half-Life folder.
2. Steam > Counter-Strike > Properties > Launch Options: add -insecure
3. Start CS and open Find Servers. log.txt in this folder should say "active".
WARNING: RISK OF A VAC BAN. The addon changes how the server list works inside the game.
Before you play on VAC-secured servers, take CleanServers.asi out of the Half-Life folder
and remove -insecure. Use it at your own risk.

LISTS (one IP per line)
blocklist.txt  always hidden. After editing, run "Hide fakes.cmd" again (firewall) or restart CS (addon).
allow.txt      never hidden (addon only)
exclude.txt    left out of the request to Steam (addon only)

UNINSTALL
Firewall: run "Undo hide.cmd" first. Then delete this folder, and CleanServers.asi if you used the addon.
