#include "../all_bindings.h"

#undef small
extern double scratchValues[40];
extern unsigned char drawBrightness;

void drawRotaGraphDouble(double x, double y, double scale, double angle, int graph, int trans, int turn)
{
    DrawRotaGraphF((float)x, (float)y, scale, angle, graph, trans, turn);
}

void drawModiGraphDouble(double x1, double y1, double x2, double y2, double x3, double y3, double x4, double y4, int graph, int trans)
{
    DrawModiGraphF((float)x1, (float)y1, (float)x2, (float)y2, (float)x3, (float)y3, (float)x4, (float)y4, graph, trans);
}

void drawFieldGraph(int x, int y, int graph, int trans)
{
    DrawGraph(x + (int)shakeState.screenOffsetX + 32, y + (int)shakeState.screenOffsetY + 16, graph, trans);
}

void drawCenterText(double x, double y, const char *text, int color, int font)
{
    DrawStringToHandle((int)x - GetDrawFormatStringWidthToHandle(font, text) / 2, (int)y,
                       text, color, font);
}

void drawCenterFormat(double x, double y, int color, const char *text)
{
    DrawFormatString((int)x - GetDrawStringWidth(text, strlen(text)) / 2, (int)y, color, text);
}

void drawRightText(double x, double y, const char *text, int color, int font)
{
    DrawStringToHandle((int)x - GetDrawFormatStringWidthToHandle(font, text) + 32, (int)y + 16,
                       text, color, font);
}

void setScaledDrawBright(double r, double g, double b)
{
    SetDrawBright((int)(drawBrightness * r), (int)(drawBrightness * g), (int)(drawBrightness * b));
}

void drawFieldRotaGraph(double x, double y, double scale, double angle, int graph, int trans, int turn)
{
    drawRotaGraphDouble((float)x + 32.0 + shakeState.screenOffsetX, (float)y + 16.0 + shakeState.screenOffsetY,
                        scale, angle, graph, trans, turn);
}

void drawFieldModiGraph(double x1, double y1, double x2, double y2, double x3, double y3, double x4, double y4, int graph, int trans)
{
    drawModiGraphDouble((float)x1 + 32.0 + shakeState.screenOffsetX, (float)y1 + 16.0 + shakeState.screenOffsetY,
                        (float)x2 + 32.0 + shakeState.screenOffsetX, (float)y2 + 16.0 + shakeState.screenOffsetY,
                        (float)x3 + 32.0 + shakeState.screenOffsetX, (float)y3 + 16.0 + shakeState.screenOffsetY,
                        (float)x4 + 32.0 + shakeState.screenOffsetX, (float)y4 + 16.0 + shakeState.screenOffsetY, graph, trans);
}

int decimalDigit(int number, int place)
{
    if (place == 0)
        return number % 10;
    else
        return number / (int)pow(10.0, place) % 10;
}

void drawItems()
{
    for(int i=0;i<100;i++)
        if(items[i].active==1)
            drawFieldRotaGraph(items[i].x,items[i].y,1.0,0.0,itemGraphs[items[i].kind],TRUE,FALSE);
}

