# CS Fake Server Filter

I made this because the Counter-Strike 1.6 server browser is full of fake servers with made-up player counts. My filter hides them so I can find real servers again.

> ⚠️ **VAC ban risk:** the addon changes how the server list works inside the running game, and VAC could treat that as a cheat. VAC bans are permanent. Use the addon at your own risk. If you don't want that risk, use the firewall version, which loads nothing into the game.

![The server browser before and after the filter](docs/comparison.png)

*My own game, without and with the addon. The "before" list was still incomplete, and the two are sorted differently.*

## Install

Get a zip from the **[latest release](https://github.com/EfendicKemal/CS-Fake-Server-Filter/releases/latest)** and drag what's inside into your `Half-Life` folder, the one with `hl.exe`.

| | Addon version | Firewall version |
|---|---|---|
| VAC ban risk | **Yes** | Loads nothing into the game |
| Setup | Drag and drop | Drag and drop, then run one file |
| Catches new fakes | Yes | No, only the 190 IPs on my list |

### Addon version

Close CS, drag `CleanServers.asi` and the `cstrike` folder into `Half-Life`, and start the game.

It hides the IPs on my list, any IP with more than 40 servers, and any server claiming more than 33 slots. It also makes room for real servers that the fakes push off Steam's list. To turn it off, take `CleanServers.asi` out of the `Half-Life` folder.

### Firewall version

1. Drag the `cstrike` folder into `Half-Life`.
2. In `cstrike\addons\cleanservers`, double-click `Hide fakes.cmd` and click Yes.
3. Refresh the server list in CS.

It blocks the fake IPs for every program on your PC. `Undo hide.cmd` turns it off. Windows may warn you that the file came from the internet. It's plain text, so you can open it in Notepad first.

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
