void updateBackgroundPanels()
{
    int j, k;
    for (int i = 0; i < backgroundPanelCount; i++) {
        for (j = 0; j < backgroundPanels[i].sliceCount; j++) {
            backgroundPanels[i].slices[j].center.z -= 3.0;
            for (k = 0; k < 6; k++) {
                switch (backgroundPanels[i].mode) {
                case 0:
                    backgroundPanels[i].slices[j].vertices[k].pos.x = backgroundPanels[i].slices[j].center.x + backgroundPanels[i].halfWidth * quad[k][0];
                    backgroundPanels[i].slices[j].vertices[k].pos.y = backgroundPanels[i].slices[j].center.y + backgroundPanels[i].halfHeight * quad[k][1];
                    backgroundPanels[i].slices[j].vertices[k].pos.z = backgroundPanels[i].slices[j].center.z;
                    break;
                case 1:
                    backgroundPanels[i].slices[j].vertices[k].pos.x = backgroundPanels[i].slices[j].center.x;
                    backgroundPanels[i].slices[j].vertices[k].pos.y = backgroundPanels[i].slices[j].center.y + backgroundPanels[i].halfHeight * quad[k][1];
                    backgroundPanels[i].slices[j].vertices[k].pos.z = backgroundPanels[i].slices[j].center.z + backgroundPanels[i].step / 2 * quad[k][0];
                    break;
                case 2:
                    backgroundPanels[i].slices[j].vertices[k].pos.x = backgroundPanels[i].slices[j].center.x + backgroundPanels[i].halfWidth * quad[k][0];
                    backgroundPanels[i].slices[j].vertices[k].pos.y = backgroundPanels[i].slices[j].center.y;
                    backgroundPanels[i].slices[j].vertices[k].pos.z = backgroundPanels[i].slices[j].center.z + backgroundPanels[i].step / 2 * quad[k][1];
                    break;
                }
            }
        }
        if (backgroundPanels[i].front - backgroundPanels[i].frontLimit <= 0.0) {
        } else if (backgroundPanels[i].backLimit - backgroundPanels[i].back <= 0.0) {
        } else {
            for (j = 0; j < backgroundPanels[i].sliceCount; j++) {
                if (backgroundPanels[i].slices[j].center.z < backgroundPanels[i].back - backgroundPanels[i].step * 0.5f) {
                    float under = backgroundPanels[i].back - backgroundPanels[i].step * 0.5f - backgroundPanels[i].slices[j].center.z;
                    backgroundPanels[i].slices[j].center.z = backgroundPanels[i].front + backgroundPanels[i].step * 0.5f - under;
                } else if (backgroundPanels[i].slices[j].center.z > backgroundPanels[i].front + backgroundPanels[i].step * 0.5f) {
                    float over = backgroundPanels[i].slices[j].center.z - (backgroundPanels[i].front + backgroundPanels[i].step * 0.5f);
                    backgroundPanels[i].slices[j].center.z = backgroundPanels[i].back - backgroundPanels[i].step * 0.5f + over;
                }
                for (k = 0; k < 6; k++) {
                    float z = backgroundPanels[i].slices[j].vertices[k].pos.z;
                    if (z <= backgroundPanels[i].back)
                        backgroundPanels[i].slices[j].vertices[k].a = 0;
                    else if (backgroundPanels[i].back < z && z < backgroundPanels[i].backLimit)
                        backgroundPanels[i].slices[j].vertices[k].a = (unsigned char)(255.0 / (backgroundPanels[i].backLimit - backgroundPanels[i].back) * (z - backgroundPanels[i].back));
                    else if (backgroundPanels[i].backLimit <= z && z <= backgroundPanels[i].frontLimit)
                        backgroundPanels[i].slices[j].vertices[k].a = 255;
                    else if (backgroundPanels[i].frontLimit < z && z < backgroundPanels[i].front)
                        backgroundPanels[i].slices[j].vertices[k].a = (unsigned char)(255.0 / (backgroundPanels[i].front - backgroundPanels[i].frontLimit) * (backgroundPanels[i].front - z));
                    else if (backgroundPanels[i].front <= z)
                        backgroundPanels[i].slices[j].vertices[k].a = 0;
                }
            }
        }
    }
}

void swapBackgroundSlices(BackgroundSlice *a, BackgroundSlice *b)
{
    BackgroundSlice temp = *a;
    *a = *b;
    *b = temp;
}

void sortBackgroundSlices()
{
    int j;
    for(int i=0;i<backgroundPanelCount;i++)
        for(j=0;j<backgroundPanels[i].sliceCount;j++)
            for(int k=j+1;k<backgroundPanels[i].sliceCount;k++)
                if(backgroundPanels[i].slices[j].center.z < backgroundPanels[i].slices[k].center.z)
                    swapBackgroundSlices(&backgroundPanels[i].slices[j],&backgroundPanels[i].slices[k]);
}

void drawBackgroundPanels()
{
    int i,j;
    if (suppressMusicBanner == 0) {
        updateBackgroundPanels();
        sortBackgroundSlices();
    }
    SetDrawArea(32,16,416,464);
    for(i=0;i<backgroundPanelCount;i++)
        for(j=0;j<backgroundPanels[i].sliceCount;j++)
            DrawPolygon3D(backgroundPanels[i].slices[j].vertices,2,backgroundPanels[i].graph,1);
    SetDrawArea(0,0,640,480);
}
