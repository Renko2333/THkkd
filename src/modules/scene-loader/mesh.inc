void addBackgroundPanel(int graph,int textureSize,int left,int top,int right,int bottom,float halfWidth,float halfHeight,int mode,float front,float frontLimit,float backLimit,float back,float x,float y,int slices)
{
    int i;
    float uOffset, vOffset, scaleU, scaleV;
    if (backgroundPanelCount >= 10)
        return;
    i = backgroundPanelCount++;
    backgroundPanels[i].graph = graph;
    backgroundPanels[i].textureSize = textureSize;
    backgroundPanels[i].left = left;
    backgroundPanels[i].top = top;
    backgroundPanels[i].right = right;
    backgroundPanels[i].bottom = bottom;
    backgroundPanels[i].halfWidth = halfWidth;
    backgroundPanels[i].halfHeight = halfHeight;
    backgroundPanels[i].mode = mode;
    backgroundPanels[i].front = front;
    backgroundPanels[i].frontLimit = frontLimit;
    backgroundPanels[i].backLimit = backLimit;
    backgroundPanels[i].back = back;
    backgroundPanels[i].sliceCount = 11;
    if (backgroundPanels[i].mode == 0)
        backgroundPanels[i].sliceCount = slices;
    if (backgroundPanels[i].sliceCount - 1 <= 0)
        return;
    backgroundPanels[i].step = (backgroundPanels[i].front - backgroundPanels[i].back) / (backgroundPanels[i].sliceCount - 1);
    uOffset = (float)backgroundPanels[i].left / backgroundPanels[i].textureSize;
    scaleU = (float)(backgroundPanels[i].right - backgroundPanels[i].left) / backgroundPanels[i].textureSize;
    vOffset = (float)backgroundPanels[i].top / backgroundPanels[i].textureSize;
    scaleV = (float)(backgroundPanels[i].bottom - backgroundPanels[i].top) / backgroundPanels[i].textureSize;
    for (int j = 0; j < backgroundPanels[i].sliceCount; j++) {
        backgroundPanels[i].slices[j].center.x = x;
        backgroundPanels[i].slices[j].center.y = y;
        backgroundPanels[i].slices[j].center.z = backgroundPanels[i].back - backgroundPanels[i].step + backgroundPanels[i].step * j;
        for (int k = 0; k < 6; k++) {
            backgroundPanels[i].slices[j].vertices[k].a = 255;
            backgroundPanels[i].slices[j].vertices[k].b = 255;
            backgroundPanels[i].slices[j].vertices[k].g = 255;
            backgroundPanels[i].slices[j].vertices[k].r = 255;
            backgroundPanels[i].slices[j].vertices[k].u = scaleU * quad[k][2] + uOffset;
            backgroundPanels[i].slices[j].vertices[k].v = scaleV * quad[k][3] + vOffset;
        }
    }
}
