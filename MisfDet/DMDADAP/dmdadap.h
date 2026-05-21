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

#ifndef DMDADAP_H_
#define DMDADAP_H_

/* Define-Constants                                                     */
/* ================                                                     */


#define ANZ_AVR03     15
#define C0300   -0.00090454654395069f,
#define C0301    0.00602596820018695f,
#define C0302    0.00947292551984009f,
#define C0303   -0.02383644972312325f,
#define C0304   -0.05753723453256340f,
#define C0305    0.04843383876189056f,
#define C0306    0.29838059107213866f,
#define C0307    0.43992981449116236f

#define ANZ_AVR04     19
#define C0400   -0.00261957673569942f,
#define C0401    0.00000000000000000f,
#define C0402    0.00789884717934846f,
#define C0403    0.01165369766752386f,
#define C0404   -0.01123338914297073f,
#define C0405   -0.04943273577807487f,
#define C0406   -0.03133122911005803f,
#define C0407    0.10064063125994231f,
#define C0408    0.28652692772390786f,
#define C0409    0.37579365387216096f

#define ANZ_AVR06     19
#define C0600    0.00199098171239449f,
#define C0601    0.00000000000000000f,
#define C0602   -0.00600343561948859f,
#define C0603   -0.01636610128936085f,
#define C0604   -0.02061211872319423f,
#define C0605    0.00000000000000000f,
#define C0606    0.05748959694539082f,
#define C0607    0.14133666515268370f,
#define C0608    0.21777177413150409f,
#define C0609    0.24878527538014111f

#define ANZ_AVR08     25
#define C0800    0.001494119215948559f,
#define C0801    0.000537810187328020f,
#define C0802   -0.001717834239290485f,
#define C0803   -0.006287672104916598f,
#define C0804   -0.012281833767918363f,
#define C0805   -0.015847595901210119f,
#define C0806   -0.010916255153135527f,
#define C0807    0.008150421123953465f,
#define C0808    0.043142692360514656f,
#define C0809    0.089659311012826884f,
#define C0810    0.137388933854130150f,
#define C0811    0.173328261303938410f,
#define C0812    0.186699284215661540f

#define ANZ_AVR10     25
#define C1000   -0.00124654901640205f,
#define C1001   -0.00246527067065962f,
#define C1002   -0.00450538615453184f,
#define C1003   -0.00676261734386252f,
#define C1004   -0.00724556615783691f,
#define C1005   -0.00299253938021292f,
#define C1006    0.00884721960950485f,
#define C1007    0.02964966231215702f,
#define C1008    0.05823968180360907f,
#define C1009    0.09062161776802215f,
#define C1010    0.12074926003552011f,
#define C1011    0.14215678821842781f,
#define C1012    0.14990739795252978f

#define ANZ_AVR12     29
#define C1200   -0.001287499809093055f,
#define C1201   -0.002072767884685790f,
#define C1202   -0.003333885165978787f,
#define C1203   -0.004826775846872896f,
#define C1204   -0.005704792038969448f,
#define C1205   -0.004612157402081138f,
#define C1206    0.000000000000000000f,
#define C1207    0.009406663320871818f,
#define C1208    0.024121938764720782f,
#define C1209    0.043544624351166801f,
#define C1210    0.065863299746713316f,
#define C1211    0.088280394669121964f,
#define C1212    0.107524255107928620f,
#define C1213    0.120531895088858180f,
#define C1214    0.125129614196599380f


#if (MISFDET_NUMCYLMAX_SC <= 3)
    #define ANZ_AVR_MAX     ANZ_AVR03
#elif (MISFDET_NUMCYLMAX_SC == 4)
    #define ANZ_AVR_MAX     ANZ_AVR04
#elif (MISFDET_NUMCYLMAX_SC <= 6)
    #define ANZ_AVR_MAX     ANZ_AVR06
#elif (MISFDET_NUMCYLMAX_SC <= 8)
    #define ANZ_AVR_MAX     ANZ_AVR08
#elif (MISFDET_NUMCYLMAX_SC <= 10)
        #define ANZ_AVR_MAX     ANZ_AVR10
