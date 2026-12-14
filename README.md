# YGO-PoC Toolset

A collection of tools for modding Yu-Gi-Oh! Power of Chaos - Joey the Passion.
> **Note**
> This toolset was made specifically for the "No-CD/Fixed" version of the game's executable.

Projects:

* Unpacker
	* Allows you to unpack and decompress the game's resource files (e.g. data.dat)
	* Having the unpacked library in your game's directory, will make the game load the resources from there, instead of the packed binary
	* Usage: simply drag the packed binary into Unpacker.exe
* PoCModLoader
	* A mod loader for using DLL mods
 	* Includes an easy to use SDK for creating cards with custom logic and effects, while including new features that aren't present in the base game, such as
  		* OPT/hard OPT effect handling
    	* custom counters
     	* new monster types like Spirit, Tuner and Synchro monsters
	* Usage: place the modloader DLL into the game's directory, then put your custom DLL mods into the "mods" folder (created by the loader)
	* In scr/Mods you can find DLL mods, which you can use as an example
* Editor
	* A .NET MAUI client for editing game binaries
	* Allows you to view the cards (including unused ones) and edit their values (names, descriptions, properties etc.)
	* Allows you to view your card collection, and edit how many copies of each card you have (no registry editing needed)
 	* Allows you to import/export existing modifications to the library
   	
	![Editor](assets/card_editor.PNG)
	