void drawEnemies()
{
    int i;
    for(i=0;i<80;i++)
    {
        if(enemies[i].active==1)
        {
            if(enemies[i].kind>=100)
            {
                drawFieldRotaGraph(enemies[i].x,enemies[i].y,1.0,0.0,fairyGraphs[enemies[i].kind-100][enemies[i].unknown32],TRUE,enemies[i].unknown16==1);
                unsigned int color;
                switch(enemies[i].kind-100)
                {
                case 0: color=GetColor(255,64,64);break;
                case 1: color=GetColor(64,64,255);break;
                case 2: color=GetColor(64,255,64);break;
                case 3: color=GetColor(64,255,255);break;
                case 4: color=GetColor(255,255,64);break;
                case 5: color=GetColor(255,64,255);break;
                }
                int width=(int)((double)enemies[i].health/enemies[i].maxHealth*24.0);
                DrawLine((int)enemies[i].x+20,(int)enemies[i].y-9,(int)enemies[i].x+width+20,(int)enemies[i].y-9,GetColor(32,32,32),1);
                DrawLine((int)enemies[i].x+20,(int)enemies[i].y-10,(int)enemies[i].x+width+20,(int)enemies[i].y-10,color,1);
            }
            else if(enemies[i].kind>=10)
            {
                int kind=enemies[i].kind-10;
                SetDrawBlendMode(DX_BLENDMODE_ALPHA,bossState.specialDisplayValue);
                switch(kind)
                {
                case 0:

                    if(enemies[i].unknown44==3)
                    {
                        drawFieldRotaGraph(enemies[i].x,enemies[i].y,1.0,0.0,bossGraphs[kind][12+enemies[i].unknown52],TRUE,FALSE);
                        enemies[i].unknown48++;
                        if(enemies[i].unknown48==5)
                        {
                            if(enemies[i].unknown52<=2) enemies[i].unknown52++;
                            enemies[i].unknown48=0;
                        }
                    }

                    else if(enemies[i].x>enemies[i].unknown112+0.1)
                    {
                        if(enemies[i].unknown44==0)
                        {
                            enemies[i].unknown48=0;
                            enemies[i].unknown52=0;
                        }
                        enemies[i].unknown44=1;
                        drawFieldRotaGraph(enemies[i].x,enemies[i].y,1.0,0.0,bossGraphs[kind][4+enemies[i].unknown52],TRUE,FALSE);
                        enemies[i].unknown48++;
                        if(enemies[i].unknown48==5)
                        {
                            if(enemies[i].unknown52<=2) enemies[i].unknown52++;
                            enemies[i].unknown48=0;
                        }
                    }
                    else if(enemies[i].x<enemies[i].unknown112-0.1)
                    {
                        if(enemies[i].unknown44==0)
                        {
                            enemies[i].unknown48=0;
                            enemies[i].unknown52=0;
                        }
                        enemies[i].unknown44=2;
                        drawFieldRotaGraph(enemies[i].x,enemies[i].y,1.0,0.0,bossGraphs[kind][8+enemies[i].unknown52],TRUE,FALSE);
                        enemies[i].unknown48++;
                        if(enemies[i].unknown48==5)
                        {
                            if(enemies[i].unknown52<=2) enemies[i].unknown52++;
                            enemies[i].unknown48=0;
                        }
                    }
                    else
                    {

                        if(enemies[i].unknown44==1 || enemies[i].unknown44==2)
                        {
                            enemies[i].unknown48=0;
                            enemies[i].unknown52=0;
                        }
                        enemies[i].unknown44=0;

                        if(enemies[i].unknown52==-1)
                        {
                            drawFieldRotaGraph(enemies[i].x,enemies[i].y,1.0,0.0,bossGraphs[kind][1],TRUE,FALSE);
                            enemies[i].unknown48++;
                            if(enemies[i].unknown48==10)
                            {
                                enemies[i].unknown52=0;
                                enemies[i].unknown48=0;
                            }
                        }
                        else
                        {
                            drawFieldRotaGraph(enemies[i].x,enemies[i].y,1.0,0.0,bossGraphs[kind][enemies[i].unknown52],TRUE,FALSE);
                            enemies[i].unknown48++;
                            if(enemies[i].unknown48==10)
                            {
                                enemies[i].unknown52++;
                                if(enemies[i].unknown52==4) enemies[i].unknown52=0;
                                else if(enemies[i].unknown52==3)
                                {
                                    if(nextSequenceValue(5)!=0) enemies[i].unknown52=-1;
                                }
                                enemies[i].unknown48=0;
                            }
                        }
                    }
                    break;
                case 1:

                    if(enemies[i].unknown44==3)
                    {
                        drawFieldRotaGraph(enemies[i].x,enemies[i].y,1.0,0.0,bossGraphs[kind][12+enemies[i].unknown52],TRUE,FALSE);
                        enemies[i].unknown48++;
                        if(enemies[i].unknown48==8)
                        {
                            enemies[i].unknown52++;
                            if(enemies[i].unknown52==4) enemies[i].unknown52=0;
                            enemies[i].unknown48=0;
                        }
                    }

                    else if(enemies[i].x>enemies[i].unknown112+0.1)
                    {
                        if(enemies[i].unknown44==0)
                        {
                            enemies[i].unknown48=0;
                            enemies[i].unknown52=0;
                        }
                        enemies[i].unknown44=1;
                        drawFieldRotaGraph(enemies[i].x,enemies[i].y,1.0,0.0,bossGraphs[kind][4+enemies[i].unknown52],TRUE,FALSE);
                        enemies[i].unknown48++;
                        if(enemies[i].unknown48==5)
                        {
                            if(enemies[i].unknown52<=2) enemies[i].unknown52++;
                            enemies[i].unknown48=0;
                        }
                    }
                    else if(enemies[i].x<enemies[i].unknown112-0.1)
                    {
                        if(enemies[i].unknown44==0)
                        {
                            enemies[i].unknown48=0;
                            enemies[i].unknown52=0;
                        }
                        enemies[i].unknown44=2;
                        drawFieldRotaGraph(enemies[i].x,enemies[i].y,1.0,0.0,bossGraphs[kind][8+enemies[i].unknown52],TRUE,FALSE);
                        enemies[i].unknown48++;
                        if(enemies[i].unknown48==5)
                        {
                            if(enemies[i].unknown52<=2) enemies[i].unknown52++;
                            enemies[i].unknown48=0;
                        }
                    }
                    else
                    {

                        if(enemies[i].unknown44==1 || enemies[i].unknown44==2)
                        {
                            enemies[i].unknown48=0;
                            enemies[i].unknown52=0;
                        }
                        enemies[i].unknown44=0;

                        if(enemies[i].unknown52==-1)
                        {
                            drawFieldRotaGraph(enemies[i].x,enemies[i].y,1.0,0.0,bossGraphs[kind][1],TRUE,FALSE);
                            enemies[i].unknown48++;
                            if(enemies[i].unknown48==8)
                            {
                                enemies[i].unknown52=0;
                                enemies[i].unknown48=0;
                            }
                        }
                        else
                        {
                            drawFieldRotaGraph(enemies[i].x,enemies[i].y,1.0,0.0,bossGraphs[kind][enemies[i].unknown52],TRUE,FALSE);
                            enemies[i].unknown48++;
                            if(enemies[i].unknown48==8)
                            {
                                enemies[i].unknown52++;
                                if(enemies[i].unknown52==4) enemies[i].unknown52=0;
                                else if(enemies[i].unknown52==3)
                                {
                                    if(nextSequenceValue(5)!=0) enemies[i].unknown52=-1;
                                }
                                enemies[i].unknown48=0;
                            }
                        }
                    }
                    break;
                case 2:

                        if(enemies[i].unknown52==-1)
                        {
                            drawFieldRotaGraph(enemies[i].x,enemies[i].y,1.0,0.0,bossGraphs[kind][1],TRUE,FALSE);
                            enemies[i].unknown48++;
                            if(enemies[i].unknown48==10)
                            {
                                enemies[i].unknown52=0;
                                enemies[i].unknown48=0;
                            }
                        }
                        else
                        {
                            drawFieldRotaGraph(enemies[i].x,enemies[i].y,1.0,0.0,bossGraphs[kind][enemies[i].unknown52],TRUE,FALSE);
                            enemies[i].unknown48++;
                            if(enemies[i].unknown48==10)
                            {
                                enemies[i].unknown52++;
                                if(enemies[i].unknown52==4) enemies[i].unknown52=0;
                                else if(enemies[i].unknown52==3)
                                {
                                    if(nextSequenceValue(5)!=0) enemies[i].unknown52=-1;
                                }
                                enemies[i].unknown48=0;
                            }
                        }
                    break;
                case 3:

                    if(enemies[i].unknown44==3)
                    {
                        drawFieldRotaGraph(enemies[i].x,enemies[i].y,1.0,0.0,bossGraphs[kind][12+enemies[i].unknown52],TRUE,FALSE);
                        enemies[i].unknown48++;
                        if(enemies[i].unknown48==10)
                        {
                            enemies[i].unknown52++;
                            if(enemies[i].unknown52==4)
                            {
                                enemies[i].unknown44=0;
                                enemies[i].unknown52=0;
                            }
                            enemies[i].unknown48=0;
                        }
                    }

                    else if(enemies[i].x>enemies[i].unknown112+0.1)
                    {
                        if(enemies[i].unknown44==0)
                        {
                            enemies[i].unknown48=0;
                            enemies[i].unknown52=0;
                        }
                        enemies[i].unknown44=1;
                        drawFieldRotaGraph(enemies[i].x,enemies[i].y,1.0,0.0,bossGraphs[kind][4+enemies[i].unknown52],TRUE,FALSE);
                        enemies[i].unknown48++;
                        if(enemies[i].unknown48==5)
                        {
                            if(enemies[i].unknown52<=2) enemies[i].unknown52++;
                            enemies[i].unknown48=0;
                        }
                    }
                    else if(enemies[i].x<enemies[i].unknown112-0.1)
                    {
                        if(enemies[i].unknown44==0)
                        {
                            enemies[i].unknown48=0;
                            enemies[i].unknown52=0;
                        }
                        enemies[i].unknown44=2;
                        drawFieldRotaGraph(enemies[i].x,enemies[i].y,1.0,0.0,bossGraphs[kind][8+enemies[i].unknown52],TRUE,FALSE);
                        enemies[i].unknown48++;
                        if(enemies[i].unknown48==5)
                        {
                            if(enemies[i].unknown52<=2) enemies[i].unknown52++;
                            enemies[i].unknown48=0;
                        }
                    }
                    else
                    {

                        if(enemies[i].unknown44==1 || enemies[i].unknown44==2)
                        {
                            enemies[i].unknown48=0;
                            enemies[i].unknown52=0;
                        }
                        enemies[i].unknown44=0;

                        if(enemies[i].unknown52==-1)
                        {
                            drawFieldRotaGraph(enemies[i].x,enemies[i].y,1.0,0.0,bossGraphs[kind][1],TRUE,FALSE);
                            enemies[i].unknown48++;
                            if(enemies[i].unknown48==10)
                            {
                                enemies[i].unknown52=0;
                                enemies[i].unknown48=0;
                            }
                        }
                        else
                        {
                            drawFieldRotaGraph(enemies[i].x,enemies[i].y,1.0,0.0,bossGraphs[kind][enemies[i].unknown52],TRUE,FALSE);
                            enemies[i].unknown48++;
                            if(enemies[i].unknown48==10)
                            {
                                enemies[i].unknown52++;
                                if(enemies[i].unknown52==4) enemies[i].unknown52=0;
                                else if(enemies[i].unknown52==3)
                                {
                                    if(nextSequenceValue(5)!=0) enemies[i].unknown52=-1;
                                }
                                enemies[i].unknown48=0;
                            }
                        }
                    }
                    break;
                case 4:
                {
                    double scale;
                    if(sceneMode==3 && subMode==3 && sceneProgress==6) scale=scratchValues[0];
                    else scale=1.0;

                    if(enemies[i].unknown44==3)
                    {
                        drawFieldRotaGraph(enemies[i].x,enemies[i].y,scale,0.0,bossGraphs[kind][12+enemies[i].unknown52],TRUE,FALSE);
                        enemies[i].unknown48++;
                        if(enemies[i].unknown48==10)
                        {
                            enemies[i].unknown52++;
                            if(enemies[i].unknown52==4)
                            {
                                enemies[i].unknown44=0;
                                enemies[i].unknown52=0;
                            }
                            enemies[i].unknown48=0;
                        }
                    }

                    else if(enemies[i].x>enemies[i].unknown112+0.1)
                    {
                        if(enemies[i].unknown44==0)
                        {
                            enemies[i].unknown48=0;
                            enemies[i].unknown52=0;
                        }
                        enemies[i].unknown44=1;
                        drawFieldRotaGraph(enemies[i].x,enemies[i].y,scale,0.0,bossGraphs[kind][4+enemies[i].unknown52],TRUE,FALSE);
                        enemies[i].unknown48++;
                        if(enemies[i].unknown48==5)
                        {
                            if(enemies[i].unknown52<=2) enemies[i].unknown52++;
                            enemies[i].unknown48=0;
                        }
                    }
                    else if(enemies[i].x<enemies[i].unknown112-0.1)
                    {
                        if(enemies[i].unknown44==0)
                        {
                            enemies[i].unknown48=0;
                            enemies[i].unknown52=0;
                        }
                        enemies[i].unknown44=2;
                        drawFieldRotaGraph(enemies[i].x,enemies[i].y,scale,0.0,bossGraphs[kind][8+enemies[i].unknown52],TRUE,FALSE);
                        enemies[i].unknown48++;
                        if(enemies[i].unknown48==5)
                        {
                            if(enemies[i].unknown52<=2) enemies[i].unknown52++;
                            enemies[i].unknown48=0;
                        }
                    }
                    else
                    {

                        if(enemies[i].unknown44==1 || enemies[i].unknown44==2)
                        {
                            enemies[i].unknown48=0;
                            enemies[i].unknown52=0;
                        }
                        enemies[i].unknown44=0;

                        if(enemies[i].unknown52==-1)
                        {
                            drawFieldRotaGraph(enemies[i].x,enemies[i].y,scale,0.0,bossGraphs[kind][1],TRUE,FALSE);
                            enemies[i].unknown48++;
                            if(enemies[i].unknown48==10)
                            {
                                enemies[i].unknown52=0;
                                enemies[i].unknown48=0;
                            }
                        }
                        else
                        {
                            drawFieldRotaGraph(enemies[i].x,enemies[i].y,scale,0.0,bossGraphs[kind][enemies[i].unknown52],TRUE,FALSE);
                            enemies[i].unknown48++;
                            if(enemies[i].unknown48==10)
                            {
                                enemies[i].unknown52++;
                                if(enemies[i].unknown52==4) enemies[i].unknown52=0;
                                else if(enemies[i].unknown52==3)
                                {
                                    if(nextSequenceValue(5)!=0) enemies[i].unknown52=-1;
                                }
                                enemies[i].unknown48=0;
                            }
                        }
                    }
                    break;
                }
                case 5:

                    if(enemies[i].unknown44==3)
                    {
                        drawFieldRotaGraph(enemies[i].x,enemies[i].y,1.0,0.0,bossGraphs[kind][12+enemies[i].unknown52],TRUE,FALSE);
                        if(enemies[i].unknown52<=2)
                        {
                            enemies[i].unknown48++;
                            if(enemies[i].unknown48==8)
                            {
                                enemies[i].unknown52++;
                                enemies[i].unknown48=0;
                            }
                        }
                        else
                        {
                            enemies[i].unknown48++;
                            if(enemies[i].unknown48==16)
                            {
                                enemies[i].unknown44=0;
                                enemies[i].unknown52=0;
                                enemies[i].unknown48=0;
                            }
                        }
                    }
                    else if(enemies[i].unknown44==4)
                    {
                        drawFieldRotaGraph(enemies[i].x,enemies[i].y,1.0,0.0,bossGraphs[kind][12+enemies[i].unknown52],TRUE,FALSE);
                        if(enemies[i].unknown52<=2)
                        {
                            enemies[i].unknown48++;
                            if(enemies[i].unknown48==10)
                            {
                                enemies[i].unknown52++;
                                enemies[i].unknown48=0;
                            }
                        }
                        else
                        {
                            enemies[i].unknown48++;
                            if(enemies[i].unknown48==40)
                            {
                                enemies[i].unknown44=5;
                                enemies[i].unknown52=0;
                                enemies[i].unknown48=0;
                            }
                        }
                    }
                    else if(enemies[i].unknown44==5)
                    {
                        drawFieldRotaGraph(enemies[i].x,enemies[i].y,1.0,0.0,bossGraphs[kind][12+enemies[i].unknown52],TRUE,TRUE);
                        if(enemies[i].unknown52<=2)
                        {
                            enemies[i].unknown48++;
                            if(enemies[i].unknown48==10)
                            {
                                enemies[i].unknown52++;
                                enemies[i].unknown48=0;
                            }
                        }
                        else
                        {
                            enemies[i].unknown48++;
                            if(enemies[i].unknown48==40)
                            {
                                enemies[i].unknown44=4;
                                enemies[i].unknown52=0;
                                enemies[i].unknown48=0;
                            }
                        }
                    }

                    else if(enemies[i].x>enemies[i].unknown112+0.1)
                    {
                        if(enemies[i].unknown44==0)
                        {
                            enemies[i].unknown48=0;
                            enemies[i].unknown52=0;
                        }
                        enemies[i].unknown44=1;
                        drawFieldRotaGraph(enemies[i].x,enemies[i].y,1.0,0.0,bossGraphs[kind][4+enemies[i].unknown52],TRUE,FALSE);
                        enemies[i].unknown48++;
                        if(enemies[i].unknown48==5)
                        {
                            if(enemies[i].unknown52<=2) enemies[i].unknown52++;
                            enemies[i].unknown48=0;
                        }
                    }
                    else if(enemies[i].x<enemies[i].unknown112-0.1)
                    {
                        if(enemies[i].unknown44==0)
                        {
                            enemies[i].unknown48=0;
                            enemies[i].unknown52=0;
                        }
                        enemies[i].unknown44=2;
                        drawFieldRotaGraph(enemies[i].x,enemies[i].y,1.0,0.0,bossGraphs[kind][8+enemies[i].unknown52],TRUE,FALSE);
                        enemies[i].unknown48++;
                        if(enemies[i].unknown48==5)
                        {
                            if(enemies[i].unknown52<=2) enemies[i].unknown52++;
                            enemies[i].unknown48=0;
                        }
                    }
                    else
                    {

                        if(enemies[i].unknown44==1 || enemies[i].unknown44==2)
                        {
                            enemies[i].unknown48=0;
                            enemies[i].unknown52=0;
                        }
                        enemies[i].unknown44=0;

                        drawFieldRotaGraph(enemies[i].x,enemies[i].y,1.0,0.0,bossGraphs[kind][enemies[i].unknown52],TRUE,FALSE);
                        enemies[i].unknown48++;
                        if(enemies[i].unknown48==8)
                        {
                            enemies[i].unknown52++;
                            if(enemies[i].unknown52==4) enemies[i].unknown52=0;
                            enemies[i].unknown48=0;
                        }
                    }
                    break;
                case 6:

                    if(enemies[i].unknown44==3)
                    {
                        drawFieldRotaGraph(enemies[i].x,enemies[i].y,1.0,0.0,bossGraphs[kind][12+enemies[i].unknown52],TRUE,FALSE);
                        if(enemies[i].unknown52<=1)
                        {
                            enemies[i].unknown48++;
                            if(enemies[i].unknown48==10)
                            {
                                enemies[i].unknown52++;
                                enemies[i].unknown48=0;
                            }
                        }
                        else if(enemies[i].unknown52==2)
                        {
                            enemies[i].unknown48++;
                            if(enemies[i].unknown48==3)
                            {
                                enemies[i].unknown52=3;
                                enemies[i].unknown48=0;
                            }
                        }
                        else
                        {
                            enemies[i].unknown48++;
                            if(enemies[i].unknown48==3)
                            {
                                enemies[i].unknown52=2;
                                enemies[i].unknown48=0;
                            }
                        }
                    }

                    else if(enemies[i].x>enemies[i].unknown112+0.1)
                    {
                        if(enemies[i].unknown44==0)
                        {
                            enemies[i].unknown48=0;
                            enemies[i].unknown52=0;
                        }
                        enemies[i].unknown44=1;
                        drawFieldRotaGraph(enemies[i].x,enemies[i].y,1.0,0.0,bossGraphs[kind][4+enemies[i].unknown52],TRUE,FALSE);
                        enemies[i].unknown48++;
                        if(enemies[i].unknown48==5)
                        {
                            if(enemies[i].unknown52<=2) enemies[i].unknown52++;
                            enemies[i].unknown48=0;
                        }
                    }
                    else if(enemies[i].x<enemies[i].unknown112-0.1)
                    {
                        if(enemies[i].unknown44==0)
                        {
                            enemies[i].unknown48=0;
                            enemies[i].unknown52=0;
                        }
                        enemies[i].unknown44=2;
                        drawFieldRotaGraph(enemies[i].x,enemies[i].y,1.0,0.0,bossGraphs[kind][8+enemies[i].unknown52],TRUE,FALSE);
                        enemies[i].unknown48++;
                        if(enemies[i].unknown48==5)
                        {
                            if(enemies[i].unknown52<=2) enemies[i].unknown52++;
                            enemies[i].unknown48=0;
                        }
                    }
                    else
                    {

                        if(enemies[i].unknown44==1 || enemies[i].unknown44==2)
                        {
                            enemies[i].unknown48=0;
                            enemies[i].unknown52=0;
                        }
                        enemies[i].unknown44=0;

                        if(enemies[i].unknown52==-1)
                        {
                            drawFieldRotaGraph(enemies[i].x,enemies[i].y,1.0,0.0,bossGraphs[kind][1],TRUE,FALSE);
                            enemies[i].unknown48++;
                            if(enemies[i].unknown48==10)
                            {
                                enemies[i].unknown52=0;
                                enemies[i].unknown48=0;
                            }
                        }
                        else
                        {
                            drawFieldRotaGraph(enemies[i].x,enemies[i].y,1.0,0.0,bossGraphs[kind][enemies[i].unknown52],TRUE,FALSE);
                            enemies[i].unknown48++;
                            if(enemies[i].unknown48==10)
                            {
                                enemies[i].unknown52++;
                                if(enemies[i].unknown52==4) enemies[i].unknown52=0;
                                else if(enemies[i].unknown52==3)
                                {
                                    if(nextSequenceValue(5)!=0) enemies[i].unknown52=-1;
                                }
                                enemies[i].unknown48=0;
                            }
                        }
                    }
                    break;
                case 7:

                    if(enemies[i].unknown44==3)
                    {
                        drawFieldRotaGraph(enemies[i].x,enemies[i].y,1.0,0.0,bossGraphs[kind][12+enemies[i].unknown52],TRUE,FALSE);
                        enemies[i].unknown48++;
                        if(enemies[i].unknown48==10)
                        {
                            enemies[i].unknown52++;
                            if(enemies[i].unknown52==4)
                            {
                                enemies[i].unknown44=0;
                                enemies[i].unknown52=0;
                            }
                            enemies[i].unknown48=0;
                        }
                    }

                    else if(enemies[i].x>enemies[i].unknown112+0.1)
                    {
                        if(enemies[i].unknown44==0)
                        {
                            enemies[i].unknown48=0;
                            enemies[i].unknown52=0;
                        }
                        enemies[i].unknown44=1;
                        drawFieldRotaGraph(enemies[i].x,enemies[i].y,1.0,0.0,bossGraphs[kind][4+enemies[i].unknown52],TRUE,FALSE);
                        enemies[i].unknown48++;
                        if(enemies[i].unknown48==5)
                        {
                            if(enemies[i].unknown52<=2) enemies[i].unknown52++;
                            enemies[i].unknown48=0;
                        }
                    }
                    else if(enemies[i].x<enemies[i].unknown112-0.1)
                    {
                        if(enemies[i].unknown44==0)
                        {
                            enemies[i].unknown48=0;
                            enemies[i].unknown52=0;
                        }
                        enemies[i].unknown44=2;
                        drawFieldRotaGraph(enemies[i].x,enemies[i].y,1.0,0.0,bossGraphs[kind][8+enemies[i].unknown52],TRUE,FALSE);
                        enemies[i].unknown48++;
                        if(enemies[i].unknown48==5)
                        {
                            if(enemies[i].unknown52<=2) enemies[i].unknown52++;
                            enemies[i].unknown48=0;
                        }
                    }
                    else
                    {

                        if(enemies[i].unknown44==1 || enemies[i].unknown44==2)
                        {
                            enemies[i].unknown48=0;
                            enemies[i].unknown52=0;
                        }
                        enemies[i].unknown44=0;

                        if(enemies[i].unknown52==-1)
                        {
                            drawFieldRotaGraph(enemies[i].x,enemies[i].y,1.0,0.0,bossGraphs[kind][1],TRUE,FALSE);
                            enemies[i].unknown48++;
                            if(enemies[i].unknown48==10)
                            {
                                enemies[i].unknown52=0;
                                enemies[i].unknown48=0;
                            }
                        }
                        else
                        {
                            drawFieldRotaGraph(enemies[i].x,enemies[i].y,1.0,0.0,bossGraphs[kind][enemies[i].unknown52],TRUE,FALSE);
                            enemies[i].unknown48++;
                            if(enemies[i].unknown48==10)
                            {
                                enemies[i].unknown52++;
                                if(enemies[i].unknown52==4) enemies[i].unknown52=0;
                                else if(enemies[i].unknown52==3)
                                {
                                    if(nextSequenceValue(5)!=0) enemies[i].unknown52=-1;
                                }
                                enemies[i].unknown48=0;
                            }
                        }
                    }
                    break;
                }
                enemies[i].unknown112=enemies[i].x;
                SetDrawBlendMode(DX_BLENDMODE_NOBLEND,255);
            }
            else
            {
                drawFieldRotaGraph(enemies[i].x,enemies[i].y,1.0,0.0,fairyGraphs[enemies[i].kind][enemies[i].unknown32],TRUE,enemies[i].unknown16==1);
                unsigned int color;
                switch(enemies[i].kind)
                {
                case 0: color=GetColor(255,64,64);break;
                case 1: color=GetColor(64,64,255);break;
                case 2: color=GetColor(64,255,64);break;
                case 3: color=GetColor(64,255,255);break;
                case 4: color=GetColor(255,255,64);break;
                case 5: color=GetColor(255,64,255);break;
                }
                int width=(int)((double)enemies[i].health/enemies[i].maxHealth*24.0);
                DrawLine((int)enemies[i].x+20,(int)enemies[i].y-9,(int)enemies[i].x+width+20,(int)enemies[i].y-9,GetColor(32,32,32),1);
                DrawLine((int)enemies[i].x+20,(int)enemies[i].y-10,(int)enemies[i].x+width+20,(int)enemies[i].y-10,color,1);
            }
        }
    }
}