#elif (MISFDET_NUMCYLMAX_SC <= 12)
        #define ANZ_AVR_MAX     ANZ_AVR12
#endif      /* MISFDET_NUMCYLMAX_SC */

#if (NUMCYLCAL_SY == 0)
    #define ANZ_AVR			ANZ_AVR_MAX
    #if (MISFDET_NUMCYLMAX_SC <= 3)
        #define C00		C0300
        #define C01 	C0301   
        #define C02		C0302   
        #define C03		C0303   
        #define C04		C0304   
        #define C05		C0305   
        #define C06		C0306   
        #define C07		C0307   
        #define C08		
        #define C09		
        #define C10		
        #define C11		
        #define C12		
        #define C13		
        #define C14		
    #elif (MISFDET_NUMCYLMAX_SC == 4)
        #define C00		C0400  
        #define C01 	C0401  
        #define C02		C0402  
        #define C03		C0403  
        #define C04		C0404  
        #define C05		C0405  
        #define C06		C0406  
        #define C07		C0407  
        #define C08		C0408  
        #define C09		C0409  
        #define C10		
        #define C11		
        #define C12		
        #define C13		
        #define C14		
    #elif (MISFDET_NUMCYLMAX_SC <= 6)
        #define C00		C0600  
        #define C01 	C0601  
        #define C02		C0602  
        #define C03		C0603  
        #define C04		C0604  
        #define C05		C0605  
        #define C06		C0606  
        #define C07		C0607  
        #define C08		C0608  
        #define C09		C0609  
        #define C10		
        #define C11		
        #define C12		
        #define C13		
        #define C14		
    #elif (MISFDET_NUMCYLMAX_SC <= 8)
        #define C00		C0800   
        #define C01 	C0801   
        #define C02		C0802   
        #define C03		C0803   
        #define C04		C0804   
        #define C05		C0805   
        #define C06		C0806   
        #define C07		C0807   
        #define C08		C0808   
        #define C09		C0809   
        #define C10		C0810   
        #define C11		C0811   
        #define C12		C0812   
        #define C13		
        #define C14		
    #elif  (MISFDET_NUMCYLMAX_SC <= 10)
        #define C00		C1000   
        #define C01 	C1001   
        #define C02		C1002   
        #define C03		C1003   
        #define C04		C1004   
        #define C05		C1005   
        #define C06		C1006   
        #define C07		C1007   
        #define C08		C1008   
        #define C09		C1009   
        #define C10		C1010   
        #define C11		C1011   
        #define C12		C1012   
        #define C13		
        #define C14		
    #elif (MISFDET_NUMCYLMAX_SC <= 12)
        #define C00		C1200   
        #define C01 	C1201   
        #define C02		C1202   
        #define C03		C1203   
        #define C04		C1204   
        #define C05		C1205   
        #define C06		C1206   
        #define C07		C1207   
        #define C08		C1208   
        #define C09		C1209   
        #define C10		C1210   
        #define C11		C1211   
        #define C12     C1212   
        #define C13		C1213   
        #define C14		C1214   
    #endif      /* MISFDET_NUMCYLMAX_SC */
    #if (ANZ_AVR > 29)
        #error >>>> Filter size too big!
    #endif
#else		/* NUMCYLCAL_SY == 0 */
    #define ANZ_AVR     ((uint8)anz_avr)
#endif		/* NUMCYLCAL_SY == 0 */

/* Local Module RAM-Definitions (attribute static)                      */
/* ===============================================                      */

/* Definition of variables only local to this module. That is, not to   */
/* be exported to other modules and not relevant for calibration.       */

#if (NUMCYLCAL_SY == 0)

static const real32 filt_coeff[] = {C00 C01 C02 C03 C04 C05 C06 C07 C08 C09 C10 C11 C12 C13 C14};

#else		/* NUMCYLCAL_SY == 0 */

static const real32 filt_coeff03[(ANZ_AVR03+1)/2] = {C0300 C0301 C0302 C0303 C0304 C0305 C0306 C0307};
    #if (MISFDET_NUMCYLMAX_SC > 3)
