Texturing sprite animation and orthographic camera program with OpenGL and C++ by Christian Jamieson

This carries on from the first project where I was rendering the hexagons
This time I built on that with textures sprite animation and a moving camera

What it is:
A program showing four texture examples using the same textured quad
The top left quad tiles Sprite A twice across and twice down
The top middle quad mixes Sprite A and Sprite B using a changing sine value
The top right quad flips Sprite A horizontally every second
The bottom left quad shows Sprite B blending its transparent parts over the background

The bottom right quad plays the imported spritesheet at 30 frames per second
The sheet has 8 columns and 2 rows so it loops through 16 frames

The camera uses an orthographic view and moves left and right on its own
All of the quads use the same camera so they move together

Controls:
Press Escape to close the program
