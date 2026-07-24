#pragma once

#include <graphics.h>

// 这里定义“把哪种颜色当作透明背景”的默认规则。
// 很多 2D 素材会把纯紫色或接近紫色作为抠图底色，所以项目统一在这里处理。
constexpr COLORREF kChromaKey = RGB(255, 0, 255);
constexpr int kChromaTolerance = 42;

// drawImageTransparent 的目标是把图片绘制到窗口上，同时忽略透明像素或抠图背景色。
// 这样即使素材没有完美的 alpha 通道，也能较自然地贴到游戏画面里。
void drawImageTransparent(int x, int y, const IMAGE& image,
                          COLORREF key = CLR_INVALID,
                          int tolerance = kChromaTolerance);