static const real32 filt_coeff04[(ANZ_AVR04+1)/2] = {C0400 C0401 C0402 C0403 C0404 C0405 C0406 C0407 C0408 C0409};
    #endif
    #if (MISFDET_NUMCYLMAX_SC > 4)
static const real32 filt_coeff06[(ANZ_AVR06+1)/2] = {C0600 C0601 C0602 C0603 C0604 C0605 C0606 C0607 C0608 C0609};
    #endif
    #if (MISFDET_NUMCYLMAX_SC > 6)
static const real32 filt_coeff08[(ANZ_AVR08+1)/2] = {C0800 C0801 C0802 C0803 C0804 C0805 C0806 C0807 C0808 C0809 C0810 C0811 C0812};
    #endif
    #if (MISFDET_NUMCYLMAX_SC > 8)
static const real32 filt_coeff10[(ANZ_AVR10+1)/2] = {C1000 C1001 C1002 C1003 C1004 C1005 C1006 C1007 C1008 C1009 C1010 C1011 C1012};
    #endif
    #if (MISFDET_NUMCYLMAX_SC > 10)
static const real32 filt_coeff12[(ANZ_AVR12+1)/2] = {C1200 C1201 C1202 C1203 C1204 C1205 C1206 C1207 C1208 C1209 C1210 C1211 C1212 C1213 C1214};
    #endif
static const real32 *filt_coeff_arr[]={filt_coeff03
    #if (MISFDET_NUMCYLMAX_SC > 1)
                            , filt_coeff03
    #endif
    #if (MISFDET_NUMCYLMAX_SC > 2)
                            , filt_coeff03
    #endif
    #if (MISFDET_NUMCYLMAX_SC > 3)								
                            , filt_coeff04
    #endif
    #if (MISFDET_NUMCYLMAX_SC > 4)
                            , filt_coeff06
    #endif
    #if (MISFDET_NUMCYLMAX_SC > 5)
                            , filt_coeff06
    #endif
    #if (MISFDET_NUMCYLMAX_SC > 6)
                            , filt_coeff08
    #endif
    #if (MISFDET_NUMCYLMAX_SC > 7)
                            , filt_coeff08
    #endif
    #if (MISFDET_NUMCYLMAX_SC > 8)
                            , filt_coeff10
    #endif
    #if (MISFDET_NUMCYLMAX_SC > 9)
                            , filt_coeff10
    #endif
    #if (MISFDET_NUMCYLMAX_SC > 10)
                            , filt_coeff12
    #endif
    #if (MISFDET_NUMCYLMAX_SC > 11)
                            , filt_coeff12
    #endif
                            };
static const real32 *filt_coeff;
static const uint8 anz_avr_arr[] = {ANZ_AVR03
    #if (MISFDET_NUMCYLMAX_SC > 1)
                            , ANZ_AVR03
    #endif
    #if (MISFDET_NUMCYLMAX_SC > 2)
                            , ANZ_AVR03
    #endif
    #if (MISFDET_NUMCYLMAX_SC > 3)								
                            , ANZ_AVR04
    #endif
    #if (MISFDET_NUMCYLMAX_SC > 4)
                            , ANZ_AVR06
    #endif
    #if (MISFDET_NUMCYLMAX_SC > 5)
                            , ANZ_AVR06
    #endif
    #if (MISFDET_NUMCYLMAX_SC > 6)
                            , ANZ_AVR08
    #endif
    #if (MISFDET_NUMCYLMAX_SC > 7)
                            , ANZ_AVR08
    #endif
    #if (MISFDET_NUMCYLMAX_SC > 8)
                            , ANZ_AVR10
    #endif
    #if (MISFDET_NUMCYLMAX_SC > 9)
                            , ANZ_AVR10
    #endif
    #if (MISFDET_NUMCYLMAX_SC > 10)
                            , ANZ_AVR12
    #endif
    #if (MISFDET_NUMCYLMAX_SC > 11)
                            , ANZ_AVR12
    #endif
                            };
#endif		/* NUMCYLCAL_SY == 0 */
#endif /* DMDADAP_H_ */
