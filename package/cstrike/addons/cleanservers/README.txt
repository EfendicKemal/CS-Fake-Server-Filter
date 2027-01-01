CleanServers - hides fake servers in the CS 1.6 in-game browser
Use ONE of these two ways.

A) FIREWALL - works with VAC servers, loads nothing into the game
   Double-click "Hide fakes.cmd" and accept the Windows prompt. Refresh the server list in CS.
   It blocks the IPs in blocklist.txt for every program on this PC. "Undo hide.cmd" removes the rule.
   After editing blocklist.txt, run "Hide fakes.cmd" again.
   It only knows the IPs in the list, and it cannot bring back real servers that fakes push off Steam's list.

B) ADDON - cleans better, but no VAC servers
   1. Close CS. Move CleanServers.asi from this folder to the Half-Life folder (next to hl.exe).
   2. Steam > Counter-Strike > Properties > Launch Options: add -insecure
   3. Start CS. log.txt here should say "active".
   It also hides any IP with more than 40 servers and servers claiming more than 33 slots, and asks Steam
   to leave out the 16 biggest fake farms, which makes room for real servers.
   Before playing on VAC servers, move CleanServers.asi back here and remove -insecure.

LISTS (one IP per line)
blocklist.txt  always hidden (A and B)
allow.txt      never hidden (B only)
exclude.txt    left out of the request to Steam (B only)

UNINSTALL
Run "Undo hide.cmd", then delete CleanServers.asi and this folder.
