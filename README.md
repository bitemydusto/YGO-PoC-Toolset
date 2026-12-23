# YGO-PoC Toolset

A collection of tools for modding Yu-Gi-Oh! Power of Chaos - Joey the Passion.
> **Note**
> This toolset was made specifically for the "No-CD/Fixed" version of the game's executable.

Projects:

* PoCModLoader
	* A mod loader for using DLL mods
 	* Includes an easy to use SDK for creating cards with custom logic and effects, while including new features that aren't present in the base game, such as
  		* OPT/hard OPT effect handling
    	* custom counters
     	* new monster types like Spirit, Tuner and Synchro monsters
    * It also extends the card library, up to 4095 cards 
	* Usage: place the modloader DLL into the game's directory, then put your custom DLL mods into the "mods" folder (created by the loader)
	* In scr/Mods you can find DLL mods, which you can use as an example

* Unpacker
	* Allows you to unpack and decompress the game's resource files (e.g. data.dat)
	* Having the unpacked library in your game's directory, will make the game load the resources from there, instead of the packed binary
	* Usage: simply drag the packed binary into Unpacker.exe

	[Release](https://github.com/bitemydusto/YGO-PoC-Toolset/releases/tag/tools%2Funpacker%2Fv1.0)
* Editor
	* A .NET MAUI client for editing game binaries
	* Allows you to view the cards (including unused ones) and edit their values (names, descriptions, properties etc.)
	* Allows you to view your card collection, and edit how many copies of each card you have (no registry editing needed)
 	* Allows you to import/export existing modifications to the library
	  
   	[Release](https://github.com/bitemydusto/YGO-PoC-Toolset/releases/tag/tools%2Feditor%2Fv1.3.5)
  
	![Editor](assets/card_editor.PNG)
# Installing mods
  1. Unpack your data.dat
  2. If your game is in a protected folder, move your "data" folder somewhere else (e.g. the desktop)
  3. Open your "data" folder with the editor and import the .json file that came with the mod
  4. Place your own card arts and thumbnails into the "data/card" and "data/mini" folders respectively
  5. Make sure the filenames of your card arts and thumbnails match what's in the editor, then save it
  6. Move the folder back to the game's folder if you've moved it
  7. Place the DLL mod into the "mods" folder
# Mods:
[GOAT](https://github.com/bitemydusto/YGO-PoC-Toolset/releases/tag/mods%2Fgoat%2Fv1.2.1)

[God Cards](https://github.com/bitemydusto/YGO-PoC-Toolset/releases/tag/mods%2Fgodcards%2Fv1.3)

[Debugger](https://github.com/bitemydusto/YGO-PoC-Toolset/releases/tag/mods%2Fdebugger%2Fv1.0.2)
# Online support
* The repo contains a backend for handling online play and a server browser that uses it
* After joining a lobby, players are able to connect to each other using the game's built-in online menu
 
  [Release](https://github.com/bitemydusto/YGO-PoC-Toolset/releases/tag/mods%2Fbrowser%2Fv0.2.0)

	![Browser](assets/browser.PNG)
