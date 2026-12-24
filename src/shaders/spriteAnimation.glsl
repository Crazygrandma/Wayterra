#version 100

precision mediump float;

varying vec2 vUV;

uniform sampler2D uTexture;

uniform float uRow;
uniform float uCurrentFrame;
uniform float uFramesPerRow;
uniform float uRowCount;

uniform bool uInverted;

void main()
{
    // DEBUG: Visualize current frame
    // float frame = mod(uCurrentFrame, 6.0);
    //
    // vec3 colors[6];
    // colors[0] = vec3(1.0, 0.0, 0.0);
    // colors[1] = vec3(0.0, 1.0, 0.0);
    // colors[2] = vec3(0.0, 0.0, 1.0);
    // colors[3] = vec3(1.0, 1.0, 0.0);
    // colors[4] = vec3(1.0, 0.0, 1.0);
    // colors[5] = vec3(0.0, 1.0, 1.0);
    //
    // gl_FragColor = vec4(colors[int(frame)], 1.0);


    // Size of one cell in UV space
    vec2 cellSize = vec2(
        1.0 / uFramesPerRow,
        1.0 / uRowCount
    );

    // Select horizontal and vertical cell
    vec2 cellOffset = vec2(
        uCurrentFrame,
        uRow
    ) * cellSize;

    // Mirror horizontally within the selected cell
    float fx = uInverted ? 1.0 - vUV.x : vUV.x;

    vec2 uv = vec2(
        cellOffset.x + fx * cellSize.x,
        cellOffset.y + (1.0 - vUV.y) * cellSize.y
    );

    gl_FragColor = texture2D(uTexture, uv);
}
