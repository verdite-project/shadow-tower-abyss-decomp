#include "common.h"

void GsPkt_BeginFrame(void) {
    GsPkt_ResetFrame();
    GsPkt_Flush();
}