void drawPlayerSprite()
{
    if(player.invulnerabilityTimer!=0)
    {
        SetDrawBlendMode(DX_BLENDMODE_ALPHA,128);
        if(player.bombTimer!=0)
        {
            if(player.bombTimer%6<=1) SetDrawBright(255,96,96);
            else if(player.bombTimer%6<=3) SetDrawBright(96,255,96);
            else SetDrawBright(96,96,255);
        }
    }
    drawFieldRotaGraph(player.x,player.y,1.0,0.0,playerGraphs[playerCharacter][player.animationIndex],TRUE,FALSE);
    SetDrawBright(254,254,254);
    SetDrawBlendMode(DX_BLENDMODE_NOBLEND,255);
}

void drawPlayerAttacks()
{
    int i,light;
    int optionCount=(int)floor(player.power*0.01);
    for(i=0;i<20;i++)
        if(small[i].active>=1)
            drawFieldRotaGraph(small[i].x,small[i].y,1.0,0.0,smallAttackGraphs[playerCharacter],TRUE,FALSE);
    switch(playerCharacter*10+playerShot)
    {
    case 0:
        for(i=0;i<40;i++)
            if(moving[i].active>=1)
                drawFieldRotaGraph(moving[i].x,moving[i].y,1.0,0.0,attackGraphs[0][0],TRUE,FALSE);
        for(i=0;i<optionCount;i++)
            drawFieldRotaGraph(options[i].x,options[i].y,1.0,player.animationFrame*0.1,optionGraphs[0][0],TRUE,FALSE);
        break;
    case 1:
        SetDrawBlendMode(DX_BLENDMODE_ADD,255);
        for(i=0;i<80;i++)
            if(moving[i].active>=1)
                drawFieldRotaGraph(moving[i].x,moving[i].y,0.8,moving[i].angle,attackGraphs[0][1],TRUE,FALSE);
        SetDrawBlendMode(DX_BLENDMODE_NOBLEND,255);
        for(i=0;i<optionCount;i++)
            drawFieldRotaGraph(options[i].x,options[i].y,1.0,player.animationFrame*0.1,optionGraphs[0][1],TRUE,FALSE);
        break;
    case 2:
        for(i=0;i<40;i++)
            if(moving[i].active>=1)
                drawFieldRotaGraph(moving[i].x,moving[i].y,1.0,moving[i].angle,attackGraphs[0][2],TRUE,FALSE);
        for(i=0;i<optionCount;i++)
            drawFieldRotaGraph(options[i].x,options[i].y,1.0,player.animationFrame*0.1,optionGraphs[0][2],TRUE,FALSE);
        break;
    case 10:
        for(i=0;i<40;i++)
            if(moving[i].active>=1)
                drawFieldRotaGraph(moving[i].x,moving[i].y,1.0,0.0,attackGraphs[1][0],TRUE,FALSE);
        for(i=0;i<optionCount;i++)
            drawFieldRotaGraph(options[i].x,options[i].y,fabs(sin(player.animationFrame*0.05))*0.4+0.8,0.0,optionGraphs[1][0],TRUE,FALSE);
        break;
    case 11:
        if(CheckStatePadOrKey(configpad.shot)!=0 && dialogue.lineStep==0)
        {
            SetDrawBlendMode(DX_BLENDMODE_ADD,255);
            int secondCount=(int)floor(player.power*0.01);
            for(i=0;i<secondCount;i++)
            {
                int j=0;
                double y=options[i].y-8.0-j*16;
                while(y>=-8.0)
                {
                    light=(player.animationFrame-j)%32*8;
                    SetDrawBright(light,light,light);
                    drawFieldRotaGraph(options[i].x,y,1.0,0.0,attackGraphs[1][1],TRUE,FALSE);
                    j++;
                    y=options[i].y-8.0-j*16;
                }
            }
            SetDrawBright(254,254,254);
            SetDrawBlendMode(DX_BLENDMODE_NOBLEND,255);
        }
        for(i=0;i<optionCount;i++)
            drawFieldRotaGraph(options[i].x,options[i].y,fabs(sin(player.animationFrame*0.05))*0.4+0.8,0.0,optionGraphs[1][1],TRUE,FALSE);
        break;
    case 12:
        for(i=0;i<40;i++)
            if(moving[i].active>=1)
                drawFieldRotaGraph(moving[i].x,moving[i].y,1.0,moving[i].angle,attackGraphs[1][2],TRUE,FALSE);
        for(i=0;i<optionCount;i++)
            drawFieldRotaGraph(options[i].x,options[i].y,fabs(sin(player.animationFrame*0.05))*0.4+0.8,0.0,optionGraphs[1][2],TRUE,FALSE);
        break;
    case 20:
        SetDrawBlendMode(DX_BLENDMODE_ADD,255);
        if(CheckStatePadOrKey(configpad.shot)!=0 && CheckStatePadOrKey(configpad.slow)==0 && player.power>=100 && dialogue.lineStep==0)
        {
            DrawCircle((int)options[0].x,(int)options[0].y,64,GetColor(128,16,16),TRUE);
            DrawCircle((int)options[1].x,(int)options[1].y,64,GetColor(16,128,16),TRUE);
            DrawCircle((int)options[2].x,(int)options[2].y,64,GetColor(16,16,128),TRUE);
        }
        else
        {
            DrawCircle((int)options[0].x,(int)options[0].y,64,GetColor(128,16,16),FALSE);
            DrawCircle((int)options[1].x,(int)options[1].y,64,GetColor(16,128,16),FALSE);
            DrawCircle((int)options[2].x,(int)options[2].y,64,GetColor(16,16,128),FALSE);
        }
        SetDrawBlendMode(DX_BLENDMODE_NOBLEND,255);
        for(i=0;i<80;i++)
            if(moving[i].active>=1)
            {
                switch(moving[i].count)
                {
                case 0: SetDrawBright(255,0,0); break;
                case 1: SetDrawBright(0,223,0); break;
                case 2: SetDrawBright(32,32,255); break;
                }
                drawFieldRotaGraph(moving[i].x,moving[i].y,1.0,-1.5707963267949,bulletGraphs[16][0],TRUE,FALSE);
                SetDrawBright(254,254,254);
                drawFieldRotaGraph(moving[i].x,moving[i].y,1.0,-1.5707963267949,bulletGraphs[16][1],TRUE,FALSE);
            }
        SetDrawBright(254,254,254);
        break;
    case 21:
        SetDrawBlendMode(DX_BLENDMODE_ADD,255);
        if(CheckStatePadOrKey(configpad.shot)!=0 && dialogue.lineStep==0)
        {
            for(i=0;i<optionCount;i++)
                for(int j=0;j<=15;j++)
                    DrawCircle((int)player.x+32,(int)player.y+16,(int)(options[i].currentOffsetY-7.5)+j,GetColor(96,96,96),FALSE);
        }
        else
        {
            for(i=0;i<optionCount;i++)
                DrawCircle((int)player.x+32,(int)player.y+16,(int)options[i].currentOffsetY,GetColor(96,96,96),FALSE);
        }
        SetDrawBlendMode(DX_BLENDMODE_NOBLEND,255);
        break;
    case 22:
        for(i=0;i<16;i++)
            if(moving[i].active>=1)
            {
                SetDrawBlendMode(DX_BLENDMODE_ALPHA,255);
                drawFieldRotaGraph(moving[i].x,moving[i].y,moving[i].scale,player.animationFrame*0.1,attackGraphs[2][1],TRUE,FALSE);
            }
        for(i=0;i<16;i++)
            if(moving[i].active>=1)
            {
                SetDrawBlendMode(DX_BLENDMODE_ADD,255);
                drawFieldRotaGraph(moving[i].x,moving[i].y,moving[i].scale,player.animationFrame*0.1,attackGraphs[2][2],TRUE,FALSE);
            }
        SetDrawBlendMode(DX_BLENDMODE_NOBLEND,255);
        for(i=0;i<optionCount;i++)
            drawFieldRotaGraph(options[i].x,options[i].y,fabs(sin(player.animationFrame*0.05))*0.4+0.8,0.0,optionGraphs[2][2],TRUE,FALSE);
        break;
    }
}

