#include <DxLib.h>
#include <limits.h>
#include <string.h>

struct FunctionTime {
    int elapsed;
    char label[64];
};

FunctionTime func_tm[30];
int func_count;
LONGLONG lt;

void recordFunctionTime(const char *label, int finish)
{
    if (func_count >= 30) {
        printfDx("func_count‚Ì’l%d‚ªˆÙí‚Å‚·\n", func_count);
        return;
    }
    LONGLONG current = GetNowHiPerformanceCount();
    FunctionTime *sample = &func_tm[func_count];
    LONGLONG elapsed = current - lt;
    if (elapsed < INT_MAX) {
        sample->elapsed = (int)elapsed;
        memcpy(sample->label, label, sizeof(sample->label)-1);
        sample->label[sizeof(sample->label)-1] = 0;
    } else
        sample->elapsed = -1;
    lt = current;
    if (finish) {
        for (int i = func_count+1; i < 30; ++i)
            func_tm[i].label[0] = 0;
        func_count = 0;
    } else
        func_count++;
}
