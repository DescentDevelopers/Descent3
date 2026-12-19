# Descent 3 Open source usage instructions

**Important note**: This open source distribution of Descent 3 DOES NOT CONTAIN
GAME ASSETS. Assets must be acquired separately from an official copy of the
game, and copied as described in the next section.

This is the first release of the Descent 3 open source engine, that should be
considered a beta version. If you find a bug that has not been reported before,
please open a new ticket it on our [online issue tracker](https://github.com/DescentDevelopers/Descent3/issues).

1. Make sure that you have a copy of Descent 3. You can purchase a copy of
Descent 3 from [GOG](https://www.gog.com/game/descent_3_expansion) or
[Steam](https://store.steampowered.com/app/273590/Descent_3/).

2. Install Descent 3.
**Note for Steam users:** If you own Descent 3 on Steam, then it’s recommended
that you install the Windows version of the game even if you’re running macOS
or Linux, otherwise movies will not work due to
[current lack of OGV support](https://github.com/DescentDevelopers/Descent3/issues/240).
You can use either [Steam Play](https://help.steampowered.com/en/faqs/view/08F7-5D56-9654-39AF)
or [SteamCMD](https://developer.valvesoftware.com/wiki/SteamCMD#Cross-Platform_Installation)
to install the Windows version of the game on macOS or Linux.

3. If your version of Descent 3 is older than v1.4, then
[update it to v1.4](http://descent3.com/downloads.php).

4. Find the installation location of Descent 3. Using the Steam client, you can
find it from the library page using the `Manage > Browse local files`
context menu.

5. Create a new folder named `D3-open-source`.

6. Copy the following files from your installation of Descent 3 to `D3-open-source`:
    - All `.hog` files
    - The `missions` folder
    - _(Optional)_ All `.pld` files
    - _(Optional)_ The `movies` folder

7. Create the `custom/` folder in `D3-open-source`

8. Obtain new Descent 3 engine files:
    - If you want to use pre-built binaries, then download the latest
      [release](https://github.com/DescentDevelopers/Descent3/releases). For a
      more cutting-edge experience with the latest features, use the artifacts
      from the latest automated build. You can find the list of automated
      builds [here](https://github.com/DescentDevelopers/Descent3/actions/workflows/build.yml?query=branch%3Amain+event%3Apush).
    - If you want to build the engine files yourself, the follow the
      instructions in [BUILD.md](BUILD.md). Once you build the engine files,
      they’ll be put in `builds/<platform>/build/<build-type>/`. For example, if
      you’re using Linux and you create a “Release” build, then the files will
      be located at `builds/linux/build/Release`.

9. Copy all the new engine files into `D3-open-source` and overwrite any
conflicts.

10. Special notes:
    - D3 Open Source compiles level scripts in their own hogfiles. Make sure
      you copy and overwrite `d3-{platform}.hog`.

11. Run the game:
    - On Windows, run `D3-open-source\Descent3.exe` from a command-line or
      double-click on the `Descent3` executable.
    - On Linux, `cd` to `D3-open-source` and run `./Descent3`. Wayland users
      may need to set environment variable `SDL_VIDEODRIVER=wayland` before
      launching the game.
    - On macOS, open the terminal, `cd` to `D3-open-source`, and run `./Descent3.app/Contents/MacOS/Descent3`.

## Troubleshooting

```
Descent 3 Message(Error: Couldn't find the string table.)
```

This error means that game data could not be found. Make sure you copied all
game files to the `D3-open-source` folder, and that you're running the game
from this same folder.

### How do I invert the mouse Y-axis?

1. From the main menu, open **Pilots**, select your pilot, then choose
   **Configure** followed by **Configure Controller**.
2. On the **Joy/Mouse** screen, click the **?** to the left of **pitch**.
3. Find the mouse Y-axis binding (shown as **mse-Y** in English). In that
   binding, set **Invert** to **Yes** and click **OK**. To restore the default
   direction, set **Invert** to **No**.

This setting works in both **Flight Sim** and **Mouselook** modes.

## Base directories

A base directory is a directory that Descent 3 expects game files to be in. When you run Descent 3, it will try to access many different files. Most of those files need to be stored in a base directory. There are two different types of files that are stored in base directories:

- Read-write files are files that can change while you play Descent 3. Examples: `<you name>.plt` and files in the `savegame/` directory.
- Read-only files are files that do not change while you play Descent 3. Examples: `d3.hog` and files in the `movies/` directory.

Descent 3 has two types of base directories:

- The writable base directory can contain both read-write files and read-only files. There is only one writable base directory: `$XDG_DATA_HOME/descent3` on Linux (see [File locations on Linux](#file-locations-on-linux)), `%APPDATA%\Descent3` on Windows and `~/Library/Application Support/Descent3` on macOS. Earlier versions used `Outrage Entertainment/Descent 3` in the same place; that directory is copied on first run and left in place for those versions, with a `Descent 3.ABANDONED.readme` file next to it that says where its files went.
- The read-only base directories can only contain read-only files. There can be any number of read-only base directories.

You can add read-only base directories with the `-additionaldir` command-line option (see [Command-Line Options](#command-line-options)), and with the `DEFAULT_ADDITIONAL_DIRS` CMake option when compiling Descent 3 (see [BUILD.md’s Build Options section](./BUILD.md#build-options)). Descent 3 also adds the directories it was installed to and, if they exist, the default Steam and GOG installation directories.

When Descent 3 tries to find a read-only file, then it will look through the list of base directories in this order:

- the directory that contains the Descent 3 executable,
- the data directory chosen when Descent 3 was compiled: `<prefix>/share/descent3` for a system install on Linux, or the current working directory for a portable build (the default),
- the base directory stored in the game settings, if there is one,
- the directories given with `-additionaldir`, the last one on the command line first,
- the items on the `DEFAULT_ADDITIONAL_DIRS` list, the last one first,
- on Linux, `descent3` in each directory of `$XDG_DATA_DIRS`, in the order they are listed,
- the default Steam and GOG installation directories, and, finally,
- the writable base directory.

Files that are in base directories that are higher on that list will override files that are in base directories that are lower on that list. For example, if you run Descent 3 like this:

```
Descent3 -additionaldir /home/user/my-mods -additionaldir /home/user/my-other-mods
```

and both `my-mods` and `my-other-mods` contain a file named `d3.hog`, Descent 3 will load `/home/user/my-other-mods/d3.hog`, because the last `-additionaldir` is searched first. That is, unless the executable's directory or the data directory also contains a `d3.hog`: those two are searched before any `-additionaldir`. A file in either directory also overrides a file with the same name in the writable base directory.

At startup, Descent 3 logs the list of base directories in this order (`Base directories: …`).

## File locations on Linux

On Linux, Descent 3 follows the [XDG Base Directory Specification](https://specifications.freedesktop.org/basedir-spec/latest/). Unset, empty or relative XDG variables are ignored and the default in parentheses is used instead.

| Files | Location |
|---|---|
| Read-only game data, such as `d3.hog` | `descent3` in each directory of `$XDG_DATA_DIRS` (`/usr/local/share/descent3`, `/usr/share/descent3`), and the directory the game was installed to. As a last resort, the default Steam installation folders `~/.local/share/Steam/steamapps/common/Descent 3` and `~/.steam/debian-installation/steamapps/common/Descent 3` are searched too. |
| Writable files, such as pilots and savegames | `$XDG_DATA_HOME/descent3` (`~/.local/share/descent3`). Earlier versions used `Outrage Entertainment/Descent 3` in the same place; that directory is copied here on first run and left in place for those versions, with a `Descent 3.ABANDONED.readme` file next to it that says where its files went. |
| Settings (`.Descent3Registry`) | `$XDG_CONFIG_HOME/descent3` (`~/.config/descent3`). Settings from earlier versions, which kept them with the writable files, are copied here on first run. |
| Temporary files | `$XDG_CACHE_HOME/descent3` (`~/.cache/descent3`), or the `-tempdir` directory |
| Log file (with `-logfile`) | `$XDG_STATE_HOME/descent3/Descent3.log` (`~/.local/state/descent3/Descent3.log`) |

## Command-Line Options

The following command-line options are available in Descent 3. You can set command-line options on the Misc. tab of the Setup section of the Descent 3 launcher or by creating a shortcut to `Descent3.exe`. Case is not significant in command-line options, and `-`, `--`, and `+` are all accepted.

### Display Options

- `-aspect <value>`

    **Type:** floating-point number

    **Default:** 1.3333333333333333

    **Platform:** all

    **Description:** Specifies the screen aspect ratio for non-standard displays, such as wide-screen TVs.

- `-display <number>`

    **Type:** integer

    **Default:** 0

    **Platforms:** all

    **Description:** Run game on the selected display.

- `-fullscreen` or `-f`

    **Type:** boolean

    **Default:** On

    **Platform:** all

    **Description:** Run game in fullscreen mode.

- `-height <height>`

    **Type:** integer

    **Default:** 480 unless you select a different value in the options menu

    **Platform:** all

    **Description:** Sets the screen resolution to the specified height, if possible.

- `-himem`

    **Type:** boolean

    **Default:** Off

    **Platform:** all

    **Description:** Forces normal operations even when low memory conditions are detected.

- `-lowmem`

    **Type:** boolean

    **Default:** Off

    **Platform:** all

    **Description:** Uses scaled-down textures and lower quality (8-bit) sounds to conserve memory.

- `-NoRenderWindows`

    **Type:** boolean

    **Default:** Off

    **Platform:** all

    **Description:** Causes all windows to be fully transparent. Use this option if your card does not correctly render partially-transparent windows.

- `-superlowmem`

    **Type:** boolean

    **Default:** Off

    **Platform:** all

    **Description:** Uses the `-lowmem` settings and further scales down textures to conserve memory.

- `-vsync`

    **Type:** boolean

    **Default:** Off

    **Platform:** all

    **Description:** Turns on Vertical Sync. The flag will be enabled in the registry so it will be on when the game is run again.

- `-width <width>`

    **Type:** integer

    **Default:** 640 unless you select a different value in the options menu

    **Platform:** all

    **Description:** Sets the screen resolution to the specified width, if possible.

- `-windowed` or `-w`

    **Type:** boolean

    **Default:** Off

    **Platform:** all

    **Description:** Runs the game in a window.

### Audio Options

- `-nomusic`

    **Type:** boolean

    **Default:** Off

    **Platform:** all

    **Description:** Disables music.

- `-nosound`

    **Type:** boolean

    **Default:** Off

    **Platform:** all

    **Description:** Disables all sound, including music.

### Input Options

- `-deadzone# <k>`

    **Type:** `#` is either the character `0` or the character `1`. `k` is a floating-point number.

    **Default:** 0.2

    **Platform:** all

    **Description:** Specifies the size of the deadzone for a joystick.

- `-mlooksens <scale>`

    **Type:** floating-point number

    **Default:** 9.102

    **Platform:** all

    **Description:** Determines how much the player moves when the mouse is moved.

- `-mousesens <scale>`

    **Type:** floating-point number

    **Default:** 1.0

    **Platform:** all

    **Description:** Adjusts the sensitivity of the mouse when not using mouselook mode.

- `-nomousegrab` or `-m`

    **Type:** boolean

    **Default:** Off

    **Platform:** all

    **Description:** Disable mouse capture.

### Performance Options

- `-fastdemo`

    **Type:** boolean

    **Default:** Off

    **Platform:** all

    **Description:** Causes a demo to play back at the highest speed your computer is capable of.

- `-forcelightmaps`

    **Type:** boolean

    **Default:** Off

    **Platform:** all

    **Description:** Forces the use of lightmaps, even the Default Detail Level is set to Low in the launcher setup.

- `-framecap <fps>`

    **Type:** integer

    **Default:** 60

    **Platform:** all

    **Description:** Limits the framerate to the number of frames per second specified.

- `-nomotionblur`

    **Type:** boolean

    **Default:** Off

    **Platform:** all

    **Description:** Disables motion blur on robots (Pentium III only).

- `-nosatomega`

    **Type:** boolean

    **Default:** Off

    **Platform:** all

    **Description:** Disables alpha saturation on the omega cannon effect.

- `-nosparkles`

    **Type:** boolean

    **Default:** Off

    **Platform:** all

    **Description:** Disables powerup sparkles (Pentium III only).

### Multiplayer and Network Options

- `-audiotauntdelay <time>`

    **Type:** floating-point number

    **Default:** 5.0

    **Platform:** all

    **Description:** Sets the time in seconds the a user must wait after sending an audio taunt before he or she is able to send another. This option is only active when starting a server.

- `-autoexec <file>`

    **Type:** path

    **Default:** `<writable-base-directory>/netgames/autoexec.dmfc`

    **Platform:** all

    **Description:** Specifies the full path and file name of the multiplayer config file to be loaded and executed when a multiplayer game is initialized.

- `-dedicated <config file>` or `-d <config file>`

    **Type:** path

    **Default:** None

    **Platform:** all

    **Description:** Starts a dedicated server.

- `-gamespyport <port>`

    **Type:** integer

    **Default:** 20142

    **Platform:** all

    **Description:** Specifies a port for to listen for GameSpy requests.

- `-gspyfile <config file>`

    **Type:** path

    **Default:** gamespy.cfg

    **Platform:** all

    **Description:** Specifies a GameSpy configuration file to use.

- `-httpproxy <addr>` or `-httpproxy <addr:port>`

    **Type:** string

    **Default:** None

    **Platform:** all

    **Description:** Specifies an HTTP proxy server. Descent 3 uses HTTP to auto-download a mission; use this option if your ISP requires a proxy server for HTTP connections. If the first form is used, the port value defaults to 80.

- `-nooutragelogo`

    **Type:** boolean

    **Default:** Off

    **Platform:** all

    **Description:** Disables the Outrage logo that is normally displayed for five seconds at the start of a multiplayer game.

- `-nomultibmp`

    **Type:** boolean

    **Default:** Off

    **Platform:** all

    **Description:** Disables sending or receiving in-game custom bitmaps for ships.

- `-nonetwork`

    **Type:** boolean

    **Default:** Off

    **Platform:** all

    **Description:** Disables all network multiplayer functionality.

- `-playermessages`

    **Type:** boolean

    **Default:** Off

    **Platform:** all

    **Description:** Disables all weapon-related HUD messages in multiplayer games.

- `-pxoport <port>`

    **Type:** integer

    **Default:** 20142

    **Platform:** all

    **Description:** Specifies the port that PXO will tell clients to use when contacting a server. The default is 2092.

- `-useip <IP>`

    **Type:** string

    **Default:** All available network interfaces

    **Platform:** all

    **Description:** Binds Descent 3 to this IP address. Use this option to tell D3 which IP address to use if your computer has multiple IP addresses.

- `-useport <port>`

    **Type:** integer

    **Default:** 2092

    **Platform:** all

    **Description:** Specifies the port that TCP/IP and IPX will use.

- `-usesmoothing`

    **Type:** boolean

    **Default:** Off

    **Platform:** all

    **Description:** Enables code to smooth the interpolation for fast-moving objects. This will fix "skipping" problems with fast weapons, such as the Phoenix. This option applies to clients only; using it on the server has no effect.

### Base Directory Options

- `-additionaldir <path>`

    **Type:** path

    **Default:** None

    **Platform:** all

    **Description:** Adds a directory to the list of read-only base directories. This options can be used multiple times to add multiple directories to the list.

### Other Options

- `-loadlevel`

    **Type:** int

    **Default:** Off

    **Platform:** all

    **Description:** Load a specific level from the mission selected with `-mission`. Only has an effect when `-mission` is specified.

- `-logfile`

    **Type:** boolean

    **Default:** Off

    **Platform:** all

    **Description:** Writes the log to `Descent3.log`. On Linux the file is in `$XDG_STATE_HOME/descent3` (see [File locations on Linux](#file-locations-on-linux)); on other platforms it is in the current working directory.

- `-loglevel <LEVEL>`

    **Type:** string

    **Default:** INFO (on Release), DEBUG (on Debug)

    **Platform:** all

    **Description:** Set log level (NONE, VERBOSE, DEBUG, INFO, WARNING, ERROR, FATAL)

- `-makemovie`

    **Type:** boolean

    **Default:** Off

    **Platform:** all

    **Description:** Causes the demo system to save a screenshot of every frame during playback.

- `-mission <name>`

    **Type:** string

    **Default:** None

    **Platform:** all

    **Description:** Loads the specified mission file at startup. Example: `-mission d3` to load the main campaign. Combine this option with `-loadlevel` to load a specific level from the mission.

- `-pilot <name>`

    **Type:** string

    **Default:** None

    **Platform:** all

    **Description:** Specifies the pilot to use, skipping the pilot selection dialog when the game starts.

- `-randseed <seed>`

    **Type:** integer

    **Default:** current time

    **Platform:** all

    **Description:** Seeds the game's random number generators at startup with a fixed value instead of the current time. Multiplayer games and demos still reseed the generators during play, mostly to keep separate machines (or a recording and its playback) making the same random choices; multiplayer games do not repeat between runs. The seed must be a number from 0 to 4294967295. With any other value, the game shows an error and exits.

- `-service`

    **Type:** boolean

    **Default:** Off

    **Platform:** all

    **Description:** Run game in service mode.

- `-winconsole`

    **Type:** boolean

    **Default:** Off

    **Platform:** WIN

    **Description:** Enable windows console (off by default).
