#include <graphics.h>
#include <conio.h>
#include <math.h>
#include <dos.h>

int main()
{
    int gd = DETECT, gm;
    initgraph(&gd,&gm,"");

    int screenWidth = getmaxx();
    int screenHeight = getmaxy();

    int VP_x = screenWidth / 2;
    int VP_y = 50;

    int laneBottomWidth = 600; // increased lane width for bigger road

    float d = 0.0;
    float step = 0.005;

    int activePage = 0;

    while(!kbhit())
    {
        setactivepage(activePage);
        cleardevice();

        // Road
        int leftX_top = VP_x - 20;  // widen the top a bit for perspective
        int rightX_top = VP_x + 20;

        int leftX_bottom = VP_x - laneBottomWidth / 2;
        int rightX_bottom = VP_x + laneBottomWidth / 2;

        int road[] = {leftX_top, VP_y,
                      rightX_top, VP_y,
                      rightX_bottom, screenHeight,
                      leftX_bottom, screenHeight};

        setfillstyle(SOLID_FILL, DARKGRAY);
        fillpoly(4, road);

        // Lane lines
        setcolor(WHITE);
        int numLines = 25; // more lines for longer lane
        for(int i = 0; i < numLines; i++)
        {
            float t1 = i * 1.0 / numLines;
            float t2 = (i + 0.5) / numLines;

            int x1 = leftX_top + (leftX_bottom - leftX_top) * t1;
            int y1 = VP_y + (screenHeight - VP_y) * t1;
            int x2 = leftX_top + (leftX_bottom - leftX_top) * t2;
            int y2 = VP_y + (screenHeight - VP_y) * t2;
            line(x1, y1, x2, y2);

            x1 = rightX_top + (rightX_bottom - rightX_top) * t1;
            x2 = rightX_top + (rightX_bottom - rightX_top) * t2;
            line(x1, y1, x2, y2);
        }

        // Car scale - start very small at the top
        float scale = 0.05 + 0.95 * (1 - pow(1 - d, 2));
        int carWidth = 180 * scale;
        int carHeight = 90 * scale;

        int carX = VP_x - carWidth / 2;
        int carY = VP_y + (screenHeight - VP_y) * d - carHeight;

        // Draw car sprite
        readimagefile("C:/Users/Acer/Downloads/mycar.bmp",
                      carX, carY,
                      carX + carWidth,
                      carY + carHeight);

        // Update animation
        d += step;
        if(d > 1)
            d = 0;

        // Page flipping
        setvisualpage(activePage);
        activePage = 1 - activePage;

        delay(20);
    }

    getch();
    closegraph();
}
