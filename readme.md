# Fusion

A WIP decompilation of Rovio Mobile's internal successor of their internal version of the KA3D engine.

While the "engine" is technically a bunch of standalone libraries that are still used in Unity and RCS/Beacon/SkyNest itself, this only covers the multiplatform game engine's libraries.
No tools will be included as they would heavily increase the size of the engine.

The main branch (this one) is heavily based off the revision found in Angry Birds Seasons v4.1.0 for iPhone, due to containing a lot of leftover debugging information that can pretty much fully re-symbolize the stripped executable. Other known revisions of the engine will likely be decompiled later.

Please do not confuse this for private KA3D. Fusion is exclusively for modern day platforms.

### Differencies / accuracy notes
- To reduce legal risk, we do not aim to reverse engineer anything handling DRM or IAPs, the resulting code is DRM-free, at worst dummy implementations of them will be allowed, just so applications would be able to reference them.
- Certain variable/parameter names, asserts and missing methods have been reconstructed by referencing the originally semi-open-source release of the KA3D engine, as well as reverse engineering KA3D-era and Silverlight ports of games. For more information, check the Hidden Birds Fusion documentation spreadsheet.
- Any classes vastly similar to public KA3D in the grand scale will use the original namespace macros.

### Compiling

Recursively clone the repo using your Git client, please do not download the master release as an archive through GitHub as it won't include external submodules, which are needed. This below Git command would do all of it for you.

 `git clone https://github.com/RebirdEngineering/Fusion.git --recursive`

 After you did that, simply open the repo in CMake and you should be able to build the most of the libraries for targeting to a project. At the moment, the repo is not quite completed and other build types than Windows or dummy implementations are often unimplemented.

### The executables used for comparison/reference (BLAKE3)

- `ea7f3ad2e21b743d1d87eb1c18e7f4f6302b7be76159b935b8a98cd9da1b21d3 (Stripped executable) + 1bc6a6c63908a8ea71f72e7bf53a535828b3791917d7a74a2994970f9af63cbd (.dSYM) AngryBirdsSeasonsFull`
	Angry Birds Seasons v4.1.0 for iPhone.
- `1891927c88cfe28b54c550048211e0343f6df2198f94bfb6244e8446a1651fc9 libAngryBirdsSeasonsFull.so`
	Angry Birds Seasons v4.1.0 from Google Play (32-bit).
- ` 950beefdcdcb45101543cf707de8919740af3d98fe7d5f9edc68c7d68e7e6d24 angrybirdsfreemagic`
	Angry Birds Free with Magic v1.1.3 for Meego + leftover debug information.
- `16da89de8ce40a7e2a84b7a2d894cbd60a80267ed920e44a3dfc43fb4e6127d9 angrybirdsfreemagic`
	Angry Birds Free with Magic v1.1.5 for Meego + leftover debug information.
- `2069b508b734627d0a361c1160a8b0da4bcd5f938d45de44096086d843a29010 AngryBirdsSeasons.exe`
	Angry Birds Seasons v4.1.0 for Windows, and its renderering DLLs.
- `3a10c882be1c862f06f97a4836a939a5d3995f27ab88b0049014496ec00ed81e plugin_rcssdk.dylib + 500f1b38bd7923d99accc9e9f1d5306124ab5751e2284e3f3d5b21c858d7e8c2 plugin_rcssdk.dll`
	Debug build of Rovio Cloud Services (RCS) plugin from the Corona SDK, for Windows and Mac OS X, which uses a newer revision of the engine that shares some libraries.

### Miscellaneous notes

Legal notes:
- The source code of the engine itself (everything in `source` and `include`) are provided as-is.
- Any modifications are licensed under MIT.
- The main focus of the project is to allow modern-day development and is done in a good faith - we don't condone 
  piracy, we just essentially want to give it a "second life".
- The decompilation project does not include any assets - you need to get them from your own copy of a game using it.
- For development on Apple platforms, a local copy of their SDKs must be manually included.

Project initially started by LolHacksRule. AI assistance is used but the project (in private) was started way before it was a thing and is strictly done to verify accuracy with handcrafted human code taking priority whenever possible. If you still find that use of it as a problem, then please do not use this repo. Any PRs entirely using AI will be denied.

The original semi-open-source KA3D engine can be found at https://sourceforge.net/projects/ka3d/. Original engine belongs to Rovio.