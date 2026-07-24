#include "GraphicsUtil.h"

#include <algorithm>
#include <cmath>
#include <windows.h>

// 这个工具函数本质上是在手动做一次“按像素拷贝，但跳过透明背景色”。
// 之所以不直接用最简单的贴图接口，是因为我们希望兼容带抠图底色的素材。
void drawImageTransparent(int x, int y, const IMAGE& image, COLORREF key, int tolerance)
{
    // 先拿到目标画布和源图片的尺寸，方便后续做边界裁剪。
    const int dstWidth = getwidth();
    const int dstHeight = getheight();
    const int srcWidth = image.getwidth();
    const int srcHeight = image.getheight();

    // 如果窗口缓冲区或图片缓冲区拿不到，说明当前无法安全绘制，直接返回即可。
    DWORD* dstBuffer = GetImageBuffer();
    DWORD* srcBuffer = GetImageBuffer(&image);
    if (!dstBuffer || !srcBuffer) {
        return;
    }

    // 当调用方没有手动指定透明色时，默认取图片左上角像素作为抠图颜色。
    // 这是很多 2D 游戏素材里很常见的约定。
    const COLORREF sampleKey = (key == CLR_INVALID)
        ? RGB(GetRValue(srcBuffer[0]), GetGValue(srcBuffer[0]), GetBValue(srcBuffer[0]))
        : key;

    // 先算出真正要画到屏幕上的矩形范围，避免访问越界。
    const int drawLeft = (std::max)(0, x);
    const int drawTop = (std::max)(0, y);
    const int drawRight = (std::min)(dstWidth, x + srcWidth);
    const int drawBottom = (std::min)(dstHeight, y + srcHeight);

    // 逐像素扫描源图：
    // 1. 如果像素本身透明，跳过；
    // 2. 如果颜色接近抠图底色，也跳过；
    // 3. 其余像素写入目标缓冲区。
    for (int dstY = drawTop; dstY < drawBottom; ++dstY) {
        const int localY = dstY - y;
        for (int dstX = drawLeft; dstX < drawRight; ++dstX) {
            const int localX = dstX - x;
            const DWORD srcPixel = srcBuffer[localY * srcWidth + localX];
            const BYTE alpha = static_cast<BYTE>((srcPixel >> 24) & 0xFF);
            const int dr = std::abs(static_cast<int>(GetRValue(srcPixel)) - static_cast<int>(GetRValue(sampleKey)));
            const int dg = std::abs(static_cast<int>(GetGValue(srcPixel)) - static_cast<int>(GetGValue(sampleKey)));
            const int db = std::abs(static_cast<int>(GetBValue(srcPixel)) - static_cast<int>(GetBValue(sampleKey)));

            // tolerance 的存在，是为了容忍素材边缘并非绝对纯色的情况，
            // 否则会在图片四周留下明显的紫边或杂色。
            if (alpha == 0 || (dr <= tolerance && dg <= tolerance && db <= tolerance)) {
                continue;
            }

            dstBuffer[dstY * dstWidth + dstX] = srcPixel;
        }
    }
}
