# steam token loader

c++ port of the motan's thingimajig

original by **@motan1337**, our fallen soldier banned on github
visisdt his site: [dev.motan-femboy.cc](https://dev.motan-femboy.cc/)

## use it

open `steam-token-loader.exe` and paste ur token then press enter

the paste is hidden so the console is going to look empty, no it isn't broken goddamn it

formats it eats:

```text
accountname:JWT
accountname----JWT
76561198012345678:JWT
76561198012345678----JWT
JWT
```

replace `JWT` with the actual token, the whole three part thing

it still needs to be a desktop token, putting a different separator before a web token isn't gonna make it work and expired ones get thrown out too

have steam installed and log into something at least once before using this

it uses the account name steam already saved if there is one, otherwise whatever u put before the token and then the steamid if u didn't put anything

if just the token doesn't work for a new account try putting the actual login name before it

if windows won't let it touch the config run it as admin on the same windows account, using a different user is gonna mess with dpapi

## the file mess

it closes steam and changes `config.vdf` and `loginusers.vdf`, puts the dpapi encrypted token in `%LOCALAPPDATA%\Steam\local.vdf`, sets the auto login stuff in the registry and opens steam again

ur other accounts stay there, it just clears their mostrecent flag so steam picks the one u imported

backups go in `%LOCALAPPDATA%\SteamTokenLoader\backups\` and it tries to put everything back if a write fails

keep those around because a crash or power cut halfway through can still leave a mess

close steam before restoring anything, `absent-before.txt` tells u which files weren't there before and `registry-before.reg` puts the two registry values back

if steam refuses to close for 30 seconds it gives up, close it urself and try again

if a vdf is broken or has duplicate keys or syntax this thing doesn't understand it leaves it alone

it reads the token claims but doesn't verify the signature or check if it got revoked, steam gets to decide if the login actually works

## build

windows 10+ x64

get visual studio 2022 or newer with desktop development with c++, the windows sdk and cmake 3.20+

open a developer command prompt in this folder and run

```bat
cmake -S . -B build -A x64
cmake --build build --config Release
```

exe ends up in `build\Release\steam-token-loader.exe`

static msvc runtime so u don't need to install another runtime, no electron or node either

nlohmann/json is already in `third_party` so the build doesn't download it

BUZZWORD BUZZWORD BUZZWORD BUZZWORD BUZZWORD BUZZWORD BUZZWORD BUZZWORD BUZZWORD BUZZWORD

![thing](assets/thing.gif)

## license

[MITNC 1.1](LICENSE) from [the-shop/mitnc](https://github.com/the-shop/mitnc)

original project and dependency notices are in [NOTICE](NOTICE)
