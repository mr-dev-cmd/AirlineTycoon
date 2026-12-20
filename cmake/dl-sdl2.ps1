
$ErrorActionPreference = "Stop"

rm .\sdl2\ -Force -Recurse -ErrorAction SilentlyContinue
rm .\sdl2-mixer\ -Force -Recurse -ErrorAction SilentlyContinue
rm .\sdl2-ttf\ -Force -Recurse -ErrorAction SilentlyContinue
rm .\sdl2-image\ -Force -Recurse -ErrorAction SilentlyContinue
New-Item -ItemType Directory -Path .\temp\ -Force | Out-Null

iwr "https://github.com/libsdl-org/SDL_ttf/releases/download/release-2.20.1/SDL2_ttf-devel-2.20.1-VC.zip" -outfile "sdl2-ttf.zip"
iwr "https://github.com/libsdl-org/SDL_mixer/releases/download/release-2.6.2/SDL2_mixer-devel-2.6.2-VC.zip" -outfile "sdl2-mixer.zip"
iwr "https://github.com/libsdl-org/SDL_image/releases/download/release-2.6.2/SDL2_image-devel-2.6.2-VC.zip" -outfile "sdl2-image.zip"
iwr "https://github.com/libsdl-org/SDL/releases/download/release-2.28.3/SDL2-devel-2.28.3-VC.zip" -outfile "sdl2.zip"

tar -xf sdl2.zip -C .\temp\
if ($LASTEXITCODE -ne 0) { throw "Could not extract sdl2.zip" }
Move-Item -Path .\temp\SDL2* -Destination .\sdl2\
tar -xf sdl2-ttf.zip -C .\temp\
if ($LASTEXITCODE -ne 0) { throw "Could not extract sdl2-ttf.zip" }
Move-Item -Path .\temp\SDL2* -Destination .\sdl2-ttf\
tar -xf sdl2-mixer.zip -C .\temp\
if ($LASTEXITCODE -ne 0) { throw "Could not extract sdl2-mixer.zip" }
Move-Item -Path .\temp\SDL2* -Destination .\sdl2-mixer\
tar -xf sdl2-image.zip -C .\temp\
if ($LASTEXITCODE -ne 0) { throw "Could not extract sdl2-image.zip" }
Move-Item -Path .\temp\SDL2* -Destination .\sdl2-image\
rm .\temp\
rm .\sdl2.zip
rm .\sdl2-mixer.zip
rm .\sdl2-ttf.zip
rm .\sdl2-image.zip
