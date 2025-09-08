#include "cGame.h"

// 删除控制台窗口
#pragma comment(linker, "/subsystem:\"windows\" /entry:\"mainCRTStartup\"")

cGame Game; // 游戏对象

// 窗口大小变化回调函数
void AppReshape(int w, int h)
{
    Game.Reshape(w, h);
}

// 渲染回调函数
void AppRender()
{
    Game.Render();
}

// 键盘按键按下回调函数
void AppKeyboard(unsigned char key, int x, int y)
{
    Game.ReadKeyboard(key, x, y, true);
}

// 键盘按键释放回调函数
void AppKeyboardUp(unsigned char key, int x, int y)
{
    Game.ReadKeyboard(key, x, y, false);
}

// 特殊键按下回调函数
void AppSpecialKeys(int key, int x, int y)
{
    Game.ReadSpecialKeyboard(key, x, y, true);
}

// 特殊键释放回调函数
void AppSpecialKeysUp(int key, int x, int y)
{
    Game.ReadSpecialKeyboard(key, x, y, false);
}

// 鼠标按键回调函数
void AppMouse(int button, int state, int x, int y)
{
    Game.ReadMouse(button, state, x, y);
}

// 鼠标移动回调函数
void AppMouseMotion(int x, int y)
{
    Game.ReadMouseMotion(x, y);
}

// 空闲回调函数
void AppIdle()
{
    if (!Game.Loop()) exit(0);
}

// 主函数
void main(int argc, char** argv)
{
    int res_x, res_y, pos_x, pos_y;

    // GLUT 初始化
    glutInit(&argc, argv);

    // 使用双缓冲区和 RGBA 模式
    glutInitDisplayMode(GLUT_DEPTH | GLUT_RGBA | GLUT_ALPHA | GLUT_DOUBLE);

    // 创建居中的窗口
    res_x = glutGet(GLUT_SCREEN_WIDTH);
    res_y = glutGet(GLUT_SCREEN_HEIGHT);
    pos_x = (res_x >> 1) - (SCREEN_WIDTH >> 1);
    pos_y = (res_y >> 1) - (SCREEN_HEIGHT >> 1);

    glutInitWindowPosition(pos_x, pos_y);
    glutInitWindowSize(SCREEN_WIDTH, SCREEN_HEIGHT);
    glutCreateWindow("Rolling ball");
    glutFullScreen();

    /*glutGameModeString("800x600:32");
    glutEnterGameMode();*/

    // 隐藏默认光标
    glutSetCursor(GLUT_CURSOR_NONE);

    // 注册回调函数
    glutReshapeFunc(AppReshape);
    glutDisplayFunc(AppRender);
    glutKeyboardFunc(AppKeyboard);
    glutKeyboardUpFunc(AppKeyboardUp);
    glutSpecialFunc(AppSpecialKeys);
    glutSpecialUpFunc(AppSpecialKeysUp);
    glutMouseFunc(AppMouse);
    glutMotionFunc(AppMouseMotion);
    glutPassiveMotionFunc(AppMouseMotion);
    glutIdleFunc(AppIdle);

    // GLEW 初始化
    GLint GlewInitResult = glewInit();
    if (GLEW_OK != GlewInitResult)
    {
        printf("ERROR: %s\n", glewGetErrorString(GlewInitResult));
        exit(EXIT_FAILURE);
    }

    // 游戏初始化
    Game.Init(1);

    // 应用程序主循环
    glutMainLoop();
}
