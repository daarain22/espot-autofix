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
#ifndef _EPMCAS_SEG_PUB_H                                    /* protect multiple includes             */
#define _EPMCAS_SEG_PUB_H




/*
 ***************************************************************************************************
 * defines
 ***************************************************************************************************
 */
#define EPMCAS_STAGINVALID  0
#define EPMCAS_STAGFROZEN 1
#define EPMCAS_STAGLIMITED 2
#define EPMCAS_STAGVALID 3


/*
 ***************************************************************************************************
 * type defs and enums
 ***************************************************************************************************
 */
//order of the variables should not be changed, it is adapted to ASCET model of camshaft control 
typedef struct
{
    sint16 agPhaDeAdpnToRefAdpn; //angle between ref adaptation and current adaptation
    sint16 agPhaShiftRel; //shift angle of the camshaft
    uint8  stAgPhaShift;  //status of the calculation of shift angle 
	EpmCaS_stAdap_t  stPhaAdpn;  //adaptation status copy for the camshaft
	EpmCaS_stAdap_t  stPhaRefAdpn; //reference adaptation status for the camshaft
	sint32 tiDifAgPhaLstEdge; //time [us] from the last equidistant edge to the calculation
	sint32 tiDifAgPhaLstTwoEdges; //time [us] between two last equidistant edges
} EpmCaS_Ifc_t;


typedef struct
{
    sint16 agPhaDeAdpnToRefAdpn;	  //angle between ref adaptation and current adaptation
    sint16* agPhaShift;			      //cam-shaft shift angle at the moment of cam-shaft edge
	sint16* agPhaEdge;				  //measured absolute cam-shaft edge position (angle) stored in cam-shaft buffer
    uint8* stAgPhaShift;              //cam-shaft shift state at the moment of the cam-shaft edge
    EpmCaS_stAdap_t stPhaAdpn;   //cam-shaft adaptation status
    EpmCaS_stAdap_t stPhaRefAdpn;//cam-shaft reference adaptation status
	sint32* tiEdge;                   //time stamp of the cam-shaft edge 
    sint32 tiSrvExeToLstEdge;          //time [us] between service execution and last edge (can be every or just equidistant edge)
} EpmCaS_IfcExtd_t;
 typedef struct
{
    sint16 agPhaDeAdpnToRefAdpn;        // angle between ref adaptation and current adaptation
    sint16 agPhaShift_a[4];               // array of cam-shaft shift angles at the moment of cam-shaft edges
    sint16 agPhaEdge_a[4];                // array of cam-shaft edge-angles
    uint8 stAgPhaShift_a[4];              // array of cam-shaft shift states at the moment of the cam-shaft edges
    EpmCaS_stAdap_t stPhaAdpn;     // cam-shaft adaptation status
    EpmCaS_stAdap_t stPhaRefAdpn;  // cam-shaft reference adaptation status
    sint32 tiEdge_a[4];                   // array of time stamps of the cam-shaft edges 
    sint32 tiSrvExeToLstEdge;           //time [us] between service execution and last edge (can be every or just equidistant edge)
} EpmCaS_IfcExtd4_t;
/*
 ***************************************************************************************************
 * Prototypes
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__epm__NormalSpeed__START
extern void EpmCaS_SnsrDeActvn_Proc_Ini(void);
extern void EpmCaS_Seg_Proc_IniEnd(void);
extern void EpmCaS_Seg_10ms_Proc(void);
extern void EpmCaS_getPos(enum EpmHCaS_numCaS_t numCaS, EpmCaS_Ifc_t* CaSPos);
__PRAGMA_USE__CODE__epm__NormalSpeed__END

__PRAGMA_USE__CODE__epm__HighSpeed__START
extern void EpmCaS_Seg_Proc_SyncIni(void);
void EpmCaS_GetPosExtd(enum EpmHCaS_numCaS_t numCaS, EpmCaS_IfcExtd_t* PhaShiftData, uint8 numEdges, bool stEquidEdge);
void EpmCaS_GetPosExtd4(enum EpmHCaS_numCaS_t numCaS, EpmCaS_IfcExtd4_t* PhaShiftData, bool stEquidEdge);
__PRAGMA_USE__CODE__epm__HighSpeed__END

__PRAGMA_USE__CODE__epm__LowSpeed__START
extern void EpmCaS_SegTempCor_Proc_1000ms(void);
__PRAGMA_USE__CODE__epm__LowSpeed__END

extern uint16 EpmCaS_numPriCamShft;
#endif
