#include "mesh.h"
#include <math.h>
#include "mesh.inc"
#include "../parameter-selection/selection.h"
#include "load-scene.inc"

extern int suppressMusicBanner;
#include "update.inc"

float quad[6][4]={{-1,1,0,0},{1,1,1,0},{-1,-1,0,1},{1,-1,1,1},{-1,-1,0,1},{1,1,1,0}};
