#version 100

precision mediump float;

varying vec2 vUV;

uniform sampler2D uTexture;

uniform float uRow;
uniform float uCurrentFrame;
uniform float uFramesPerRow;
uniform float uRowCount;

uniform bool uInverted;


#define DEBUG_ANIMATION 0

void main()
{
#if DEBUG_ANIMATION

    // Visualize UV coordinates as a gradient.
    vec3 color = vec3(
        vUV.x,
        vUV.y,
        0.2
    );

    // Animate origin circle size based on current frame.
    float frame = mod(uCurrentFrame, 6.0);

    float minRadius = 0.025;
    float maxRadius = 0.10;

    float radius = mix(
        minRadius,
        maxRadius,
        frame / 5.0
    );

    // Origin is at bottom-left.
    float distanceToOrigin = distance(vUV, vec2(0.0, 0.0));

    if (distanceToOrigin < radius) {
        color = vec3(1.0, 0.0, 0.0);
    }

    gl_FragColor = vec4(color, 1.0);

#else

    vec2 cellSize = vec2(
        1.0 / uFramesPerRow,
        1.0 / uRowCount
    );

    vec2 cellOffset = vec2(
        uCurrentFrame,
        uRow
    ) * cellSize;

    float fx = uInverted ? 1.0 - vUV.x : vUV.x;

    vec2 uv = vec2(
        cellOffset.x + fx * cellSize.x,
        cellOffset.y + (1.0 - vUV.y) * cellSize.y
    );

    gl_FragColor = texture2D(uTexture, uv);

#endif
}