void drawLiveBullet(int i)
{
    double angle;
    switch(bullets[i].kind)
    {
        double x, y, radius;
    case 1:
        SetDrawBright(0,0,0);
        drawFieldRotaGraph(bullets[i].x,bullets[i].y,1.0,bullets[i].angle,bulletGraphs[1][0],TRUE,FALSE);
        SetDrawBright(bullets[i].red,bullets[i].green,bullets[i].blue);
        drawFieldRotaGraph(bullets[i].x,bullets[i].y,1.0,bullets[i].angle,bulletGraphs[1][1],TRUE,FALSE);
        SetDrawBright(254,254,254);
        drawFieldRotaGraph(bullets[i].x,bullets[i].y,1.0,bullets[i].angle,bulletGraphs[1][2],TRUE,FALSE);
        break;
    case 2:
        SetDrawBright(bullets[i].red,bullets[i].green,bullets[i].blue);
        drawFieldRotaGraph(bullets[i].x,bullets[i].y,1.0,bullets[i].angle,bulletGraphs[2][0],TRUE,FALSE);
        SetDrawBright(254,254,254);
        drawFieldRotaGraph(bullets[i].x,bullets[i].y,1.0,bullets[i].angle,bulletGraphs[2][1],TRUE,FALSE);
        break;
    case 5:
        SetDrawBright(bullets[i].red,bullets[i].green,bullets[i].blue);
        drawFieldRotaGraph(bullets[i].x,bullets[i].y,1.0,bullets[i].angle,bulletGraphs[5][0],TRUE,FALSE);
        SetDrawBright(254,254,254);
        break;
    case 14:
        SetDrawBright(bullets[i].red,bullets[i].green,bullets[i].blue);
        drawFieldRotaGraph(bullets[i].x,bullets[i].y,1.0,bullets[i].angle,bulletGraphs[10][0],TRUE,FALSE);
        SetDrawBright(254,254,254);
        break;
    case 15:
        SetDrawBright(bullets[i].red,bullets[i].green,bullets[i].blue);
        drawFieldRotaGraph(bullets[i].x,bullets[i].y,1.0,bullets[i].angle,bulletGraphs[11][0],TRUE,FALSE);
        SetDrawBright(254,254,254);
        break;
    case 17:
        SetDrawBright(bullets[i].red,bullets[i].green,bullets[i].blue);
        drawFieldRotaGraph(bullets[i].x,bullets[i].y,bullets[i].unknown112,bullets[i].angle,bulletGraphs[17][0],TRUE,FALSE);
        SetDrawBright(254,254,254);
        drawFieldRotaGraph(bullets[i].x,bullets[i].y,bullets[i].unknown112,bullets[i].angle,bulletGraphs[17][1],TRUE,FALSE);
        break;
    case 18:
        SetDrawBright(bullets[i].red,bullets[i].green,bullets[i].blue);
        drawFieldRotaGraph(bullets[i].x,bullets[i].y,1.5,bullets[i].angle,bulletGraphs[1][0],TRUE,FALSE);
        drawFieldRotaGraph(bullets[i].x,bullets[i].y,1.5,bullets[i].angle,bulletGraphs[2][0],TRUE,FALSE);
        drawFieldRotaGraph(bullets[i].x,bullets[i].y,1.5,bullets[i].angle,bulletGraphs[2][1],TRUE,FALSE);
        SetDrawBright(254,254,254);
        break;
    case 19:
        SetDrawBright(bullets[i].red,bullets[i].green,bullets[i].blue);
        drawFieldRotaGraph(bullets[i].x,bullets[i].y,4.3,0.0,bulletGraphs[1][0],TRUE,FALSE);
        drawFieldRotaGraph(bullets[i].x,bullets[i].y,4.0,0.0,bulletGraphs[2][0],TRUE,FALSE);
        drawFieldRotaGraph(bullets[i].x,bullets[i].y,4.0,0.0,bulletGraphs[2][1],TRUE,FALSE);
        SetDrawBright(254,254,254);
        break;
    case 20:
        SetDrawBright(254,254,254);
        drawFieldRotaGraph(bullets[i].x,bullets[i].y,1.0,0.0,bulletGraphs[0][0],TRUE,FALSE);
        SetDrawBright(bullets[i].red,bullets[i].green,bullets[i].blue);
        drawFieldRotaGraph(bullets[i].x,bullets[i].y,0.8,0.0,bulletGraphs[0][1],TRUE,FALSE);
        SetDrawBright(254,254,254);
        break;
    case 21:
        if(bullets[i].unknown60==0)
        {
            SetDrawBright(254,254,254);
            drawFieldRotaGraph(bullets[i].x,bullets[i].y,1.0,0.0,bulletGraphs[0][1],TRUE,FALSE);
        }
        SetDrawBright(bullets[i].red,bullets[i].green,bullets[i].blue);
        drawFieldRotaGraph(bullets[i].x,bullets[i].y,0.25,0.0,bulletGraphs[2][1],TRUE,FALSE);
        SetDrawBright(254,254,254);
        break;
    case 22:
        if(sceneMode==3 && subMode==3 && sceneProgress==6)
            drawFieldRotaGraph(bullets[i].x,bullets[i].y,1.0*scratchValues[0],0.0,bossGraphs[8][bullets[i].counter[0]*4+bullets[i].counter[9]],TRUE,FALSE);
        else
            drawFieldRotaGraph(bullets[i].x,bullets[i].y,1.0,0.0,bossGraphs[8][bullets[i].counter[0]*4+bullets[i].counter[9]],TRUE,FALSE);
        bullets[i].counter[8]++;
        if(bullets[i].counter[8]==10)
        {
            bullets[i].counter[9]++;
            if(bullets[i].counter[9]==4) bullets[i].counter[9]=0;
            bullets[i].counter[8]=nextSequenceValue(5);
        }
        break;
    case 23:
        if(bullets[i].unknown60==0)
        {
            SetDrawBright(254,254,254);
            drawFieldRotaGraph(bullets[i].x,bullets[i].y,1.0,0.0,bulletGraphs[0][1],TRUE,FALSE);
            SetDrawBright(bullets[i].red,bullets[i].green,bullets[i].blue);
            drawFieldRotaGraph(bullets[i].x,bullets[i].y,0.25,0.0,bulletGraphs[2][1],TRUE,FALSE);
            SetDrawBright(254,254,254);
        }
        else
        {
            SetDrawBright(254,254,254);
            drawFieldRotaGraph(bullets[i].x,bullets[i].y,0.5,0.0,bulletGraphs[0][1],TRUE,FALSE);
            SetDrawBright(bullets[i].red,bullets[i].green,bullets[i].blue);
            drawFieldRotaGraph(bullets[i].x,bullets[i].y,0.125,0.0,bulletGraphs[2][1],TRUE,FALSE);
            SetDrawBright(254,254,254);
        }
        break;
    case 24:
        if(bullets[i].unknown60==0)
        {
            SetDrawBright(254,254,254);
            drawFieldRotaGraph(bullets[i].x,bullets[i].y,1.0,0.0,bulletGraphs[0][1],TRUE,FALSE);
            SetDrawBright(bullets[i].red,bullets[i].green,bullets[i].blue);
            drawFieldRotaGraph(bullets[i].x,bullets[i].y,0.25,0.0,bulletGraphs[2][1],TRUE,FALSE);
            SetDrawBright(254,254,254);
        }
        else
        {
            SetDrawBright(254,254,254);
            drawFieldRotaGraph(bullets[i].x,bullets[i].y,4.0,0.0,bulletGraphs[0][1],TRUE,FALSE);
            SetDrawBright(bullets[i].red,bullets[i].green,bullets[i].blue);
            drawFieldRotaGraph(bullets[i].x,bullets[i].y,1.0,0.0,bulletGraphs[2][1],TRUE,FALSE);
            SetDrawBright(254,254,254);
        }
        break;
    case 25:
    {
        x=bullets[i].x+32.0; y=bullets[i].y+16.0;
        angle=bullets[i].value[0];
        radius=16.0;
        DrawTriangle((int)(cos(angle)*radius+x),(int)(sin(angle)*radius+y),(int)(cos(angle+2.0943951023932)*radius+x),(int)(sin(angle+2.0943951023932)*radius+y),(int)(cos(angle+4.1887902047864)*radius+x),(int)(sin(angle+4.1887902047864)*radius+y),GetColor(bullets[i].red,bullets[i].green,bullets[i].blue),TRUE);
        angle+=3.1415926535898;
        DrawTriangle((int)(cos(angle)*radius+x),(int)(sin(angle)*radius+y),(int)(cos(angle+2.0943951023932)*radius+x),(int)(sin(angle+2.0943951023932)*radius+y),(int)(cos(angle+4.1887902047864)*radius+x),(int)(sin(angle+4.1887902047864)*radius+y),GetColor(bullets[i].red,bullets[i].green,bullets[i].blue),TRUE);
        radius=13.0;
        DrawTriangle((int)(cos(angle)*radius+x),(int)(sin(angle)*radius+y),(int)(cos(angle+2.0943951023932)*radius+x),(int)(sin(angle+2.0943951023932)*radius+y),(int)(cos(angle+4.1887902047864)*radius+x),(int)(sin(angle+4.1887902047864)*radius+y),GetColor(255,255,255),TRUE);
        angle+=3.1415926535898;
        DrawTriangle((int)(cos(angle)*radius+x),(int)(sin(angle)*radius+y),(int)(cos(angle+2.0943951023932)*radius+x),(int)(sin(angle+2.0943951023932)*radius+y),(int)(cos(angle+4.1887902047864)*radius+x),(int)(sin(angle+4.1887902047864)*radius+y),GetColor(255,255,255),TRUE);
        break;
    }
    case 26:
        SetDrawBright(bullets[i].red,bullets[i].green,bullets[i].blue);
        drawFieldRotaGraph(bullets[i].x,bullets[i].y,3.0,bullets[i].angle,bulletGraphs[1][0],TRUE,FALSE);
        drawFieldRotaGraph(bullets[i].x,bullets[i].y,3.0,bullets[i].angle,bulletGraphs[2][0],TRUE,FALSE);
        drawFieldRotaGraph(bullets[i].x,bullets[i].y,3.0,bullets[i].angle,bulletGraphs[2][1],TRUE,FALSE);
        SetDrawBright(254,254,254);
        break;
    case 27:
        SetDrawBright(96,96,96);
        drawFieldRotaGraph(bullets[i].x,bullets[i].y,0.9,bullets[i].angle,bulletGraphs[2][1],TRUE,FALSE);
        SetDrawBright(bullets[i].red,bullets[i].green,bullets[i].blue);
        drawFieldRotaGraph(bullets[i].x,bullets[i].y,1.0,bullets[i].angle,bulletGraphs[1][0],TRUE,FALSE);
        drawFieldRotaGraph(bullets[i].x,bullets[i].y,1.0,bullets[i].angle,bulletGraphs[2][0],TRUE,FALSE);
        SetDrawBright(254,254,254);
        break;
    case 28:
        SetDrawBright(254,254,254);
        drawFieldRotaGraph(bullets[i].x,bullets[i].y,0.9,bullets[i].angle,bulletGraphs[2][1],TRUE,FALSE);
        break;
    case 29:
    {
        if(bullets[i].counter[0]==0)
        {
            if(bullets[i].count<=29) radius=bullets[i].value[0]*bullets[i].count/30.0;
            else radius=bullets[i].value[0]*(60-bullets[i].count)/30.0;
            for(int j=-7;j<=7;j++)
                DrawCircle((int)bullets[i].x+32,(int)bullets[i].y+16,(int)(j+radius),65535,FALSE);
        }
        else if(bullets[i].counter[0]==2)
        {
            if(bullets[i].count<=29) radius=bullets[i].value[0]*bullets[i].count/30.0;
            else radius=bullets[i].value[0]*(60-bullets[i].count)/30.0;
            for(int j=-7;j<=7;j++)
                DrawCircle((int)bullets[i].x+32,(int)bullets[i].y+16,(int)(j+radius),16711935,FALSE);
        }
        break;
    }
    case 30:
        SetDrawBright(bullets[i].red,bullets[i].green,bullets[i].blue);
        drawFieldRotaGraph(bullets[i].x,bullets[i].y,2.0,bullets[i].angle,bulletGraphs[1][0],TRUE,FALSE);
        drawFieldRotaGraph(bullets[i].x,bullets[i].y,2.0,bullets[i].angle,bulletGraphs[2][0],TRUE,FALSE);
        drawFieldRotaGraph(bullets[i].x,bullets[i].y,2.0,bullets[i].angle,bulletGraphs[2][1],TRUE,FALSE);
        SetDrawBright(254,254,254);
        break;
    case 31:
        SetDrawBright(bullets[i].red,bullets[i].green,bullets[i].blue);
        drawFieldRotaGraph(bullets[i].x,bullets[i].y,1.0,bullets[i].angle,bulletGraphs[18][0],TRUE,FALSE);
        break;
    case 32:
        drawFieldRotaGraph(bullets[i].x,bullets[i].y,1.0,0.0,playerGraphs[bullets[i].counter[0]][0],TRUE,FALSE);
        break;
    case 33:
        SetDrawBright(254,254,254);
        drawFieldRotaGraph(bullets[i].x,bullets[i].y,1.0,bullets[i].angle,bulletGraphs[1][0],TRUE,FALSE);
        SetDrawBright(bullets[i].red,bullets[i].green,bullets[i].blue);
        drawFieldRotaGraph(bullets[i].x,bullets[i].y,1.0,bullets[i].angle,bulletGraphs[1][1],TRUE,FALSE);
        SetDrawBright(0,0,0);
        drawFieldRotaGraph(bullets[i].x,bullets[i].y,1.0,bullets[i].angle,bulletGraphs[1][2],TRUE,FALSE);
        break;
    case 34:
        if(bullets[i].counter[9]==0)
        {
            SetDrawBright(64,64,64);
            drawFieldRotaGraph(bullets[i].x,bullets[i].y,1.0,bullets[i].angle,bulletGraphs[0][0],TRUE,FALSE);
            SetDrawBright(0,0,0);
            drawFieldRotaGraph(bullets[i].x,bullets[i].y,1.1,bullets[i].angle,bulletGraphs[0][1],TRUE,FALSE);
        }
        else
        {
            SetDrawBright(254,254,254);
            drawFieldRotaGraph(bullets[i].x,bullets[i].y,1.0,0.0,itemGraphs[6],TRUE,FALSE);
        }
        break;
    case 35:
        SetDrawBright(bullets[i].red,bullets[i].green,bullets[i].blue);
        drawFieldRotaGraph(bullets[i].x,bullets[i].y,1.0,bullets[i].angle,bulletGraphs[0][0],TRUE,FALSE);
        SetDrawBright(0,0,0);
        drawFieldRotaGraph(bullets[i].x,bullets[i].y,1.1,bullets[i].angle,bulletGraphs[0][1],TRUE,FALSE);
        break;
    case 36:
        SetDrawBright(bullets[i].red,bullets[i].green,bullets[i].blue);
        drawFieldRotaGraph(bullets[i].x,bullets[i].y,1.0,bullets[i].angle,bulletGraphs[4][0],TRUE,FALSE);
        SetDrawBright(0,0,0);
        drawFieldRotaGraph(bullets[i].x,bullets[i].y,1.0,bullets[i].angle,bulletGraphs[4][1],TRUE,FALSE);
        break;
    case 37:
        SetDrawBright(0,0,0);
        drawFieldRotaGraph(bullets[i].x,bullets[i].y,1.0,bullets[i].angle,bulletGraphs[18][0],TRUE,FALSE);
        bullets[i].blendParam=255;
        break;
    default:
        SetDrawBright(bullets[i].red,bullets[i].green,bullets[i].blue);
        drawFieldRotaGraph(bullets[i].x,bullets[i].y,1.0,bullets[i].angle,bulletGraphs[bullets[i].kind][0],TRUE,FALSE);
        SetDrawBright(254,254,254);
        drawFieldRotaGraph(bullets[i].x,bullets[i].y,1.0,bullets[i].angle,bulletGraphs[bullets[i].kind][1],TRUE,FALSE);
        break;
    }
}

