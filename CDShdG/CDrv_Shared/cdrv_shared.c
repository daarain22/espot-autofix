/* EasyCASE V6.5 25.05.2004 09:45:05 */
/* EasyCASE O
If=horizontal
LevelNumbers=no
LineNumbers=no
Colors=16777215,0,12582912,12632256,0,0,0,16711680,8388736,0,33023,32768,0,0,0,0,0,32768,12632256,255,65280,255,255,16711935
ScreenFont=Courier New,Standard,100,4,-13,0,400,0,0,0,0,0,0,3,2,1,49,96,96
PrinterFont=Courier New,,100,4,-83,0,400,0,0,0,0,0,0,3,2,1,49,600,600
LastLevelId=11 */
/* EasyCASE ( 1 */
/*<RBHead>
 *************************************************************************
 *                                                                       *
 *                      ROBERT BOSCH GMBH                                *
 *                          STUTTGART                                    *
 *                                                                       *
 *          Alle Rechte vorbehalten - All rights reserved                *
 *                                                                       *
 *************************************************************************

 *************************************************************************
 *    Administrative Information (automatically filled in by eASEE)      *
 *************************************************************************
 *
 * $Filename__:$
 *
 * $Author____:$
 *
 * $Function__:$
 *
 *************************************************************************
 * $Domain____:$
 * $User______:$
 * $Date______:$
 * $Class_____:$
 * $Name______:$
 * $Variant___:$
 * $Revision__:$
 * $Type______:$
 * $State_____:$
 * $Generated_:$
 *************************************************************************
 *
 * $UniqueName:$
 * $Component_:$
 *
 *
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
 </RBHead>*/
#define     CDRV_SHARED_ModId                    /* Module Identifier    */

/* Include Headerfiles                                                   */
/* ===================                                                   */

#include "common.h"
#include "cdrv_shared.d"        /* DAMOS definitions and declarations    */
#include "cdrv_shared.h"        /* cdrv common header                    */

void    cdrv_shared_Proc_Ini(void);

/*   check system constants used in this module */

#ifndef SY_2SG
  #error >>>> 'SY_2SG' undefined!
#endif

#ifndef NUMCYLCAL_SY
  #error >>>> 'NUMCYLCAL_SY' undefined!
#endif

#ifndef NUMCYLMAX_SY
  #error >>>> 'NUMCYLMAX_SY' undefined!
#endif

/* Define-Constants                                                      */
/* ================                                                      */




uint16 CDRV_TDC_CYL      	[NUMCYLMAX_SY];      /* distance beween TDC positions (SLAVE) */
uint16 CDRV_DELTA_TDC_CYL	[NUMCYLMAX_SY];
#if (SY_2SG > 0)
uint16 CDRV_TDC_S1_CYL      	[NUMCYLMAX_SY];
uint16 CDRV_DELTA_TDC_S1_CYL	[NUMCYLMAX_SY];
#endif


void    cdrv_shared_Proc_Ini(void)
{
	/*  */
	uint16 i;   	/* actual index */
	uint16 j;   	/* predessor of i */
	uint16 numCyl;	/* actual number of cylinders */

	numCyl = Epm_numCyl;

    for (i = 0; i < numCyl; i++)
    {
        if (i==0)
		{
			j = numCyl - 1;
		}
		else
		{
			j = i - 1;
		}

		/* all TDCs positions are from Epm_phiCyl[ctCyl] */
        CDRV_TDC_CYL[i]   = (uint16)EPMSRV_GETAGCYL(i);

        /* calulate distances between TDCs */
        CDRV_DELTA_TDC_CYL[i]   = (uint16)((uint16)EPMSRV_GETAGCYL(i) - (uint16)EPMSRV_GETAGCYL(j)) & (uint16)EPM_PHIMAX_SY;
	}


        /* Init the unused elements */
  #if (NUMCYLCAL_SY > 0)
	for (i = numCyl; i < NUMCYLMAX_SY; i++)
    {
        CDRV_TDC_CYL[i]       	 = 0xffff;
        CDRV_DELTA_TDC_CYL[i] 	 = 0xffff;
    }
  #endif


/******************************************************************************/
/* In the Master-ECU Epm_phiCyl[i] contains the TDCs of the Master-Cylinders  */
/* In the Slave-ECU Epm_phiCyl[i] contains the TDCs of the Slave-Cylinders    */
/* To be compatible the Slave TDCs and Delta-TDCs are doubled.                */
/******************************************************************************/
  #if (SY_2SG > 0)
	for (i = 0; i < NUMCYLMAX_SY; i++)
    {
		CDRV_TDC_S1_CYL[i]       = CDRV_TDC_CYL[i];
		CDRV_DELTA_TDC_S1_CYL[i] = CDRV_DELTA_TDC_CYL[i];
    }
  #endif


}

/* CDRV_BM_CYL[] is no more needed in MDG1  C. Kluth 02.05.2013 */
