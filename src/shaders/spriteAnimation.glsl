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
