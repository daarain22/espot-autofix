#include "common.h"
#include "Std_Types.h"
#include "rba_Can.h"

//ISR generated from BCT are only with functions void/void
// Can ISR needs the controller id as parameter
#if (MDG1CPUVENDOR_SC == 2)
// Wrapper function for ISR in Can 0
void Can_Transfer_ISR_0(void)
{
  rba_Can_Transfer_ISR(0);
}

// Wrapper function for ISR in Can 1
void Can_Transfer_ISR_1(void)
{
  rba_Can_Transfer_ISR(1);
}

void Can_Transfer_ISR_2(void)
{
  rba_Can_Transfer_ISR(2);
}

// Wrapper function for ISR in Can 2
void Can_Transfer_ISR_3(void)
{
  rba_Can_Transfer_ISR(3);
}
#endif
