#include <DxLib.h>
void setFieldViewport(double offsetX,double offsetY)
{
    MATRIX matrix;
    CreateViewportMatrix(&matrix,(float)(32.0+offsetX),(float)(16.0+offsetY),640.0f,480.0f);
    SetTransformToViewport(&matrix);
}
