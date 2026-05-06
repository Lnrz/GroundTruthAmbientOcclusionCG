# Ground Truth Ambient Occlusion

Project for the "Computer Graphics" course focusing on the implementation of the GTAO effect.

## GTAO

GTAO is a screen-space technique for approximating ambient occlusion.

Developed by researchers at Activision, the paper can be found [here](https://www.activision.com/cdn/research/Practical_Real_Time_Strategies_for_Accurate_Indirect_Occlusion_NEW%20VERSION_COLOR.pdf).\
[XeGTAO](https://github.com/GameTechDev/XeGTAO) is an implementation of the effect made by developers at Intel.

During the development I also referenced an [older version of the paper](https://www.iryoku.com/downloads/Practical-Realtime-Strategies-for-Accurate-Indirect-Occlusion.pdf).

The following images show the difference between rendering with and without GTAO.

<img src=img/example1ALB.png width=48% hspace=1%><img src=img/example1ALBpAO.png width=48% hspace=1%>
<img src=img/example2ALB.png width=48% hspace=1%><img src=img/example2ALBpAO.png width=48% hspace=1%>

The scene is the famous Sponza Atrium, the version used can be found [here](https://sketchfab.com/3d-models/sponza-atrium-3-4a6a731e6b444395b169bda7ce3e24d3).

## How to Build

After setting the root directory as the current directory.
```sh
cmake -B build
cmake --build build
```


## How to Run

To run the program just specify the path to the model/scene to load.

```sh
AmbientOcclusion.exe path/to/model_or_scene
```

**N.B.**\
The shaders directory is expected to be in the same directory of the executable (it should be copied automatically at
the end of the build process).\
The loader loads the albedo, normal and orm textures. If one of them is missing it resorts to a default.\
Each model is expected to have a unique set of uv coordinates.\
The textures are expected to be either uncompressed in the RGBA8 format or compressed in a format handled by [stb_image](https://github.com/nothings/stb).

## How to Move
WASD for going front, left, back and right.\
EQ for going up and down.\
Arrow keys for looking around.

## GUI
There is a simple menu that lets you change some options of the renderer.

<div align=center>
<img src=img/menu.png width=60%>
</div>

GTAO Parameters:
+ Number of slices: the number of slices used to approximate the ao.
+ Number of samples per slice: the number of steps used to find the horizon angles along a slice per side.
+ Effect radius: the radius of the effect in scene units. Only samples less distant than this radius will be considered
for the horizon search.
+ Falloff start: the effect radius percentage at which the samples start to weight less in the horizon search.
+ Radius bounds: the bounds, in pixel, of the horizon search.

Temporal Reprojection Parameters:
+ Neighbor half size: the half size of the neighbor for neighbor clamping.
+ Depth threshold: the depth threshold used for history validation. If the previous pixel depth difference is more than
the threshold the history is rejected.
+ Normal threshold: the normal threshold used for history validation. If the cosine similarity with  the previous pixel
normal is less than the threshold the history is rejected.
+ Learning rate: how fast new information is incorporated into the history.

Bilateral Filter Parameters:
+ Filter half size: the half size of the filter.
+ Pixel sigma: the pixel distance band.
+ Depth sigma: the depth distance band.

General:
+ Temporal reprojection: enable/disable the temporal reprojection.
+ Bilateral filter: enable/disable the bilateral filter.
+ Energy restore approximation: enable/disable the approximation used in the paper to regain some lost energy.
+ Render mode: what to render to screen.