void drawAppearingBullet(int i)
{
    double scale=3.0-bullets[i].lifecycleCount*0.2;
    SetDrawBlendMode(bullets[i].blendMode,(int)(bullets[i].blendParam*(bullets[i].lifecycleCount/10.0)));
    switch(bullets[i].kind)
    {
    case 0: goto drawFirstGraphPair;
    case 3: goto drawFirstGraphPair;
    case 10: goto drawFirstGraphPair;
    case 12: goto drawFirstGraphPair;
    case 16: goto drawFirstGraphPair;
    case 21: goto drawFirstGraphPair;
    case 23: goto drawFirstGraphPair;
    case 24:
    drawFirstGraphPair:
        SetDrawBright(bullets[i].red,bullets[i].green,bullets[i].blue);
        drawFieldRotaGraph(bullets[i].x,bullets[i].y,scale,bullets[i].angle,bulletGraphs[0][0],TRUE,FALSE);
        SetDrawBright(254,254,254);
        drawFieldRotaGraph(bullets[i].x,bullets[i].y,scale,bullets[i].angle,bulletGraphs[0][1],TRUE,FALSE);
        break;
    case 1: goto drawSecondGraphPair;
    case 11: goto drawSecondGraphPair;
    case 25:
    drawSecondGraphPair:
        SetDrawBright(bullets[i].red,bullets[i].green,bullets[i].blue);
        drawFieldRotaGraph(bullets[i].x,bullets[i].y,scale,bullets[i].angle,bulletGraphs[1][1],TRUE,FALSE);
        SetDrawBright(254,254,254);
        drawFieldRotaGraph(bullets[i].x,bullets[i].y,scale,bullets[i].angle,bulletGraphs[1][2],TRUE,FALSE);
        break;
    case 2:
        SetDrawBright(bullets[i].red,bullets[i].green,bullets[i].blue);
        drawFieldRotaGraph(bullets[i].x,bullets[i].y,scale,bullets[i].angle,bulletGraphs[2][0],TRUE,FALSE);
        SetDrawBright(254,254,254);
        drawFieldRotaGraph(bullets[i].x,bullets[i].y,scale,bullets[i].angle,bulletGraphs[2][1],TRUE,FALSE);
        break;
    case 5:
        SetDrawBright(bullets[i].red,bullets[i].green,bullets[i].blue);
        drawFieldRotaGraph(bullets[i].x,bullets[i].y,scale,bullets[i].angle,bulletGraphs[5][0],TRUE,FALSE);
        SetDrawBright(254,254,254);
        break;
    case 14:
        SetDrawBright(bullets[i].red,bullets[i].green,bullets[i].blue);
        drawFieldRotaGraph(bullets[i].x,bullets[i].y,scale,bullets[i].angle,bulletGraphs[0][0],TRUE,FALSE);
        SetDrawBright(254,254,254);
        break;
    case 15:
        SetDrawBright(bullets[i].red,bullets[i].green,bullets[i].blue);
        drawFieldRotaGraph(bullets[i].x,bullets[i].y,scale,bullets[i].angle,bulletGraphs[1][0],TRUE,FALSE);
        SetDrawBright(254,254,254);
        break;
    case 17:
        SetDrawBright(bullets[i].red,bullets[i].green,bullets[i].blue);
        drawFieldRotaGraph(bullets[i].x,bullets[i].y,bullets[i].unknown112,bullets[i].angle,bulletGraphs[17][0],TRUE,FALSE);
        SetDrawBright(254,254,254);
        drawFieldRotaGraph(bullets[i].x,bullets[i].y,bullets[i].unknown112,bullets[i].angle,bulletGraphs[17][1],TRUE,FALSE);
        break;
    case 18:
        scale=bullets[i].lifecycleCount*0.05;
        SetDrawBright(bullets[i].red,bullets[i].green,bullets[i].blue);
        drawFieldRotaGraph(bullets[i].x,bullets[i].y,scale,bullets[i].angle,bulletGraphs[1][0],TRUE,FALSE);
        drawFieldRotaGraph(bullets[i].x,bullets[i].y,scale,bullets[i].angle,bulletGraphs[2][0],TRUE,FALSE);
        drawFieldRotaGraph(bullets[i].x,bullets[i].y,scale,bullets[i].angle,bulletGraphs[2][1],TRUE,FALSE);
        SetDrawBright(254,254,254);
        break;
    case 22:
        SetDrawBlendMode(DX_BLENDMODE_ALPHA,(int)(bullets[i].lifecycleCount/90.0*255.0));
        drawFieldRotaGraph(bullets[i].x,bullets[i].y,1.0,0.0,bossGraphs[8][bullets[i].counter[0]*4+bullets[i].counter[9]],TRUE,FALSE);
        bullets[i].counter[8]++;
        if(bullets[i].counter[8]==10)
        {
            bullets[i].counter[9]++;
            if(bullets[i].counter[9]==4) bullets[i].counter[9]=0;
            bullets[i].counter[8]=nextSequenceValue(5);
        }
        break;
    case 26:
        scale=bullets[i].lifecycleCount*0.1;
        SetDrawBright(bullets[i].red,bullets[i].green,bullets[i].blue);
        drawFieldRotaGraph(bullets[i].x,bullets[i].y,scale,bullets[i].angle,bulletGraphs[1][0],TRUE,FALSE);
        drawFieldRotaGraph(bullets[i].x,bullets[i].y,scale,bullets[i].angle,bulletGraphs[2][0],TRUE,FALSE);
        drawFieldRotaGraph(bullets[i].x,bullets[i].y,scale,bullets[i].angle,bulletGraphs[2][1],TRUE,FALSE);
        SetDrawBright(254,254,254);
        break;
    case 27:
        scale=bullets[i].lifecycleCount*0.05;
        SetDrawBright(96,96,96);
        drawFieldRotaGraph(bullets[i].x,bullets[i].y,scale*0.9,bullets[i].angle,bulletGraphs[2][1],TRUE,FALSE);
        SetDrawBright(bullets[i].red,bullets[i].green,bullets[i].blue);
        drawFieldRotaGraph(bullets[i].x,bullets[i].y,scale,bullets[i].angle,bulletGraphs[1][0],TRUE,FALSE);
        drawFieldRotaGraph(bullets[i].x,bullets[i].y,scale,bullets[i].angle,bulletGraphs[2][0],TRUE,FALSE);
        SetDrawBright(254,254,254);
        break;
    case 28:
        scale=bullets[i].lifecycleCount*0.05;
        SetDrawBright(254,254,254);
        drawFieldRotaGraph(bullets[i].x,bullets[i].y,scale*0.9,bullets[i].angle,bulletGraphs[2][1],TRUE,FALSE);
        break;
    case 29:
        break;
    case 30:
        scale=bullets[i].lifecycleCount*0.06667;
        SetDrawBright(bullets[i].red,bullets[i].green,bullets[i].blue);
        drawFieldRotaGraph(bullets[i].x,bullets[i].y,scale,bullets[i].angle,bulletGraphs[1][0],TRUE,FALSE);
        drawFieldRotaGraph(bullets[i].x,bullets[i].y,scale,bullets[i].angle,bulletGraphs[2][0],TRUE,FALSE);
        drawFieldRotaGraph(bullets[i].x,bullets[i].y,scale,bullets[i].angle,bulletGraphs[2][1],TRUE,FALSE);
        SetDrawBright(254,254,254);
        break;
    case 31:
        SetDrawBright(bullets[i].red,bullets[i].green,bullets[i].blue);
        drawFieldRotaGraph(bullets[i].x,bullets[i].y,bullets[i].lifecycleCount*0.05,bullets[i].angle,bulletGraphs[18][0],TRUE,FALSE);
        break;
    default:
        SetDrawBright(bullets[i].red,bullets[i].green,bullets[i].blue);
        drawFieldRotaGraph(bullets[i].x,bullets[i].y,scale,bullets[i].angle,bulletGraphs[bullets[i].kind][0],TRUE,FALSE);
        SetDrawBright(254,254,254);
        drawFieldRotaGraph(bullets[i].x,bullets[i].y,scale,bullets[i].angle,bulletGraphs[bullets[i].kind][1],TRUE,FALSE);
        break;
    }
}

