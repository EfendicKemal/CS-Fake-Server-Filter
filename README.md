# CS Fake Server Filter

I made this because the Counter-Strike 1.6 server browser is full of fake servers with made-up player counts. My filter hides them so I can find real servers again.

> ⚠️ **Works on VAC-secured servers with the firewall version. Be wary of a VAC ban with the addon version.** The firewall version doesn't touch the game. The addon runs inside the game and changes how its server list works, so never use it on VAC-secured servers. I can't make promises for VAC, so use this at your own risk.

![The server browser before and after the filter](docs/comparison.png)

*My own game, without and with the addon. The "before" list was still incomplete, and the two are sorted differently.*

## Install

Get a zip from the **[latest release](https://github.com/EfendicKemal/CS-Fake-Server-Filter/releases/latest)** and drag what's inside into your `Half-Life` folder, the one with `hl.exe`.

| | Firewall version | Addon version |
|---|---|---|
| VAC-secured servers | **Works** | **Does not work** |
| VAC ban risk | Loads nothing into the game | **Yes, be careful** |
| Catches new fakes | No, only the 190 IPs on my list | Yes |

### Firewall version

1. Drag the `cstrike` folder into `Half-Life`.
2. In `cstrike\addons\cleanservers`, double-click `Hide fakes.cmd` and click Yes.
3. Refresh the server list in CS.

It blocks the fake IPs for every program on your PC. `Undo hide.cmd` turns it off. Windows may warn you that the file came from the internet. It's plain text, so you can open it in Notepad first.

### Addon version

1. Close CS and drag `CleanServers.asi` and the `cstrike` folder into `Half-Life`.
2. Add `-insecure` to the game's launch options in Steam.

It also hides any IP with more than 40 servers and any server claiming more than 33 slots, and it makes room for real servers that the fakes push off Steam's list.

> ⚠️ **Be careful of a VAC ban.** The addon changes how the server list works inside the game. Without `-insecure` it turns itself off, but I can't promise that VAC ignores the file. Before you play on VAC-secured servers, take `CleanServers.asi` out of the `Half-Life` folder and remove `-insecure`. Use it at your own risk.

## Did it work?

| | Servers received from Steam |
|---|---|
| No filter | 8,259 |
| Firewall | 512 |
| Addon | 510 |

I measured these on 1 January 2027 with a small test program that uses the game's own Steam library. I have also used the addon in the game itself.

## Good to know

- Some fakes still get through, and fakes change IPs. You can add IPs to `blocklist.txt`. Then run `Hide fakes.cmd` again, or restart CS if you use the addon.
- If a real server is hidden, remove its IP from `blocklist.txt`. For the addon, you can also add it to `allow.txt`.
- To build the addon yourself, run `build.cmd` (needs Visual Studio with C++).

The block list comes from my own scan, with help from the [GoldSource Fake Server Blacklist](https://rentry.org/goldsrc-blacklist).
