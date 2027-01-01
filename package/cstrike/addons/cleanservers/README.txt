CS Fake Server Filter
https://github.com/EfendicKemal/CS-Fake-Server-Filter

ADDON VERSION
WARNING: RISK OF A VAC BAN. The addon changes how the server list works inside the running game,
and VAC could treat that as a cheat. VAC bans are permanent. Use it at your own risk.
1. Close CS. Drag CleanServers.asi and the cstrike folder into your Half-Life folder (the one with hl.exe).
2. Start CS and open Find Servers. log.txt in this folder should say "active".
To turn it off, take CleanServers.asi out of the Half-Life folder.

FIREWALL VERSION - loads nothing into the game
1. Drag the cstrike folder into your Half-Life folder.
2. Open cstrike\addons\cleanservers, double-click "Hide fakes.cmd" and click Yes.
3. Refresh the server list in CS.
The listed IPs are blocked for every program on your PC. "Undo hide.cmd" turns it off.

LISTS (one IP per line)
blocklist.txt  always hidden. After editing, restart CS (addon) or run "Hide fakes.cmd" again (firewall).
allow.txt      never hidden (addon only)
exclude.txt    left out of the request to Steam (addon only)

UNINSTALL
Firewall: run "Undo hide.cmd" first. Then delete this folder, and CleanServers.asi if you used the addon.