void drawDisappearingBullet(int i)
{
    double scale, angle;
    switch(bullets[i].kind)
    {
        double x, y, radius;
    case 1:
        SetDrawBlendMode(bullets[i].blendMode,(int)(bullets[i].blendParam*(1.0-bullets[i].lifecycleCount/10.0)));
        SetDrawBright(0,0,0);
        drawFieldRotaGraph(bullets[i].x,bullets[i].y,1.0,bullets[i].angle,bulletGraphs[1][0],TRUE,FALSE);
        SetDrawBright(bullets[i].red,bullets[i].green,bullets[i].blue);
        drawFieldRotaGraph(bullets[i].x,bullets[i].y,1.0,bullets[i].angle,bulletGraphs[1][1],TRUE,FALSE);
        SetDrawBright(254,254,254);
        drawFieldRotaGraph(bullets[i].x,bullets[i].y,1.0,bullets[i].angle,bulletGraphs[1][2],TRUE,FALSE);
        break;
    case 2:
        scale=1.0-bullets[i].lifecycleCount*0.1;
        SetDrawBlendMode(bullets[i].blendMode,bullets[i].blendParam);
        SetDrawBright(bullets[i].red,bullets[i].green,bullets[i].blue);
        drawFieldRotaGraph(bullets[i].x,bullets[i].y,scale,bullets[i].angle,bulletGraphs[2][0],TRUE,FALSE);
        SetDrawBright(254,254,254);
        drawFieldRotaGraph(bullets[i].x,bullets[i].y,scale,bullets[i].angle,bulletGraphs[2][1],TRUE,FALSE);
        break;
    case 14:
        scale=1.0-bullets[i].lifecycleCount*0.1;
        SetDrawBright(bullets[i].red,bullets[i].green,bullets[i].blue);
        drawFieldRotaGraph(bullets[i].x,bullets[i].y,scale,bullets[i].angle,bulletGraphs[10][0],TRUE,FALSE);
        SetDrawBright(254,254,254);
        break;
    case 18:
        scale=1.0-bullets[i].lifecycleCount*0.1;
        SetDrawBright(bullets[i].red,bullets[i].green,bullets[i].blue);
        drawFieldRotaGraph(bullets[i].x,bullets[i].y,1.5*scale,0.0,bulletGraphs[1][0],TRUE,FALSE);
        drawFieldRotaGraph(bullets[i].x,bullets[i].y,1.5*scale,0.0,bulletGraphs[2][0],TRUE,FALSE);
        drawFieldRotaGraph(bullets[i].x,bullets[i].y,1.5*scale,0.0,bulletGraphs[2][1],TRUE,FALSE);
        SetDrawBright(254,254,254);
        break;
    case 19:
        scale=1.0-bullets[i].lifecycleCount*0.1;
        SetDrawBright(bullets[i].red,bullets[i].green,bullets[i].blue);
        drawFieldRotaGraph(bullets[i].x,bullets[i].y,4.3*scale,0.0,bulletGraphs[1][0],TRUE,FALSE);
        drawFieldRotaGraph(bullets[i].x,bullets[i].y,4.0*scale,0.0,bulletGraphs[2][0],TRUE,FALSE);
        drawFieldRotaGraph(bullets[i].x,bullets[i].y,4.0*scale,0.0,bulletGraphs[2][1],TRUE,FALSE);
        SetDrawBright(254,254,254);
        break;
    case 20:
        scale=1.0-bullets[i].lifecycleCount*0.1;
        SetDrawBright(254,254,254);
        drawFieldRotaGraph(bullets[i].x,bullets[i].y,scale,0.0,bulletGraphs[0][0],TRUE,FALSE);
        SetDrawBright(bullets[i].red,bullets[i].green,bullets[i].blue);
        drawFieldRotaGraph(bullets[i].x,bullets[i].y,0.8*scale,0.0,bulletGraphs[0][1],TRUE,FALSE);
        SetDrawBright(254,254,254);
        break;
    case 21:
    case 24:
        SetDrawBlendMode(bullets[i].blendMode,(int)(bullets[i].blendParam*(1.0-bullets[i].lifecycleCount/10.0)));
        SetDrawBright(bullets[i].red,bullets[i].green,bullets[i].blue);
        drawFieldRotaGraph(bullets[i].x,bullets[i].y,0.25,0.0,bulletGraphs[2][1],TRUE,FALSE);
        SetDrawBright(254,254,254);
        break;
    case 22:
        SetDrawBlendMode(DX_BLENDMODE_ALPHA,(int)((1.0-bullets[i].lifecycleCount/90.0)*255.0));
        drawFieldRotaGraph(bullets[i].x,bullets[i].y,1.0,0.0,bossGraphs[8][bullets[i].counter[0]*4+bullets[i].counter[9]],TRUE,FALSE);
        bullets[i].counter[8]++;
        if(bullets[i].counter[8]==10)
        {
            bullets[i].counter[9]++;
            if(bullets[i].counter[9]==4) bullets[i].counter[9]=0;
            bullets[i].counter[8]=nextSequenceValue(5);
        }
        break;
    case 23:
        SetDrawBlendMode(bullets[i].blendMode,(int)(bullets[i].blendParam*(1.0-bullets[i].lifecycleCount/10.0)));
        SetDrawBright(bullets[i].red,bullets[i].green,bullets[i].blue);
        drawFieldRotaGraph(bullets[i].x,bullets[i].y,0.125,0.0,bulletGraphs[2][1],TRUE,FALSE);
        SetDrawBright(254,254,254);
        break;
    case 25:
    {
        SetDrawBlendMode(bullets[i].blendMode,(int)(bullets[i].blendParam*(1.0-bullets[i].lifecycleCount/10.0)));
        x=bullets[i].x+32.0; y=bullets[i].y+16.0;
        angle=bullets[i].value[0];
        radius=16.0;
        DrawTriangle((int)(cos(angle)*radius+x),(int)(sin(angle)*radius+y),(int)(cos(angle+2.0943951023932)*radius+x),(int)(sin(angle+2.0943951023932)*radius+y),(int)(cos(angle+4.1887902047864)*radius+x),(int)(sin(angle+4.1887902047864)*radius+y),GetColor(bullets[i].red,bullets[i].green,bullets[i].blue),TRUE);
        angle+=3.1415926535898;
        DrawTriangle((int)(cos(angle)*radius+x),(int)(sin(angle)*radius+y),(int)(cos(angle+2.0943951023932)*radius+x),(int)(sin(angle+2.0943951023932)*radius+y),(int)(cos(angle+4.1887902047864)*radius+x),(int)(sin(angle+4.1887902047864)*radius+y),GetColor(bullets[i].red,bullets[i].green,bullets[i].blue),TRUE);
        radius=13.0;
        DrawTriangle((int)(cos(angle)*radius+x),(int)(sin(angle)*radius+y),(int)(cos(angle+2.0943951023932)*radius+x),(int)(sin(angle+2.0943951023932)*radius+y),(int)(cos(angle+4.1887902047864)*radius+x),(int)(sin(angle+4.1887902047864)*radius+y),GetColor(255,255,255),TRUE);
        angle+=3.1415926535898;
        DrawTriangle((int)(cos(angle)*radius+x),(int)(sin(angle)*radius+y),(int)(cos(angle+2.0943951023932)*radius+x),(int)(sin(angle+2.0943951023932)*radius+y),(int)(cos(angle+4.1887902047864)*radius+x),(int)(sin(angle+4.1887902047864)*radius+y),GetColor(255,255,255),TRUE);
        break;
    }
    case 27:
        scale=1.0-bullets[i].lifecycleCount*0.1;
        SetDrawBright(96,96,96);
        drawFieldRotaGraph(bullets[i].x,bullets[i].y,0.9*scale,0.0,bulletGraphs[2][1],TRUE,FALSE);
        SetDrawBright(bullets[i].red,bullets[i].green,bullets[i].blue);
        drawFieldRotaGraph(bullets[i].x,bullets[i].y,1.0*scale,0.0,bulletGraphs[1][0],TRUE,FALSE);
        drawFieldRotaGraph(bullets[i].x,bullets[i].y,1.0*scale,0.0,bulletGraphs[2][0],TRUE,FALSE);
        SetDrawBright(254,254,254);
        break;
    case 28:
        scale=1.0-bullets[i].lifecycleCount*0.1;
        SetDrawBright(254,254,254);
        drawFieldRotaGraph(bullets[i].x,bullets[i].y,0.9*scale,0.0,bulletGraphs[2][1],TRUE,FALSE);
        break;
    case 29:
        break;
    case 33:
        SetDrawBlendMode(bullets[i].blendMode,(int)(bullets[i].blendParam*(1.0-bullets[i].lifecycleCount/10.0)));
        SetDrawBright(254,254,254);
        drawFieldRotaGraph(bullets[i].x,bullets[i].y,1.0,bullets[i].angle,bulletGraphs[1][0],TRUE,FALSE);
        SetDrawBright(bullets[i].red,bullets[i].green,bullets[i].blue);
        drawFieldRotaGraph(bullets[i].x,bullets[i].y,1.0,bullets[i].angle,bulletGraphs[1][1],TRUE,FALSE);
        SetDrawBright(0,0,0);
        drawFieldRotaGraph(bullets[i].x,bullets[i].y,1.0,bullets[i].angle,bulletGraphs[1][2],TRUE,FALSE);
        break;
    default:
        scale=1.0-bullets[i].lifecycleCount*0.1;
        SetDrawBright(bullets[i].red,bullets[i].green,bullets[i].blue);
        drawFieldRotaGraph(bullets[i].x,bullets[i].y,scale,bullets[i].angle,bulletGraphs[bullets[i].kind][0],TRUE,FALSE);
        SetDrawBright(254,254,254);
        drawFieldRotaGraph(bullets[i].x,bullets[i].y,scale,bullets[i].angle,bulletGraphs[bullets[i].kind][1],TRUE,FALSE);
        break;
    }
}

