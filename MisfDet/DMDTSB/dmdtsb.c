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

  #define     DMDTSB_ModId                /* module identifier */


 /* Include Headerfiles                                                  */
 /* ===================                                                  */


 #include   PROJECT_H       /* project specific header file              */
                            /*  (defined in MAK- or PSB-file)            */
 #include   DFPMDEF_H       /* methods of fault path management          */
                            /*  (defined in <project>.h)                 */
                            /*  (if not necessary remove include line)   */
 #include   <DMDTSB.d>
                            /* DAMOS definitions and declarations:       */
                            /*  - definitions of local RAMs, exported    */
                            /*    RAMs and Application Parameters        */
                            /*  - declarations of imported RAMs and      */
                            /*    Application Parameters                 */
#include    "misfdet.h"
 #include "dmdtsb.h"
 #include DSMDEF_H


 /************************************************************************/
 /*                 Check of system constants used in this module        */
 /************************************************************************/

 #ifndef SY_DMDSEGV
    #error >>>> 'SY_DMDSEGV' not defined!
 #endif

 #ifndef SY_DMDSTQ
     #error >>>> 'SY_DMDSTQ' not defined!
 #elif (SY_DMDSTQ != 50)
    #error >>>> DMD Functions in MX17 domain need 'SY_DMDSTQ' == 50!
 #endif

 #ifndef ECUNUM_SY
     #error >>>> 'ECUNUM_SY' not defined!
 #endif

 /************************************************************************/
 /*                 Module Internal Definitions                          */
 /************************************************************************/

 /* Define-Constants                                                     */
 /* ================                                                     */
#define N_MEDIAN 7UL
#define ZW_20DEG  (20*4/3)
 /*{constant_definition...}*/

 /* Macros Local To This Module                                          */
 /* ===========================                                          */
 	#if(ECU_GENR_SY >= 6)
	#define zwout		Ign_iacalc_s8
	#endif
 /*{macro_definition...}*/


 /* Local Module RAM-Definitions (attribute static)                      */
 /* ===============================================                      */

 /* Definition of variables only local to this module. That is, not to   */
 /* be exported to other modules and not relevant for calibration.       */

static sint8 zwmedian[N_MEDIAN];
 /*{static_ram_section...}*/

 /* Local Prototypes (attribute static)                                  */
 /* ===================================                                  */

 /* Declarations (Prototypes) of functions, only used in this module     */

static real32 set_synchroseg_seglcnvf (uint16 kamfzkw, uint16 dmdseglkw );
static sint8 median_tsb (sint8 *);
 /*{static_function_prototype...}*/


 /************************************************************************/
 /*                 Global Definitions                                   */
 /************************************************************************/

 /* Exported RAM-Definitions                                             */
 /* ========================                                             */

 /* Definition of variables to be exported to other modules but not      */
 /* relevant for application                                             */

 /*{global_ram_definition...}*/

 /* Imported RAM-Definitions                                             */
 /* ========================                                             */

 /* Declaration of variables to be imported from other modules but not   */
 /* relevant for application                                             */

 /*{extern_ram_definition...}*/

 /************************************************************************/
 /*                 Definitions for statemachine                         */
 /************************************************************************/
 /*{statemachine}*/

 /************************************************************************/
 /*                Process Definitions                                   */
 /************************************************************************/


void dmdtsb_ini(void);
void dmdtsb_50ms(void);
void dmdtsb_syn(void);
#if (ECUNUM_SY == 2)
void dmdtsb_S0(void);
#endif


#define START_SECTION_Task_rsyn
#include "pragma.h"
static real32 set_synchroseg_seglcnvf(uint16 kamfzkw, uint16 dmdseglkw)
{
    sint16 temp1_S16,temp2_S16;

    /* kamfz_w initialization */
    if (kamfzkw <= MAXDMDSEGL)
    {
        kamfz_w = kamfzkw;
    }
    else
    {
        kamfz_w = MAXDMDSEGL;
    }

    /* dmdsegl_w initialization */
    if (dmdseglkw <= MAXDMDSEGL)
    {
        if(dmdseglkw >= MINDMDSEGL)
        {
            dmdsegl_w = dmdseglkw;
        }
        else
        {
            dmdsegl_w = MINDMDSEGL;
        }
    }
    else
    {
        dmdsegl_w = MAXDMDSEGL;
    }

    /* DMDphiLen initialization */
    DMDphiLen = EpmSrv_CnvInc2Ag((sint16)dmdsegl_w);

    /* EpmSrv_CnvInc2Ag is a function from EPM which converts "teeth increments" into
       an angle value which quantification depends on ANGLE_RES (factor defined by EPM) */


    /* DmdSegOff2SynPhiInt initialization */

    temp1_S16 = EpmSrv_CnvInc2Ag((sint16)MAXDMDSEGL);
    temp2_S16 = EpmSrv_CnvInc2Ag((sint16)(MAXDMDSEGL - dmdsegl_w + kamfz_w));

    /* DmdSegOff2SynPhiInt = MAXDMDSEGL + kamfz_w - EpmSeq_phiInt_CA[0] - dmdsegl_w */

    temp2_S16 = sub_S16S16_S16(temp2_S16,EpmSeq_phiInt_CA[0]);

    while (temp2_S16 < 0)
    {
        temp2_S16 = add_S16S16_S16(temp2_S16, temp1_S16);
    }
    
    DmdSegOff2SynPhiInt = temp2_S16;
    
    return ((real32)dmdsegl_w / (real32)MAXDMDSEGL);
}
#define STOP_SECTION_Task_rsyn
#include "pragma.h"


 /****************************************************************
 process: dmdtsb_ini
 purpose:
 ****************************************************************/

 #define START_SECTION_Task_rini
 #include "pragma.h"
