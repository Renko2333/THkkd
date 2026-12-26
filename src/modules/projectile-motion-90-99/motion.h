extern double scratchValues[40];
extern int scratchCounters[40];



void approachValue(double *,double,double);
int selectDifficulty(int,int,int,int,int,int);
void moveVerticalAndMark(int index);
void moveOffsetColumn(int index);
void moveExpandingOrbit(int index);
void moveSpiralEmit(int index);
void moveOrbitEmit(int index);
void approachThenBurst(int index);
void moveEaseTransition(int index);
void moveFigureEightEmit(int index);
void moveTowardPlayerEmit(int index);
void approachHorizontalAndColor(int index);