void drawBossHud()
{
    int attempts,captures;
    char hudText[12];
    if(musicBanner.frames!=0)
    {
        drawRightText(musicBanner.x+1.0,431.0,musicBanner.title,GetColor(0,0,0),bombNameFont);
        drawRightText(musicBanner.x,430.0,musicBanner.title,GetColor(240,240,240),bombNameFont);
    }
    if(bossState.phaseResultTimer!=0)
    {
        if(bossState.phaseResultTimer>=135)
        {
            SetDrawBlendMode(DX_BLENDMODE_ALPHA,(160-bossState.phaseResultTimer)*10);
            drawFieldModiGraph(0.0,120.0,384.0,120.0,384.0,136.0,0.0,136.0,overlayGraphs[bossState.phaseResult],TRUE);
            if(bossState.phaseResult!=0)
            {
                char text[12];
                sprintf(text,"%d",bossState.bonus);
                drawCenterText(224.0,166.0,text,GetColor(255,196,128),scoreFont);
            }
            SetDrawBlendMode(DX_BLENDMODE_NOBLEND,255);
        }
        else if(bossState.phaseResultTimer<=24)
        {
            double width=bossState.phaseResultTimer/3.0;
            drawFieldModiGraph(0.0,128.0-width,384.0,128.0-width,384.0,128.0+width,0.0,128.0+width,overlayGraphs[bossState.phaseResult],TRUE);
            if(bossState.phaseResult!=0)
            {
                SetDrawBlendMode(DX_BLENDMODE_ALPHA,bossState.phaseResultTimer*10);
                char text[12];
                sprintf(text,"%d",bossState.bonus);
                drawCenterText(224.0,166.0,text,GetColor(255,196,128),scoreFont);
                SetDrawBlendMode(DX_BLENDMODE_NOBLEND,255);
            }
        }
        else
        {
            drawFieldModiGraph(0.0,120.0,384.0,120.0,384.0,136.0,0.0,136.0,overlayGraphs[bossState.phaseResult],TRUE);
            if(bossState.phaseResult!=0)
            {
                char text[12];
                sprintf(text,"%d",bossState.bonus);
                drawCenterText(224.0,166.0,text,GetColor(255,196,128),scoreFont);
            }
        }
    }
    if(bossState.specialCounter==0)return;
    if(bossState.specialCounter==2)
    {
        if(bossState.phaseTitleActive!=0)
        {
            SetDrawBlendMode(DX_BLENDMODE_ALPHA,(int)bossState.titleOpacity);
            if(bossState.specialKind==4)
                drawFieldRotaGraph(bossState.titleSlide-70.0,224.0,1.0,0.0,bossState.specialData,TRUE,FALSE);
            else if(bossState.specialKind==5)
                drawFieldRotaGraph(bossState.titleSlide-100.0,224.0,1.0,0.0,bossState.specialData,TRUE,FALSE);
            else if(bossState.specialKind==7)
                drawFieldRotaGraph(bossState.titleSlide-35.0,174.0,1.0,0.0,bossState.specialData,TRUE,FALSE);
            else
                drawFieldRotaGraph(bossState.titleSlide,224.0,1.0,0.0,bossState.specialData,TRUE,FALSE);
        }
        if(player.y<96.0) SetDrawBlendMode(DX_BLENDMODE_ALPHA,(int)(player.y*255.0/96.0));
        else SetDrawBlendMode(DX_BLENDMODE_NOBLEND,255);
        drawRightText(bossState.titleX+1.0,bossState.titleY+1.0,bossState.phaseDisplayName,GetColor(0,0,0),bombNameFont);
        drawRightText(bossState.titleX,bossState.titleY,bossState.phaseDisplayName,GetColor(240,240,240),bombNameFont);
        drawRightText(bossState.titleX-42.0,bossState.titleY+20.0,"History",GetColor(255,220,160),historyFont);
        if(difficulty==5)
        {
            attempts=saveData.secondarySpellRecord[playerCharacter][playerShot][bossState.spellRecordIndex-153][0];
            captures=saveData.secondarySpellRecord[playerCharacter][playerShot][bossState.spellRecordIndex-153][1];
        }
        else
        {
            attempts=saveData.spellRecord[playerCharacter][playerShot][bossState.spellRecordIndex][0];
            captures=saveData.spellRecord[playerCharacter][playerShot][bossState.spellRecordIndex][1];
        }
        if(attempts>=1000)attempts=999;
        if(captures>=1000)captures=999;
        sprintf(hudText,"%d/%d",captures,attempts);
        drawRightText(bossState.titleX-5.0,bossState.titleY+20.0,hudText,GetColor(240,240,240),historyFont);
        drawRightText(bossState.titleX-126.0,bossState.titleY+20.0,"Bonus",GetColor(255,220,160),historyFont);
        if(bossState.phaseMiss!=0 || bossState.phaseBomb!=0) sprintf(hudText,"%s","Failed ");
        else sprintf(hudText,"%d",bossState.bonus);
        drawRightText(bossState.titleX-84.0,bossState.titleY+20.0,hudText,GetColor(240,240,240),historyFont);
    }
    else
    {
        if(player.y<96.0) SetDrawBlendMode(DX_BLENDMODE_ALPHA,(int)(player.y*255.0/96.0));
        else SetDrawBlendMode(DX_BLENDMODE_NOBLEND,255);
    }
    if(enemies[bossState.specialIndex].maxHealth==0)
    {
        DrawBox(40,23,42,25,GetColor(255,240,240),TRUE);
        DrawBox(40,25,42,26,GetColor(0,0,0),TRUE);
    }
    else
    {
        int right=(int)((double)enemies[bossState.specialIndex].health/enemies[bossState.specialIndex].maxHealth*320.0)+40;
        DrawBox(40,23,right,25,GetColor(255,240,240),TRUE);
        DrawBox(40,25,right,26,GetColor(0,0,0),TRUE);
    }
    DrawStringToHandle(41,27,bossState.bossDisplayName,GetColor(0,0,0),historyFont,0,FALSE);
    DrawStringToHandle(40,26,bossState.bossDisplayName,GetColor(255,255,32),historyFont,0,FALSE);
    for(int i=1;i<=bossState.specialLevel;i++)
    {
        if(i<=5) DrawRotaGraph(i*10+32,41,0.7,0.0,overlayGraphs[9],TRUE,FALSE);
        else DrawRotaGraph((i-5)*10+32,49,0.7,0.0,overlayGraphs[9],TRUE,FALSE);
    }
    if(bossState.phaseSeconds>=100)
    {
        strcpy(hudText,"99.");
        drawRightText(370.0,0.0,hudText,GetColor(255,255,255),timerIntegerFont);
        strcpy(hudText,"99");
        drawRightText(384.0,4.5,hudText,GetColor(255,255,255),timerFractionFont);
    }
    else if(bossState.phaseSeconds>=0)
    {
        int fraction=(59-bossState.phaseFrame)*166/100;
        unsigned int color=bossState.phaseSeconds>=10?GetColor(255,255,255):GetColor(240,0,0);
        if(bossState.phaseSeconds<=9) sprintf(hudText,"0%d.",bossState.phaseSeconds);
        else sprintf(hudText,"%d.",bossState.phaseSeconds);
        drawRightText(370.0,0.0,hudText,color,timerIntegerFont);
        if(fraction<=9) sprintf(hudText,"0%d",fraction);
        else sprintf(hudText,"%d",fraction);
        drawRightText(384.0,4.5,hudText,color,timerFractionFont);
    }
    else
    {
        strcpy(hudText,"00.");
        drawRightText(370.0,0.0,hudText,GetColor(240,0,0),timerIntegerFont);
        strcpy(hudText,"00");
        drawRightText(384.0,4.5,hudText,GetColor(240,0,0),timerFractionFont);
    }
    SetDrawBlendMode(DX_BLENDMODE_NOBLEND,255);
}

void drawStageBanners()
{
    if(stageTitle.stageTitleActive!=0)
    {
        if(stageTitle.stageTitleFrame<=128) SetDrawBlendMode(DX_BLENDMODE_ALPHA,192);
        else SetDrawBlendMode(DX_BLENDMODE_ALPHA,(int)(stageTitle.stageTitleAlpha*0.75));
        DrawBox(32,64,(int)(stageTitle.stageTitleFrame*stageTitle.stageTitleFrame*0.08)+32,192,GetColor(16,16,16),TRUE);
        SetDrawBlendMode(DX_BLENDMODE_ALPHA,stageTitle.stageTitleAlpha);
        drawFieldRotaGraph(192.0,160.0,1.0,0.0,stageTitle.stageTitleGraph,TRUE,FALSE);
        SetDrawBlendMode(DX_BLENDMODE_NOBLEND,255);
    }
    if(player.clearBonusFrame!=0)
    {
        player.clearBonusFrame--;
        if(player.clearBonusFrame>=155) SetDrawBlendMode(DX_BLENDMODE_ALPHA,(180-player.clearBonusFrame)*10);
        else if(player.clearBonusFrame<=25) SetDrawBlendMode(DX_BLENDMODE_ALPHA,player.clearBonusFrame*10);
        char text[12];
        sprintf(text,"%d",player.clearBonus);
        drawCenterText(225.0,113.0,"Stage Clear",GetColor(48,0,0),titleFont);
        drawCenterText(224.0,112.0,"Stage Clear",GetColor(207,0,0),titleFont);
        drawCenterText(224.0,166.0,"CLEAR BONUS",GetColor(175,175,175),scoreFont);
        drawCenterText(224.0,191.0,text,GetColor(175,175,175),scoreFont);
        SetDrawBlendMode(DX_BLENDMODE_NOBLEND,255);
    }
    if(musicBanner.frames!=0)
    {
        musicBanner.frames--;
        if(musicBanner.frames>=360)return;
        if(musicBanner.frames>=100) approachValue(&musicBanner.x,380.0,20.0);
        else if(musicBanner.frames<=60) approachValue(&musicBanner.x,800.0,30.0);
    }
}

