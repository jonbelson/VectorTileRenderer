# VectorTileRenderer

## Licence

This project is public and MIT-licensed.  
Forking and cloning are welcome.  
However, this repository does not accept external pull requests.  
Please use Issues for bug reports.

## Purpose

This project is an implementation of MapBox vector tile renderer. It's written
in C++23 and has been tested under Windows (Visual Studio) and linux (VS Code/clang-22).

It supports MapBox Function syntax and the majority of Expression operations
relating to 2D tiles.

I've tested it with MVT mapping from ESRI (Basemap service), Ordnance Survey
(Open Zoomstack) and OpenFreeMap (https://openfreemap.org/) among others. It also supports
MBTiles and PMTiles formats.

## Features

- Support for loading PBF vector tiles from web servers, local or remote PMTiles files, and
local MBTILE files.
- Support for MapBox glyphs and sprites.
- Flexible rendering output via abstract RenderTarget interface. Current
implementations are a raster renderer (using Direct2D), a QPainter renderer and
an SVG renderer (geometry only at this stage).
- Basic support for importing and rendering GeoJSON.
- Basic support for Arabic text shaping.

## Samples

#### OS Open Zoomstack:

![OS Open Zoomstack](images/OrdnanceSurvey-OpenZoomstack-1.png)

![OS Open Zoomstack](images/OrdnanceSurvey-OpenZoomstack-2.png)

![OS Open Zoomstack](images/OrdnanceSurvey-OpenZoomstack-3.png)

![OS Open Zoomstack](images/OrdnanceSurvey-OpenZoomstack-4.png)

Contains OS data © Crown copyright and database right 2026 (http://www.nationalarchives.gov.uk/doc/open-government-licence/version/3/)

#### OpenFreeMap:

![OpenFreeMap](images/OpenFreeMap-Liberty-1.png)

![OpenFreeMap](images/OpenFreeMap-Liberty-2.png)

![OpenFreeMap](images/OpenFreeMap-Liberty-3.png)

![OpenFreeMap](images/OpenFreeMap-Liberty-4.png)

OpenFreeMap (https://openfreemap.org/) © OpenMapTiles (https://www.openmaptiles.org/) Data from OpenStreetMap (https://www.openstreetmap.org/copyright)

#### Protomaps/PMTiles

![Protomaps](images/Protomaps-Basemap-1.png)

Protomaps https://github.com/protomaps/basemaps © OpenStreetMap https://openstreetmap.org

## Code Structure

`Core` contains the RenderTarget interface and a Direct2D and SVG implementation.
There are also platform-agnostic utility classes like Color, Bitmap, Geometry
and Logger.

`Apps` contains platform-specific demo code, currently Qt only.

`Formats` contains implementations of the MVT and GeoJSON formats.

`Geo` has classes for LatLong and a wrapper for PROJ to handle coordinate
transformations.

`IO` is concerned with loading data from a web server or from a file.

`Rendering` contains platform-specific implementations of RenderTarget, currently Direct2D,
Qt QPainter and SVG.

`Unicode` contains functions for converting between UTF-8 and UTF-32 and
for performing upper/lowercase conversions.

In addition there are a few simple test dialogs for testing the various
components of the project.

The `Unit Tests` project contains unit tests for the various components of the project.

## Credits

JSON for Modern C++ for JSON parsing (https://github.com/nlohmann/json)<br>
stb_image.h for loading bitmap images (https://github.com/nothings/stb)<br>
SQLite for reading MBTiles databases<br>
curl for downloading files from http servers<br>
zlib for decompressing downloaded files<br>
protobuf for decoding PBF-encoded data<br>

## Notes

I use AI clients for research and reference, but the project contains very
little AI-generated code (mostly Direct2D boilerplate for setup and saving
the image).

To set up a temporary HTTP server for serving data files:

```shell
python -m http.server 8000
```

For remote PMTiles files, you need an HTTP server that supports range requests. For example:

```shell
pip install rangehttpserver
python -m RangeHttpServer
```


# Windows

protoc installed with 'winget install protoc'

`protoc --cpp_out=. vector_tile.proto`

vcpkg installed via:

https://learn.microsoft.com/en-us/vcpkg/get_started/get-started-msbuild?pivots=shell-cmd

vcpkg is used to install the following dependencies:

curl
zlib
protobuf
proj

# Linux/Unix

To build under Linux with CMake and Ninja:

```shell
export CC=`which clang-22`
export CXX=`which clang++-22'
cmake -G "Ninja" -B build
cmake --build build
```
