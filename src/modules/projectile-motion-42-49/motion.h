extern double scratchValues[40];

 // observed adjacent 80-byte coordinate regions, provisional ABI binding
void moveScaledAndEmitPair(int index);
void moveAndEmitPair(int index);
void moveFallingAndEmitPair(int index);
void moveThenEmit(int index);
void moveAlongPath(int index);
void moveAlongSplitPath(int index);
void moveOrbitsCombined(int index);
void moveSinePair(int index);
