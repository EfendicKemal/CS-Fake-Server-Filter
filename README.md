# CS Fake Server Filter

I made this because the Counter-Strike 1.6 server browser is full of fake servers with made-up player counts. My filter hides them so I can find real servers again.

![The server browser before and after the filter](docs/comparison.png)

*My own game, without and with the addon. The "before" list was still incomplete, and the two are sorted differently.*

## Install

Download this repository (**Code > Download ZIP**) and copy `package\cstrike` into your `Half-Life` folder. Then open `Half-Life\cstrike\addons\cleanservers` and pick **one** option.

### Option 1: Firewall (works on VAC servers)

Double-click `Hide fakes.cmd`, click Yes, and refresh the server list in CS.

It blocks 190 fake-server IPs in Windows Firewall and loads nothing into the game. `Undo hide.cmd` turns it off.

### Option 2: Addon (also catches new fakes, but no VAC servers)

1. Move `CleanServers.asi` into the `Half-Life` folder, next to `hl.exe`.
2. Add `-insecure` to the game's launch options in Steam.

It also hides any IP with more than 40 servers and any server claiming more than 33 slots, and it makes room for real servers that the fakes push off Steam's list.

> **Before you play on VAC servers, move `CleanServers.asi` back and remove `-insecure`.** The addon changes how the server list works inside the game, and I can't promise that VAC ignores it.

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