void    dmdtsb_ini(void)
{
    uint32 i;

    /*-------------- initialisation to 0 only for start-stop functionality ----------------*/
#if (SY_DMDSEGV > 0)
    CLR_B_llvfzgz;
    CLR_B_zwlate;
    ctr_llvfzgz = 0;
#endif
    tsbsyctr = 0;
    /*-------------- end of initialisation to 0 only for start-stop functionality ---------*/
    seglcnvf_f = set_synchroseg_seglcnvf(KW_KAMFZ, KW_DMDSEGL);
    CLR_B_tsroov;

    zwavglp = ZW_20DEG;
    zwavglp_int = (ZW_20DEG<<8);
    for(i=0; i<N_MEDIAN; i++)
    {
        zwmedian[i] = ZW_20DEG;
    }
    MisfDet_cylCor = KW_ZYLKOR;
}
 #define STOP_SECTION_Task_rini
 #include "pragma.h"

 /****************************************************************
 process: dmdtsb_50ms
 purpose:
 ****************************************************************/

 #define START_SECTION_Task_r50ms
 #include "pragma.h"
void dmdtsb_50ms(void)
{
#if (SY_DMDSEGV > 0)
    if (midmd > KW_MIKHMXSWOON)
    {
        SET_B_stHys;
    }
    else
    {
        if (midmd < KW_MIKHMXSWOOFF)
        {
            CLR_B_stHys;
        }
    }
    if( GETBIT_B(KW_CWKAMFZKH,1) && GET_EngStrt_bStrtEnd && GET_B_ll && (VehV_v==0) && !(GET_B_stHys) &&
        getDscPermission(FID_CMDTSB_VFZG) && (GETBIT_B(KW_CWKAMFZKH,2) || (SrvB_GetBitU8_B(Clth_st,0))))
    {
        if(ctr_llvfzgz < MAXBYTE)
        {
            ctr_llvfzgz++;
        }
    }
    else
    {
        ctr_llvfzgz = 0;
    }
    PUT_B_llvfzgz(ctr_llvfzgz > KW_LLVFZGZCTR);
#endif
}
 #define STOP_SECTION_Task_r50ms
 #include "pragma.h"


#if (ECUNUM_SY == 2)
/****************************************************************
process: dmdtsb_SO  -- must be calculated before dmdtsb_syn (for 2SG)
purpose:
****************************************************************/
#define START_SECTION_Task_rsyn
#include "pragma.h"
void dmdtsb_S0(void)
{
    if(Epm_ctCyl == 0)
    {
        if(GET_B_masterhw)
        {
            zzylloc = -1;
        }
        else
        {
            zzylloc = ZZYLDELTAMS - 1;
        }
    }
}
#define STOP_SECTION_Task_rsyn
#include "pragma.h"
#endif


/****************************************************************
process: dmdtsb_syn
purpose:
****************************************************************/

