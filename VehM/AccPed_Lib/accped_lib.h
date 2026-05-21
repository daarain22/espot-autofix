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

#ifndef _ACCPED_LIB_H
#define _ACCPED_LIB_H

#include "srvb.h"
#include "srvx.h"

/*
 *********************************************************************
 * Defines
 *********************************************************************
 */

#define GEARLEV_N          GBX_GEARLVR_N
#define GEARLEV_R          GBX_GEARLVR_R
#define GEARLEV_P          GBX_GEARLVR_P
#define GEARLEV_SPORT      GBX_GEARLVR_S
#define GEARLEV_TIPSLIT    GBX_GEARLVR_TIPP
#define GEARLEV_NEUT_PARK_REV 0x1C0


/* Total Number of Group Maps for AccPed_CalcSetOfMaps Function */
#define ACCPED_NUMMAPS          5          /* number of maps for manual gearbox with v/n interpolation */
#define ACCPED_NUMMAPS_VEL      2          /* number of maps for interpolation via velocity */
#define ACCPED_NUMMAPS_DYNLIM   3          /* number of maps for interpolation via Dynamic limitation  */
#define ACCPED_CURSELECT		1		   /* flag to indicate parameter selected as curve */
#define ACCPED_MAPSELECT		0		   /* flag to indicate parameter selected as map */


/* Driving Behaviour Variants represented by AccPed_numTrqVar_mp */
#define ACCPED_TRQVAR_MSNORMINV      0  /* Mastershift (Normal) but disabled by selection of Gear Lever */
#define ACCPED_TRQVAR_MSSPORTINV     1  /* Mastershift (Sport) but disabled by selection of Gear Lever */
#define ACCPED_TRQVAR_MSAWDINV       2  /* Mastershift (AWD) but disabled by selection of Gear Lever */
#define ACCPED_TRQVAR_MSAWDSPORTINV  3  /* Mastershift (AWD+SPORT) but disabled by selection of Gear Lever */
#define ACCPED_TRQVAR_MSNORM         4  /* Mastershift Normal Driving selected                    */
#define ACCPED_TRQVAR_MSSPORT        5  /* Mastershift Sport Driving selected                     */
#define ACCPED_TRQVAR_MSAWD          6  /* Mastershift AWD Driving selected                       */
#define ACCPED_TRQVAR_MSAWDSPORT     7  /* Mastershift AWD+SPORT Driving selected                 */
#define ACCPED_TRQVAR_CONORM         8  /* Conventional Normal Driving selected                   */
#define ACCPED_TRQVAR_COSPORT        9  /* Conventional Sport Driving selected                    */
#define ACCPED_TRQVAR_COAWD         10  /* Conventional AWD Driving selected                      */
#define ACCPED_TRQVAR_COAWDSPORT    11  /* Conventional AWD+SPORT Driving selected                */
#if(HEVTYP_SY   >   ZERO)
#define ACCPED_TRQVAR_CONORMEDRV    24  /* Conventional E-Drive + SPORT Driving selected          */
#define ACCPED_TRQVAR_COSPORTEDRV   25  /* Conventional E-Drive + AWD Driving selected            */
#define ACCPED_TRQVAR_MSEDRV        28  /* Mastership E-Drive + AWD Driving selected              */
#define ACCPED_TRQVAR_MSEDRVSPORT   29  /* Mastership E-Drive +AWD Driving selected               */
#endif

/* Active Driving Behaviour represented by AccPed_numTrqAct_mp */
#define ACCPED_TRQACT_ATCONORMAL     0  /* Automatic Transmission Conventional Mode Normal Behaviour */
#define ACCPED_TRQACT_ATCOSPORT      1  /* Automatic Transmission Conventional Mode Sport Behaviour */
#define ACCPED_TRQACT_ATCOAWD        2  /* Automatic Transmission Conventional Mode AWD Behaviour */
#define ACCPED_TRQACT_ATMSNORMAL     3  /* Automatic Transmission Mastershift Mode Normal Behaviour */
#define ACCPED_TRQACT_ATMSSPORT      4  /* Automatic Transmission Mastershift Mode Sport Behaviour */
#define ACCPED_TRQACT_MTCONORMAL     5  /* Manual Transmission Conventional Mode Behaviour */
#if(HEVTYP_SY   >   ZERO)
#define ACCPED_TRQACT_EDRV           6  /* Automatic Transmission Extended E-Drive Mode Behaviour */
#endif

/* Bit Positions representing the control parameters stored in AccPed_numTrqVar_mp                */
#define ACCPED_STSPORT_BP            0  /* Bit Position for Sport Active                          */
#define ACCPED_STAWD_BP              1  /* Bit Position for AWD Active                            */
#define ACCPED_STMS_BP               2  /* Bit Position for Mastershift Active                    */
#define ACCPED_STCO_BP               3  /* Bit Position for Mastershift Inactive                  */
#if(HEVTYP_SY   >   ZERO)
#define ACCPED_EXTDEDRV_BP           4  /* Bit Position for Extended E-Go is active               */
#endif
/*
 *********************************************************************
 * Type definition
 *********************************************************************
 */

    /**********************************************************************************************
    *
    *                   STRUCTURE DEFINES FOR GROUP MAP INTERPOLATION
    *
    **********************************************************************************************/


/* struct containing input-values,"z-parmsel" for 3-dimensional map "set of maps" but not the
   maps itself */
typedef struct
{
    uint8 flag;			/* flag to indicate whether z input to group of curves is curve or map */
    sint16 x;                   /* input X Value                                                  */
    sint16 y;                   /* input Y Value                                                  */
    sint16 z_x;                 /* input Z_x Value in case of curve or map                        */
    sint16 z_y;                 /* input Z_y Value in case of map 								  */							  
    const sint16 *z_parmsel;      /* Pointer to z-axis of selected parameter (curve or map)       */
    sint16 num_maps;            /* number of maps                                                 */


} MAP3D;


/* Structure to hold the selection of Map depending on the output from curve                      */
typedef struct
{
    /* The "lb" & "hb" positions are interchanged compared to  EDC16, since we have a Little Endian
       processor unlike EDC16 which was Big Endian                                                */
    uint8 lb;                   /* no. of map depending on start angle                            */
    uint8 hb;                   /* weighting of the two selected maps                             */
} byte_access;


/**************************************************************************************************/
/*                                                                                                */
/*                   STRUCTURE DEFINES FOR TORQUE TRANSITION SWITCH                               */
/*                                                                                                */
/**************************************************************************************************/

/* Structure for holding the values to be saved for Torque Transition Switch                      */
typedef struct
{
    sint16 facTrq;              /* Old value of Torque Factor                                     */
    sint16 rDemVal;             /* Intern stored value of Accelerator Pedal Ratio                 */
} TrqSwtState;

/* Structure to hold the parameters for Torque Transition Switch                                  */
typedef struct
{
    bool swtType;               /* Type of Torque Transition Switch                               */
    bool stRamp;                /* Status of Ramping Effect (0:Disabled 1:Enabled)                */
    uint32 dfacSlope;           /* Slope of the Ramp in Torque Transition Switch                  */
} TrqSwtParam;

/**************************************************************************************************/
/*                                 Function Prototypes                                            */
/**************************************************************************************************/
sint16 AccPed_trqTransSwt (sint16 trqN, sint16 trqF, bool swpos, sint16 rDem, TrqSwtState * state, TrqSwtParam const *const param, uint32 T0);
sint16 AccPed_CalcSetOfMaps (MAP3D map3d,sint16 const *const *const maps, byte_access * id);

#endif /* _ACCPED_LIB_H */
