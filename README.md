# CS Fake Server Filter

I made this because the Counter-Strike 1.6 server browser is buried in fake servers. They show made-up player counts, often with 255 slots when the game only allows 32, and many of them just redirect you somewhere else. My filter hides them in the in-game browser, so I can find real servers again.

![The in-game server browser before and after the filter](docs/comparison.png)

*Both shots are from my own game on 1 January 2027. The "before" list isn't complete: a longer unfiltered test outside the game got 8,259 servers. The two shots are sorted differently. In the "after" session, the addon's log counted 6,019 hidden entries.*

## Pick one of two ways

| | Addon | Firewall |
|---|---|---|
| Works on VAC servers | No, it needs `-insecure` | Yes, nothing loads into the game |
| Hides the fake IPs on my list | Yes | Yes, by blocking them |
| Catches new fake farms | Yes, any IP with more than 40 servers | No, only IPs on the list |
| Makes room for real servers | Yes | No |
| Tested in the game | Yes | Not yet |

First, download this repository (**Code > Download ZIP**) and copy the `cstrike` folder from `package` into your `Half-Life` folder, the one with `hl.exe`. No game files are replaced. Everything ends up in `cstrike\addons\cleanservers`.

### Addon

1. Close CS and move `CleanServers.asi` from `cstrike\addons\cleanservers` to the `Half-Life` folder, next to `hl.exe`.
2. In Steam, open Counter-Strike > Properties and add `-insecure` to Launch Options.
3. Start CS and open Find Servers. `log.txt` in the `cleanservers` folder should say `active`.

> **VAC warning:** the addon hooks Steam's server list inside the game, so I only let it run with `-insecure`. Without that option it unloads itself, but I can't promise that VAC ignores the file. Before you play on VAC servers, move `CleanServers.asi` back and remove `-insecure`.

### Firewall

1. In `cstrike\addons\cleanservers`, double-click `Hide fakes.cmd` and accept the Windows prompt.
2. Refresh the server list in CS.

This blocks the listed IPs for every program on your PC. `Undo hide.cmd` removes the block.

## How the addon works

The game's sound library loads every `.asi` file in the game folder, and that is how my addon gets in. It then sits between Steam and the server browser and drops a server when:

- its IP is in `blocklist.txt`
- its IP hosts more than 40 servers
- it claims more than 33 slots (Internet tab only, because HLTV can have more)

Steam sends at most 10,000 servers, and the fakes use up most of those places. So the addon also asks Steam to leave out the 16 biggest fake farms, which makes room for real servers.

## Lists

These are plain text files with one IP per line. The addon reads them when the game starts.

- `blocklist.txt`: always hidden. After editing it, run `Hide fakes.cmd` again if you use the firewall.
- `allow.txt`: never hidden by the addon. To unblock an IP in the firewall, remove it from `blocklist.txt`.
- `exclude.txt`: left out of the request to Steam. The addon uses up to 16.

The block list has 190 IPs from a scan I ran on 1 January 2027. The scan looked at servers per IP, impossible slot counts, player lists that didn't match, and player timers that never moved. It also used the [GoldSource Fake Server Blacklist](https://rentry.org/goldsrc-blacklist) as a hint.

## Limits

- Some fakes still get through. The addon doesn't check player lists, and fakes change IPs.
- A real server can end up hidden by mistake, for example if it shares an IP with fakes. Add its IP to `allow.txt`.

## Build it yourself

Run `build.cmd`. It needs Visual Studio with the C++ desktop tools, and it writes `CleanServers.asi` into `package`.

## Uninstall

Run `Undo hide.cmd` if you used the firewall. Delete `CleanServers.asi` and `cstrike\addons\cleanservers`, and remove `-insecure`.
