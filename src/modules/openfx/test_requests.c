#include "mlt_openfx_requests.h"
#include <assert.h>
int main(void)
{
    double r[4];
    assert(mltofx_window(20, 11, 0, 4, 2, .5, .5, r) == 4);
    assert(r[0] == 0 && r[1] == 0 && r[2] == 80 && r[3] == 8);
    assert(mltofx_window(20, 11, 8, 4, 2, .5, .5, r) == 11);
    assert(r[1] == 16 && r[3] == 22);
    assert(mltofx_window(20, 11, 0, 0, 1, 1, 1, r) == 11);
    assert(!mltofx_window(20, 11, 0, 4, 1, 0, 1, r));
    double times[] = {5, 7, 6, 8, 2.5, 2.5};
    mltofx_times t = {0};
    assert(mltofx_expand(&t, 6, times, 6) && t.count == 4);
    assert(t.values[0] == 5 && t.values[1] == 7 && t.values[2] == 8 && t.values[3] == 2.5);
    assert(!mltofx_expand(&t, 6, times, 3));
    times[1] = 100000;
    assert(!mltofx_expand(&t, 6, times, 2));
    times[1] = NAN;
    assert(!mltofx_expand(&t, 6, times, 2));
    times[1] = 2;
    assert(!mltofx_expand(&t, 6, times, 2));
}