void drawHud()
{
    char scoreText[12];
    int i, scoreNum;
    char decimalText[4], difficultyText[12];
    int grazeNum=player.graze;
    char powerText[4], grazeText[12];
    scoreNum=player.score;
    sprintf(scoreText,"%d%d%d%d%d%d%d%d%d",decimalDigit(scoreNum,8),decimalDigit(scoreNum,7),decimalDigit(scoreNum,6),decimalDigit(scoreNum,5),decimalDigit(scoreNum,4),decimalDigit(scoreNum,3),decimalDigit(scoreNum,2),decimalDigit(scoreNum,1),decimalDigit(scoreNum,0));
    DrawStringToHandle(506,59,scoreText,GetColor(240,240,240),scoreFont,0,FALSE);
    if(difficulty==5) scoreNum=saveData.secondaryScore[playerCharacter][playerShot][bossState.spellRecordIndex-153];
    else scoreNum=saveData.highScore[difficulty][playerCharacter][playerShot];
    if(scoreNum>player.score)
    {
        sprintf(scoreText,"%d%d%d%d%d%d%d%d%d",decimalDigit(scoreNum,8),decimalDigit(scoreNum,7),decimalDigit(scoreNum,6),decimalDigit(scoreNum,5),decimalDigit(scoreNum,4),decimalDigit(scoreNum,3),decimalDigit(scoreNum,2),decimalDigit(scoreNum,1),decimalDigit(scoreNum,0));
        DrawStringToHandle(506,38,scoreText,GetColor(240,240,240),scoreFont,0,FALSE);
    }
    else DrawStringToHandle(506,38,scoreText,GetColor(240,240,240),scoreFont,0,FALSE);
    for(i=0;i<player.lives;i++) DrawGraph(i*12+508,98,overlayGraphs[8],TRUE);
    for(i=0;i<player.bombs;i++) DrawGraph(i*12+508,130,overlayGraphs[9],TRUE);
    sprintf(powerText,"%d.",player.power/100);
    sprintf(decimalText,"%d%d",player.power/10%10,player.power%10);
    DrawStringToHandle(508,157,powerText,GetColor(240,240,240),scoreFont,0,FALSE);
    DrawStringToHandle(530,160,decimalText,GetColor(240,240,240),decimalFont,0,FALSE);
    sprintf(grazeText,"%d",player.graze);
    DrawStringToHandle(508,190,grazeText,GetColor(240,240,240),scoreFont,0,FALSE);
    switch(difficulty)
    {
    case 0:
        strcpy(difficultyText,"EASY");
        DrawStringToHandle(505,13,difficultyText,GetColor(240,240,240),difficultyFont,GetColor(32,196,32),FALSE);break;
    case 1:
        strcpy(difficultyText,"NORMAL");
        DrawStringToHandle(490,13,difficultyText,GetColor(240,240,240),difficultyFont,GetColor(32,128,128),FALSE);break;
    case 2:
        strcpy(difficultyText,"HARD");
        DrawStringToHandle(505,13,difficultyText,GetColor(240,240,240),difficultyFont,GetColor(32,32,196),FALSE);break;
    case 3:
        strcpy(difficultyText,"LUNATIC");
        DrawStringToHandle(485,13,difficultyText,GetColor(240,240,240),difficultyFont,GetColor(140,32,140),FALSE);break;
    case 4:
        strcpy(difficultyText,"EXTRA");
        DrawStringToHandle(500,13,difficultyText,GetColor(16,16,16),difficultyFont,GetColor(240,240,240),FALSE);break;
    case 5:
        strcpy(difficultyText,"OMNIVERSE");
        DrawStringToHandle(470,13,difficultyText,GetColor(240,240,240),difficultyFont,GetColor(32,32,32),FALSE);break;
    }
    DrawGraph(1,player.fieldMeterPosition+10,overlayGraphs[10],TRUE);
    DrawGraph(1,player.fieldMeterPosition+10+player.fieldMeterLength,overlayGraphs[12],TRUE);
    DrawGraph(1,74,overlayGraphs[11],TRUE);
    DrawGraph(1,player.fieldMeterPosition+394,overlayGraphs[13],TRUE);
}

// Observed post-HUD decimal format. Its original consumer is unknown.
extern const char decimalFormat[] = "%d";

void drawEffectsEarly()
{
    for (int i = 0; i < 50; i++) {
        if (effects[i].active != 1)
            continue;
        switch (effects[i].kind) {
        case 0:
            SetDrawBlendMode(DX_BLENDMODE_ALPHA, 255 - effects[i].frame * 10);
            DrawCircle((int)effects[i].x + 32, (int)effects[i].y + 16,
                       effects[i].frame * 3, effects[i].color, TRUE);
            break;
        case 1:
            SetDrawBlendMode(DX_BLENDMODE_ALPHA, 255 - effects[i].frame * 8);
            DrawCircle((int)effects[i].x + 32, (int)effects[i].y + 16,
                       effects[i].frame * 14, effects[i].color, TRUE);
            break;
        case 2:
            SetDrawBlendMode(DX_BLENDMODE_ALPHA, 255 - effects[i].frame * 8);
            DrawCircle((int)effects[i].x + 32, (int)effects[i].y + 16,
                       effects[i].frame * 12, effects[i].color, TRUE);
            break;
        }
    }
    for (int j = 0; j < 32; j++) {
        if (bubbles[j].active != 1)
            continue;
        SetDrawBlendMode(DX_BLENDMODE_ADD, 255);
        drawFieldRotaGraph((float)bubbles[j].x, (float)bubbles[j].y, bubbles[j].radius * 0.0196,
                           1.0, sceneGraphs[1], FALSE, FALSE);
    }
    SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 255);
}

void drawEffectsLate()
{
    for (int i = 0; i < 50; i++) {
        if (effects[i].active != 1)
            continue;
        switch (effects[i].kind) {
        case 10:
            SetDrawBlendMode(DX_BLENDMODE_ALPHA, effects[i].frame * 3);
            DrawCircle((int)effects[i].x + 32, (int)effects[i].y + 16,
                       256 - (int)(effects[i].frame * 6.4), effects[i].color, TRUE);
            break;
        case 11:
            SetDrawBlendMode(DX_BLENDMODE_ALPHA, 255 - effects[i].frame * 10);
            DrawCircle((int)effects[i].x + 32, (int)effects[i].y + 16,
                       effects[i].frame * 12, effects[i].color, TRUE);
            break;
        case 12:
            SetDrawBlendMode(DX_BLENDMODE_ALPHA, effects[i].frame * 3);
            DrawCircle((int)enemies[bossState.specialIndex].x + 32, (int)enemies[bossState.specialIndex].y + 16,
                       256 - (int)(effects[i].frame * 6.4), effects[i].color, TRUE);
            break;
        case 13:
            SetDrawBlendMode(DX_BLENDMODE_ALPHA, effects[i].frame * 3);
            DrawCircle((int)player.x + 32, (int)player.y + 16,
                       256 - (int)(effects[i].frame * 6.4), effects[i].color, TRUE);
            break;
        case 14:
            SetDrawBlendMode(DX_BLENDMODE_ADD, 255 - effects[i].frame * 4);
            DrawCircle((int)effects[i].x + 32, (int)effects[i].y + 16,
                       effects[i].frame * 3, effects[i].color, TRUE);
            break;
        case 15:
            SetDrawBlendMode(DX_BLENDMODE_ALPHA, effects[i].frame * 3);
            DrawCircle((int)bubbles[0].x + 32, (int)bubbles[0].y + 16,
                       256 - (int)(effects[i].frame * 6.4), effects[i].color, TRUE);
            break;
        }
    }
    SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 255);
    for (int j = 0; j < 32; j++) {
        if (bubbles[j].active != 1)
            continue;
        setScaledDrawBright(bubbles[j].red, bubbles[j].green, bubbles[j].blue);
        drawFieldRotaGraph((float)bubbles[j].x, (float)bubbles[j].y, bubbles[j].radius * 0.01,
                           (double)sceneFrame, sceneGraphs[2], TRUE, FALSE);
    }
    SetDrawBright(254, 254, 254);
}

void drawWhiteFlash()
{
    if(whiteFlashActive>0)
    {
        SetDrawBlendMode(DX_BLENDMODE_ALPHA,(int)whiteFlashAlpha);
        DrawBox(32,16,416,464,GetColor(255,255,255),TRUE);
        SetDrawBlendMode(DX_BLENDMODE_NOBLEND,0);
    }
}

void drawBullets()
{
    int begin,group,end;
    for(group=0;group<=2;group++)
    {
        int i;
        begin=group*1000; end=begin+1000;
        SetDrawBlendMode(DX_BLENDMODE_NOBLEND,255);
        for(i=begin;i<end;i++)
            if(bullets[i].active==1 && bullets[i].blendMode==0) drawLiveBullet(i);
        SetDrawBlendMode(DX_BLENDMODE_ADD,255);
        for(i=begin;i<end;i++)
            if(bullets[i].active==1 && bullets[i].blendMode==2 && bullets[i].blendParam==255) drawLiveBullet(i);
        for(i=begin;i<end;i++)
            if(bullets[i].active==2 || bullets[i].active==3 ||
               (bullets[i].active==1 && bullets[i].blendMode!=0 &&
               (bullets[i].blendMode!=2 || bullets[i].blendParam!=255)))
            {
                if(bullets[i].active==1)
                {
                    SetDrawBlendMode(bullets[i].blendMode,bullets[i].blendParam);
                    drawLiveBullet(i);
                }
                else if(bullets[i].active==2) drawAppearingBullet(i);
                else if(bullets[i].active==3) drawDisappearingBullet(i);
            }
    }
    SetDrawBlendMode(DX_BLENDMODE_NOBLEND,255);
}

void updateBossPhaseTimer()
{
    if (bossState.phaseResultTimer != 0)
        bossState.phaseResultTimer--;
    if (bossState.specialCounter == 0)
        return;
    if (bossState.specialCounter == 2) {
        if (bossState.phaseTitleActive != 0) {
            if (184.0 <= bossState.titleSlide && bossState.titleSlide <= 216.0) {
                bossState.titleSlide -= 0.6;
                bossState.titleOpacity -= 1.5;
            } else if (bossState.titleSlide <= 0.0) {
                bossState.titleSlide -= 12.0;
                bossState.titleOpacity -= 3.0;
                if (bossState.titleOpacity <= 0.0)
                    bossState.phaseTitleActive = 0;
            } else {
                bossState.titleSlide -= 12.0;
            }
        }
        if (bossState.titleY > 19.0) {
            if (bossState.titleX > 384.0)
                approachValue(&bossState.titleX,383.0,12.0);
            else
                approachValue(&bossState.titleY,19.0,12.0);
        }
        if (bossState.phaseSeconds < bossState.phaseDuration - 5)
            bossState.bonus -= bossState.bonusDecay;
    }
    if (bossState.phaseFrame++ == 59) {
        bossState.phaseFrame = 0;
        if (bossState.phaseSeconds-- == 0)
            finishBossPhase(1);
    }
}

void drawFieldFrame()
{
    DrawGraph(0,0,frameGraphs[0],FALSE);
    DrawGraph(32,0,frameGraphs[1],FALSE);
    DrawGraph(32,464,frameGraphs[2],FALSE);
    DrawGraph(416,0,frameGraphs[3],FALSE);
    drawHud();
    if(bossState.specialFlag!=0 && bossState.specialEnabled!=0 && 0.0<enemies[bossState.specialIndex].x && enemies[bossState.specialIndex].x<384.0)
        DrawRotaGraph((int)enemies[bossState.specialIndex].x+32,472,1.0,0.0,overlayGraphs[6],TRUE,FALSE);
}

void drawScene()
{
    if(drawBrightness!=255) SetDrawBright(drawBrightness,drawBrightness,drawBrightness);
    drawScenery();
    // Original has a real third condition compiled as a literal zero test.
    // Its historical source spelling and purpose are not recoverable.
    if(suppressMusicBanner!=1 || practiceMode!=0 || false)
    {
        if(drawBrightness!=255) SetDrawBright(drawBrightness,drawBrightness,drawBrightness);
        drawEffectsEarly();
        drawPlayerAttacks();
        drawItems();
        drawEnemies();
        if(drawBrightness!=255) SetDrawBright(254,254,254);
        drawBombEffect();
        drawPlayerSprite();
        if(drawBrightness!=255) SetDrawBright(drawBrightness,drawBrightness,drawBrightness);
        drawBullets();
        drawEffectsLate();
        if(drawBrightness!=255) SetDrawBright(254,254,254);
        if(CheckStatePadOrKey(configpad.slow)>0)
            drawFieldRotaGraph(player.x,player.y,1.0,0.0,focusGraphs[0],TRUE,FALSE);
    }
    if(drawBrightness!=255) SetDrawBright(254,254,254);
    drawSpecialSceneVisuals();
    drawBossHud();
    drawBombCaption();
    drawStageBanners();
    drawFieldFrame();
    drawWhiteFlash();
    drawFPS(572,465);
    if(ending.fade>=1)
    {
        SetDrawBlendMode(DX_BLENDMODE_SUB,ending.fade);
        DrawBox(0,0,640,480,GetColor(255,255,255),TRUE);
        SetDrawBlendMode(DX_BLENDMODE_NOBLEND,255);
        ending.fade++;
    }
}