#define START_SECTION_Task_rsyn
#include "pragma.h"
void    dmdtsb_syn(void)
{
    sint8 zzyltmp;
    sint16 temp_S16;
    sint32 temp_S32;

/*********  ignition_angle_late bloc : detection of a late ignition angle for 2nd segment switching ********************/

    if((Epm_nEng <= KW_NMKAMFZKH))
    {
        if(zzyldmd==0)
        {
            zwavg = (sint8)(zwavg_int / MISFDET_NUMCYLENG_SC);
            zwavg_int = zwout;
            zwmedian[median_idx] = zwavg;
            median_idx++;
            if(median_idx >= N_MEDIAN)
            {
                median_idx = 0;
            }
            zwmedi = median_tsb(zwmedian);
            LowPassK_S8(&zwavglp_int,zwmedi,KW_FFZWKH);
            zwavglp = (sint8)(zwavglp_int / 256L);

#if (SY_DMDSEGV > 0)
            if( ( GETBIT_B(KW_CWKAMFZKH,7) && (zwavglp < (sint32)KW_ZWDIFFLATE)) ||
                (!GETBIT_B(KW_CWKAMFZKH,7) && ((sint32)(zwopt-zwavglp) > (sint32)KW_ZWDIFFLATE)) )
            {
                SET_B_zwlate;
                zwlate_delctr = KW_ZWLATEDEL;
            }
            else
            {
                if(zwlate_delctr > 0)
                {
                    zwlate_delctr--;
                }
                else
                {
                    CLR_B_zwlate;
                }
            }
#endif
        }
        else
        {
            zwavg_int += zwout;
        }
    }
    else
    {
        uint32 i;

        zwavglp = ZW_20DEG;
        zwavglp_int = (ZW_20DEG<<8);
        zwavg_int = 0;
#if (SY_DMDSEGV > 0)
        CLR_B_zwlate;
        zwlate_delctr = 0;
#endif
        for(i=0; i<N_MEDIAN; i++)
        {
            zwmedian[i] = ZW_20DEG;
        }
    }

/******************************************  segment time tsroh calculation *********************************************/

    /* calc. of DMDTSB synchro counter */
    if (tsbsyctr <= KW_TSBINVALID)
    {
        /* The 1000 factor makes the conversion from ms to us.                                   */
        /* TS_QUANTI_REFINEMENT_FACT makes the conversion us to the segment time quantification */

        tsroh_l  = (uint32)((real32)(KW_TSBSEGINI * dmdsegl_w * (TOOTH2ANGLE *TS_QUANTI_REFINEMENT_FACT * 1000ul))
                    / seglcnvf_f) / 360ul;

        tsbsyctr ++;
    }
    else
    {

    #if (SY_DMDSEGV > 0)
        /* change segment offset during catalyst heating */
        if(GETBIT_B(KW_CWKAMFZKH,0))
        {
            if( ( ( (GET_B_kh && GET_B_zwlate) || GET_B_llvfzgz) && (Epm_nEng <= KW_NMKAMFZKH)) || (GET_B_fofkhseg && GET_B_fofrun0) )
            {
                if(!GET_B_kamfzkh)
                {
                    /* Segment-Offset SLAVE 1/2 to 0°KW in °KW for catalyst heating */
                    seglcnvf_f = set_synchroseg_seglcnvf (KW_KAMFZKH, KW_DMDSEGLKH);
                    SET_B_kamfzkh;
                }
            }
            else
            {
                if(GET_B_kamfzkh)
                {
                    /* Segment-Offset SLAVE 1/2 to 0°KW in °KW */
                    seglcnvf_f = set_synchroseg_seglcnvf (KW_KAMFZ, KW_DMDSEGL);
                    CLR_B_kamfzkh;
                }
            }
        }
    #endif


        /* calc. of Dmd_phiAbs */
        temp_S16 = EpmSyn_phiInt - DmdSegOff2SynPhiInt;

        if (temp_S16 < 0)
        {
            temp_S16 += MAXINT16;     /* MAXINT16 is equal to +720 deg */
        }

        Dmd_phiAbs = temp_S16;

        /* calc. of B_tsbready */
        if( EpmHCrS_GetBufSegRaw(Dmd_phiAbs,DMDphiLen,&temp_S32) == 0)
        {
            SET_B_tsbready;
            tsroh_l = (uint32)(temp_S32/seglcnvf_f);
        }
        else
        {
            CLR_B_tsbready;
        }
    }

/************************  calc_zzyldmd bloc : calc. of actual cylinder matching DMD *******************************/

#if (ECUNUM_SY == 2)
    zzylloc++;
    if (zzylloc >= MISFDET_NUMCYLENG_SC)
    {
        zzylloc = 0;
    }
    zzyltmp = zzylloc;
#else
    zzyltmp = Epm_ctCyl;
#endif


#if (SY_DMDSEGV > 0)
    MisfDet_cylCor = (GET_B_kamfzkh ? KW_ZYLKORKH : KW_ZYLKOR);
#else
    MisfDet_cylCor = KW_ZYLKOR;
#endif

	zzyltmp = (sint8)(zzyltmp) - (sint8)(MisfDet_cylCor);

    while (zzyltmp < 0)
    {
        zzyltmp += (sint8)(MISFDET_NUMCYLENG_SC);
    }
    zzyldmd   = (uint8)zzyltmp;
}
#define STOP_SECTION_Task_rsyn
#include "pragma.h"

 /****************************************************************
 process: \*{text}*\
 purpose:
 input:
 output:
 ****************************************************************/

 #define START_SECTION_Task_rsyn
 #include "pragma.h"
static sint8 median_tsb (sint8 *input_arr)
 {
    uint32 i,j;
    sint8 swap;
    sint8 array[N_MEDIAN];
    sint8 *ptr;


    for (i=0; i<N_MEDIAN; i++)
    {
        array[i] = input_arr[i];
    }

    i = N_MEDIAN-1;
    while( i >= (N_MEDIAN/2))
    {
        ptr = array;
        j=i;
        while(j != 0)
        {
            if(ptr[0] > ptr[1])
            {
                swap   = ptr[0];
                ptr[0] = ptr[1];
                ptr[1] = swap;
            }
            ptr++;
            j--;
        }
        i--;
    }
    return( array[N_MEDIAN/2] );
 }
 #define STOP_SECTION_Task_rsyn
 #include "pragma.h"
 /*{processes...}*/
