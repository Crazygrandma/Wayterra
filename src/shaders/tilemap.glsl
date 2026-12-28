#version 100
precision mediump float;

varying vec2 vUV;

uniform sampler2D tilesetTexture;
uniform float tileId;
uniform float tilesetSize;

#define DEBUG_TILE_COLORS 0

void main()
{
#if DEBUG_TILE_COLORS

    float borderSize = 0.04;

    bool border =
        vUV.x < borderSize ||
        vUV.x > 1.0 - borderSize ||
        vUV.y < borderSize ||
        vUV.y > 1.0 - borderSize;

    if (border) {
        gl_FragColor = vec4(1.0, 0.0, 1.0, 1.0);
    } else {
        gl_FragColor = vec4(0.3, 0.3, 0.3, 1.0);
    }

#else

    float tileSize = 1.0 / tilesetSize;

    float column = mod(tileId, tilesetSize);
    float row = floor(tileId / tilesetSize);

    vec2 uv = vec2(vUV.x, 1.0 - vUV.y);
    uv *= tileSize;

    uv.x += column * tileSize;
    uv.y += row * tileSize;

    gl_FragColor = texture2D(tilesetTexture, uv);

#endif
}











































