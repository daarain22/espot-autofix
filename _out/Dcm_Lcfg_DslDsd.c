/*
********************************************************************************************************************** 
*
* COPYRIGHT RESERVED, 2016 Robert Bosch GmbH. All rights reserved.
* The reproduction, distribution and utilization of this document as well as the communication of its contents to
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
* All rights reserved in the event of the grant of a patent, utility model or design.
*
********************************************************************************************************************** 
*/

#include "Dcm.h"
#include "DcmCore_DslDsd_Inf.h"




/* Variables to store the Array of signals for different Data Types */
#define DCM_START_SEC_VAR_CLEARED_8 /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
VAR (uint8,   DCM_VAR) Dcm_DspArraySignal_au8 [1];
VAR (sint8,   DCM_VAR) Dcm_DspArraySignal_as8 [1];
#define DCM_STOP_SEC_VAR_CLEARED_8 /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#define DCM_START_SEC_VAR_CLEARED_16 /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
VAR (uint16,  DCM_VAR) Dcm_DspArraySignal_au16[1];
VAR (sint16,  DCM_VAR) Dcm_DspArraySignal_as16[1];
#define DCM_STOP_SEC_VAR_CLEARED_16 /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#define DCM_START_SEC_VAR_CLEARED_32 /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
VAR (uint32,  DCM_VAR) Dcm_DspArraySignal_au32[1];
VAR (sint32,  DCM_VAR) Dcm_DspArraySignal_as32[1];
#define DCM_STOP_SEC_VAR_CLEARED_32 /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"



#define DCM_START_SEC_CONST_8 /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
/* This array of structure gives info about received rxpduid belongs to which CONNECTION                        */
/* In Dcm_providRxbuffer() function DCM will get the Rx pduid.Now this rxpduid act as index,                    */
/* go to this array get the info of this rxpduid belongs to which connection                                    */
/* First physical rx pduids CONNECTION info is configured and then functional ids CONNECTION info is configured.*/
/* One index is generated in dcm_Lcfg.h file (DCM_INDEX_FUNC_RX_PDUID). If rxpduid is less than this index      */
/* means this request is physical request.*/
static CONST(uint8, DCM_CONST) Dcm_Dsld_rx_table_acu8[DCM_CFG_NUM_RX_PDUID]={


0x0, /*Rxpduid 0 belonging to the connection DcmDslConnection_UdsOnCan_ExtdAdr_0xF1*/
0x1, /*Rxpduid 1 belonging to the connection DcmDslConnection_UdsOnCan_ExtdAdr_0xF4*/
0x2, /*Rxpduid 2 belonging to the connection DcmDslConnection_UdsOnCan*/
0x0, /*Rxpduid 3 belonging to the connection DcmDslConnection_UdsOnCan_ExtdAdr_0xF1*/
0x1, /*Rxpduid 4 belonging to the connection DcmDslConnection_UdsOnCan_ExtdAdr_0xF4*/
0x2, /*Rxpduid 5 belonging to the connection DcmDslConnection_UdsOnCan*/
0x3, /*Rxpduid 6 belonging to the connection DcmDslConnection_0*/


};
#define DCM_STOP_SEC_CONST_8 /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"

#define DCM_START_SEC_CONST_8 /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
static CONST(PduIdType, DCM_CONST) Dcm_DsldTxTable_cast[DCM_NUM_TX_PDUID] =
{

	PduRConf_PduRSrcPdu_UDS_ON_CAN_Dcm2PduR_Tx_ExtdAdr_0xF1_Src,
	PduRConf_PduRSrcPdu_UDS_ON_CAN_Dcm2PduR_Tx_ExtdAdr_0xF4_Src,
	PduRConf_PduRSrcPdu_UDS_ON_CAN_Dcm2PduR_Tx_Src,
	PduRConf_PduRSrcPdu_OBD_ON_CAN_Dcm2PduR_Tx_Src,
	PduRConf_PduRSrcPdu_UDS_ON_CAN_RDPI_Dcm2PduR_Tx_Src

};
#define DCM_STOP_SEC_CONST_8 /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#define DCM_START_SEC_VAR_CLEARED_8 /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
/* Generation of Diagnosis Buffers for Rx/Tx, one single buffer */
static VAR(uint8, DCM_VAR) Dcm_DsldDiagBuffer_au8[4095+2];
/* Additional Buffers for ROE and RDPI - Type 2 - Start */
static VAR(uint8, DCM_VAR) Dcm_Dsld_buffer_UDS_ON_CAN_RDPI_Dcm2PduR_Tx_au8[8];      /*RDPI TYPE2 buffer for messages over CAN*/
/* Additional Buffers for ROE and RDPI - Type 2 - End */
#define DCM_STOP_SEC_VAR_CLEARED_8 /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"

#define DCM_START_SEC_VAR_INIT_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
VAR(Dcm_RdpiTxInfo_type, DCM_VAR) Dcm_Dsld_RDPIType2tx_table[1] =
{
		{PduRConf_PduRSrcPdu_UDS_ON_CAN_RDPI_Dcm2PduR_Tx_Src,&Dcm_Dsld_buffer_UDS_ON_CAN_RDPI_Dcm2PduR_Tx_au8[0],FALSE,(uint8)DCM_CFG_RDPITYPE2FREETXPDUCOUNTER}
};
#define DCM_STOP_SEC_VAR_INIT_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"

#define DCM_START_SEC_CONST_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
/* Connection number acts as the index to get the channel and TxPdu information for a particular connetion */
/* Each connection will be associated with single TxPduId                                           */
static CONST(Dcm_Dsld_connType, DCM_CONST) Dcm_DsldConnTable_cast[DCM_CFG_NUM_CONN]=
{
				    {0x0,PduRConf_PduRSrcPdu_UDS_ON_CAN_Dcm2PduR_Tx_ExtdAdr_0xF1_Src,PduRConf_PduRSrcPdu_UDS_ON_CAN_Dcm2PduR_Tx_ExtdAdr_0xF1_Src,0xFF,0xF1,0x0}
,
				    {0x0,PduRConf_PduRSrcPdu_UDS_ON_CAN_Dcm2PduR_Tx_ExtdAdr_0xF4_Src,PduRConf_PduRSrcPdu_UDS_ON_CAN_Dcm2PduR_Tx_ExtdAdr_0xF4_Src,0xFF,0xF4,0x0}
,
			 	    {0x0,PduRConf_PduRSrcPdu_UDS_ON_CAN_Dcm2PduR_Tx_Src,0xFF,0xFF,0x0,0x0}
,
			 	    {0x1,PduRConf_PduRSrcPdu_OBD_ON_CAN_Dcm2PduR_Tx_Src,0xFF,0xFF,0x0,0x0}
};
#define DCM_STOP_SEC_CONST_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"

#define DCM_START_SEC_VAR_INIT_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
/* Array for storing ComM channels configured in DCM  and their states*/
VAR(Dcm_Dsld_ComMChannel, DCM_VAR) Dcm_active_commode_e[DCM_NUM_COMM_CHANNEL]=
{

{ComMConf_ComMChannel_ComMChannel_PT_CAN,DCM_DSLD_NO_COM_MODE,DCM_CAN}

};
#define DCM_STOP_SEC_VAR_INIT_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"

#define DCM_START_SEC_CONST_8 /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
/* Const Array for storing ComM channels configured in DCM.The same will be used for initialising  Dcm_active_commode_e[]*/
CONST(uint8, DCM_CONST) Dcm_Dsld_ComMChannelId_acu8[DCM_NUM_COMM_CHANNEL]={
ComMConf_ComMChannel_ComMChannel_PT_CAN,
};
#define DCM_STOP_SEC_CONST_8 /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"

#define DCM_START_SEC_CONST_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
/* Structure for ROE Protocols                                         */
static CONST(Dcm_RoeRdpiInfo_type,DCM_CONST) Dcm_DsldRoeRdpiInfo_cast[] =
{
			{
					    &Dcm_DsldDiagBuffer_au8[0],               /* ROE Tx buffer address                   */
					    4095,             /* Size of buffer                                */
						1,               							/* Service Table ID */
						DCM_PRV_DSLD_TYPE1              					 /* Type of ROE */
		 	}
	,
			{
					    NULL_PTR,               /* RDPI Tx buffer address                   */
					    0x8,               /* Size of buffer  RDPI Type2 over CAN                              */
						0xFF,               /* Service Table ID */
						DCM_PRV_DSLD_TYPE2               /* Type of RDPI */
		 	}

};
#define DCM_STOP_SEC_CONST_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"

#define DCM_START_SEC_CONST_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"

/* configuration of protocol table */
static CONST(Dcm_Dsld_protocol_tableType, DCM_CONST) Dcm_DsldProtocol_cast[]=
{
    {
	  &Dcm_DsldDiagBuffer_au8[0],     /* Tx buffer address */
	  &Dcm_DsldDiagBuffer_au8[0],     /* Rx buffer address */
	  &Dcm_DsldRoeRdpiInfo_cast[0],			/* ROE  protocol structure reference */
	  &Dcm_DsldRoeRdpiInfo_cast[1],			/*  RDPI protocol structure reference */
	  4095,							/* Tx buffer size          */
	  4095,                         /* Rx buffer size          */

	  10000u,   /* P2 server time adjust*/
	  10000u,   /* P2 star server time adjust*/
	  DCM_UDS_ON_CAN,               /* Protocol id             */
	  0,                            /* Id of Sid table         */
	  1,                    /* Preemption Level      */

  	  1,  	       /* Index to the Temporary Pdu Info Structure */
#if (DCM_CFG_POSTBUILD_SUPPORT != DCM_CFG_OFF)
	  ((DCM_CFG_CONFIGSET1)|(DCM_CFG_CONFIGSET2)|(DCM_CFG_CONFIGSET3)|(DCM_CFG_CONFIGSET4)|
	   (DCM_CFG_CONFIGSET5)|(DCM_CFG_CONFIGSET6)|(DCM_CFG_CONFIGSET7)|(DCM_CFG_CONFIGSET8)), /* Configuration mask which indicates the availability of protocol in different configsets*/
#endif
	  FALSE,			/* Silently ignore new request on this protocol if received and rejected during pre-emption assertion */
	  TRUE              /* WaitPend sent on transit to Boot */

   },

    {
	  &Dcm_DsldDiagBuffer_au8[0],     /* Tx buffer address */
	  &Dcm_DsldDiagBuffer_au8[0],     /* Rx buffer address */
	  NULL_PTR,							/* ROE  protocol structure reference */
	  NULL_PTR,							/*  RDPI protocol structure reference */
	  4095,							/* Tx buffer size          */
	  4095,                         /* Rx buffer size          */

	  10000u,   /* P2 server time adjust*/
	  10000u,   /* P2 star server time adjust*/
	  DCM_OBD_ON_CAN,               /* Protocol id             */
	  0,                            /* Id of Sid table         */
	  0,                    /* Preemption Level      */

  	  0,  	       /* Index to the Temporary Pdu Info Structure */
#if (DCM_CFG_POSTBUILD_SUPPORT != DCM_CFG_OFF)
	  ((DCM_CFG_CONFIGSET1)|(DCM_CFG_CONFIGSET2)|(DCM_CFG_CONFIGSET3)|(DCM_CFG_CONFIGSET4)|
	   (DCM_CFG_CONFIGSET5)|(DCM_CFG_CONFIGSET6)|(DCM_CFG_CONFIGSET7)|(DCM_CFG_CONFIGSET8)), /* Configuration mask which indicates the availability of protocol in different configsets*/
#endif
	  FALSE,			/* Silently ignore new request on this protocol if received and rejected during pre-emption assertion */
	  TRUE              /* WaitPend sent on transit to Boot */

   }

};

#define DCM_STOP_SEC_CONST_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"

#define DCM_START_SEC_CONST_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"



/* Subservice of SID 0x3E of Service table DcmDsdServiceTable_Uds*/
static CONST(Dcm_Dsld_SubServiceType, DCM_CONST) Dcm_SrvTab0_SubSrv0_acs[]=
{

	{

	  0x5uL,                        			/* Allowed sessions for the subservice  */	  
      0xffffffffuL,           		    						/* Allowed in all security levels */
      0x0,                						/* Subservice Identifier */
	  NULL_PTR                      /* No User specific mode rule function configured */
    }
};

/* Subservice of SID 0x19 of Service table DcmDsdServiceTable_Uds*/
static CONST(Dcm_Dsld_SubServiceType, DCM_CONST) Dcm_SrvTab0_SubSrv1_acs[]=
{

	{

	  0x4uL,                        			/* Allowed sessions for the subservice  */	  
      0xffffffffuL,           		    						/* Allowed in all security levels */
      0x1,                						/* Subservice Identifier */
	  NULL_PTR                      /* No User specific mode rule function configured */
    }
,

	{
	  0xffffffffuL,                 			/* Allowed in all sessions */
	  
      0xffffffffuL,           		    						/* Allowed in all security levels */
      0x2,                						/* Subservice Identifier */
	  NULL_PTR                      /* No User specific mode rule function configured */
    }
,

	{

	  0x4uL,                        			/* Allowed sessions for the subservice  */	  
	  0x2uL,                        		/* Allowed security levels for the subservice  */

      0x3,                						/* Subservice Identifier */
	  NULL_PTR                      /* No User specific mode rule function configured */
    }
,

	{

	  0x2uL,                        			/* Allowed sessions for the subservice  */	  
      0xffffffffuL,           		    						/* Allowed in all security levels */
      0x4,                						/* Subservice Identifier */
	  NULL_PTR                      /* No User specific mode rule function configured */
    }
,

	{
	  0xffffffffuL,                 			/* Allowed in all sessions */
	  
      0xffffffffuL,           		    						/* Allowed in all security levels */
      0x6,                						/* Subservice Identifier */
	  NULL_PTR                      /* No User specific mode rule function configured */
    }
,

	{
	  0xffffffffuL,                 			/* Allowed in all sessions */
	  
      0xffffffffuL,           		    						/* Allowed in all security levels */
      0x7,                						/* Subservice Identifier */
	  NULL_PTR                      /* No User specific mode rule function configured */
    }
,

	{
	  0xffffffffuL,                 			/* Allowed in all sessions */
	  
      0xffffffffuL,           		    						/* Allowed in all security levels */
      0x8,                						/* Subservice Identifier */
	  NULL_PTR                      /* No User specific mode rule function configured */
    }
,

	{
	  0xffffffffuL,                 			/* Allowed in all sessions */
	  
      0xffffffffuL,           		    						/* Allowed in all security levels */
      0x9,                						/* Subservice Identifier */
	  NULL_PTR                      /* No User specific mode rule function configured */
    }
,

	{
	  0xffffffffuL,                 			/* Allowed in all sessions */
	  
      0xffffffffuL,           		    						/* Allowed in all security levels */
      0xA,                						/* Subservice Identifier */
	  NULL_PTR                      /* No User specific mode rule function configured */
    }
,

	{
	  0xffffffffuL,                 			/* Allowed in all sessions */
	  
      0xffffffffuL,           		    						/* Allowed in all security levels */
      0x11,                						/* Subservice Identifier */
	  NULL_PTR                      /* No User specific mode rule function configured */
    }
,

	{
	  0xffffffffuL,                 			/* Allowed in all sessions */
	  
      0xffffffffuL,           		    						/* Allowed in all security levels */
      0x12,                						/* Subservice Identifier */
	  NULL_PTR                      /* No User specific mode rule function configured */
    }
,

	{
	  0xffffffffuL,                 			/* Allowed in all sessions */
	  
      0xffffffffuL,           		    						/* Allowed in all security levels */
      0x13,                						/* Subservice Identifier */
	  NULL_PTR                      /* No User specific mode rule function configured */
    }
,

	{
	  0xffffffffuL,                 			/* Allowed in all sessions */
	  
      0xffffffffuL,           		    						/* Allowed in all security levels */
      0x14,                						/* Subservice Identifier */
	  NULL_PTR                      /* No User specific mode rule function configured */
    }
,

	{
	  0xffffffffuL,                 			/* Allowed in all sessions */
	  
      0xffffffffuL,           		    						/* Allowed in all security levels */
      0x15,                						/* Subservice Identifier */
	  NULL_PTR                      /* No User specific mode rule function configured */
    }
};

/* Subservice of SID 0x85 of Service table DcmDsdServiceTable_Uds*/
static CONST(Dcm_Dsld_SubServiceType, DCM_CONST) Dcm_SrvTab0_SubSrv3_acs[]=
{

	{
	  0xffffffffuL,                 			/* Allowed in all sessions */
	  
      0xffffffffuL,           		    						/* Allowed in all security levels */
      0x1,                						/* Subservice Identifier */
	  NULL_PTR                      /* No User specific mode rule function configured */
    }
,

	{
	  0xffffffffuL,                 			/* Allowed in all sessions */
	  
      0xffffffffuL,           		    						/* Allowed in all security levels */
      0x2,                						/* Subservice Identifier */
	  NULL_PTR                      /* No User specific mode rule function configured */
    }
};

/* Subservice of SID 0x10 of Service table DcmDsdServiceTable_Uds*/
static CONST(Dcm_Dsld_SubServiceType, DCM_CONST) Dcm_SrvTab0_SubSrv7_acs[]=
{

	{

	  0x7uL,                        			/* Allowed sessions for the subservice  */	  
      0xffffffffuL,           		    						/* Allowed in all security levels */
      0x1,                						/* Subservice Identifier */
	  NULL_PTR                      /* No User specific mode rule function configured */
    }
,

	{

	  0x7uL,                        			/* Allowed sessions for the subservice  */	  
      0xffffffffuL,           		    						/* Allowed in all security levels */
      0x2,                						/* Subservice Identifier */
	  NULL_PTR                      /* No User specific mode rule function configured */
    }
,

	{

	  0x7uL,                        			/* Allowed sessions for the subservice  */	  
      0xffffffffuL,           		    						/* Allowed in all security levels */
      0x3,                						/* Subservice Identifier */
	  NULL_PTR                      /* No User specific mode rule function configured */
    }
};

/* Subservice of SID 0x27 of Service table DcmDsdServiceTable_Uds*/
static CONST(Dcm_Dsld_SubServiceType, DCM_CONST) Dcm_SrvTab0_SubSrv8_acs[]=
{

	{

	  0x4uL,                        			/* Allowed sessions for the subservice  */	  
      0xffffffffuL,           		    						/* Allowed in all security levels */
      0x1,                						/* Subservice Identifier */
	  NULL_PTR                      /* No User specific mode rule function configured */
    }
,

	{

	  0x4uL,                        			/* Allowed sessions for the subservice  */	  
      0xffffffffuL,           		    						/* Allowed in all security levels */
      0x2,                						/* Subservice Identifier */
	  NULL_PTR                      /* No User specific mode rule function configured */
    }
};

/* Subservice of SID 0x2C of Service table DcmDsdServiceTable_Uds*/
static CONST(Dcm_Dsld_SubServiceType, DCM_CONST) Dcm_SrvTab0_SubSrv13_acs[]=
{

	{

	  0x1uL,                        			/* Allowed sessions for the subservice  */	  
      0xffffffffuL,           		    						/* Allowed in all security levels */
      0x1,                						/* Subservice Identifier */
	  NULL_PTR                      /* No User specific mode rule function configured */
    }
,

	{

	  0x1uL,                        			/* Allowed sessions for the subservice  */	  
      0xffffffffuL,           		    						/* Allowed in all security levels */
      0x2,                						/* Subservice Identifier */
	  NULL_PTR                      /* No User specific mode rule function configured */
    }
,

	{

	  0x1uL,                        			/* Allowed sessions for the subservice  */	  
      0xffffffffuL,           		    						/* Allowed in all security levels */
      0x3,                						/* Subservice Identifier */
	  NULL_PTR                      /* No User specific mode rule function configured */
    }
};

/* Subservice of SID 0x28 of Service table DcmDsdServiceTable_Uds*/
static CONST(Dcm_Dsld_SubServiceType, DCM_CONST) Dcm_SrvTab0_SubSrv14_acs[]=
{

	{

	  0x4uL,                        			/* Allowed sessions for the subservice  */	  
      0xffffffffuL,           		    						/* Allowed in all security levels */
      0x0,                						/* Subservice Identifier */
	  NULL_PTR                      /* No User specific mode rule function configured */
    }
,

	{

	  0x4uL,                        			/* Allowed sessions for the subservice  */	  
      0xffffffffuL,           		    						/* Allowed in all security levels */
      0x1,                						/* Subservice Identifier */
	  NULL_PTR                      /* No User specific mode rule function configured */
    }
,

	{

	  0x4uL,                        			/* Allowed sessions for the subservice  */	  
      0xffffffffuL,           		    						/* Allowed in all security levels */
      0x2,                						/* Subservice Identifier */
	  NULL_PTR                      /* No User specific mode rule function configured */
    }
,

	{

	  0x4uL,                        			/* Allowed sessions for the subservice  */	  
      0xffffffffuL,           		    						/* Allowed in all security levels */
      0x3,                						/* Subservice Identifier */
	  NULL_PTR                      /* No User specific mode rule function configured */
    }
};

/* Subservice of SID 0x11 of Service table DcmDsdServiceTable_Uds*/
static CONST(Dcm_Dsld_SubServiceType, DCM_CONST) Dcm_SrvTab0_SubSrv15_acs[]=
{

	{
	  0xffffffffuL,                 			/* Allowed in all sessions */
	  
      0xffffffffuL,           		    						/* Allowed in all security levels */
      0x1,                						/* Subservice Identifier */
	  NULL_PTR                      /* No User specific mode rule function configured */
    }
,

	{
	  0xffffffffuL,                 			/* Allowed in all sessions */
	  
      0xffffffffuL,           		    						/* Allowed in all security levels */
      0x2,                						/* Subservice Identifier */
	  NULL_PTR                      /* No User specific mode rule function configured */
    }
,

	{
	  0xffffffffuL,                 			/* Allowed in all sessions */
	  
      0xffffffffuL,           		    						/* Allowed in all security levels */
      0x60,                						/* Subservice Identifier */
	  NULL_PTR                      /* No User specific mode rule function configured */
    }
};


/* Subservice of SID 0x19 of Service table DcmDsdServiceTable_ROE*/
static CONST(Dcm_Dsld_SubServiceType, DCM_CONST) Dcm_SrvTab1_SubSrv1_acs[]=
{

	{
	  0xffffffffuL,                 			/* Allowed in all sessions */
	  
      0xffffffffuL,           		    						/* Allowed in all security levels */
      0x1,                						/* Subservice Identifier */
	  NULL_PTR                      /* No User specific mode rule function configured */
    }
,

	{
	  0xffffffffuL,                 			/* Allowed in all sessions */
	  
      0xffffffffuL,           		    						/* Allowed in all security levels */
      0x2,                						/* Subservice Identifier */
	  NULL_PTR                      /* No User specific mode rule function configured */
    }
,

	{
	  0xffffffffuL,                 			/* Allowed in all sessions */
	  
      0xffffffffuL,           		    						/* Allowed in all security levels */
      0x3,                						/* Subservice Identifier */
	  NULL_PTR                      /* No User specific mode rule function configured */
    }
,

	{
	  0xffffffffuL,                 			/* Allowed in all sessions */
	  
      0xffffffffuL,           		    						/* Allowed in all security levels */
      0x4,                						/* Subservice Identifier */
	  NULL_PTR                      /* No User specific mode rule function configured */
    }
,

	{
	  0xffffffffuL,                 			/* Allowed in all sessions */
	  
      0xffffffffuL,           		    						/* Allowed in all security levels */
      0x6,                						/* Subservice Identifier */
	  NULL_PTR                      /* No User specific mode rule function configured */
    }
,

	{
	  0xffffffffuL,                 			/* Allowed in all sessions */
	  
      0xffffffffuL,           		    						/* Allowed in all security levels */
      0x7,                						/* Subservice Identifier */
	  NULL_PTR                      /* No User specific mode rule function configured */
    }
,

	{
	  0xffffffffuL,                 			/* Allowed in all sessions */
	  
      0xffffffffuL,           		    						/* Allowed in all security levels */
      0x8,                						/* Subservice Identifier */
	  NULL_PTR                      /* No User specific mode rule function configured */
    }
,

	{
	  0xffffffffuL,                 			/* Allowed in all sessions */
	  
      0xffffffffuL,           		    						/* Allowed in all security levels */
      0x9,                						/* Subservice Identifier */
	  NULL_PTR                      /* No User specific mode rule function configured */
    }
,

	{
	  0xffffffffuL,                 			/* Allowed in all sessions */
	  
      0xffffffffuL,           		    						/* Allowed in all security levels */
      0xA,                						/* Subservice Identifier */
	  NULL_PTR                      /* No User specific mode rule function configured */
    }
,

	{
	  0xffffffffuL,                 			/* Allowed in all sessions */
	  
      0xffffffffuL,           		    						/* Allowed in all security levels */
      0x11,                						/* Subservice Identifier */
	  NULL_PTR                      /* No User specific mode rule function configured */
    }
,

	{
	  0xffffffffuL,                 			/* Allowed in all sessions */
	  
      0xffffffffuL,           		    						/* Allowed in all security levels */
      0x12,                						/* Subservice Identifier */
	  NULL_PTR                      /* No User specific mode rule function configured */
    }
,

	{
	  0xffffffffuL,                 			/* Allowed in all sessions */
	  
      0xffffffffuL,           		    						/* Allowed in all security levels */
      0x13,                						/* Subservice Identifier */
	  NULL_PTR                      /* No User specific mode rule function configured */
    }
,

	{
	  0xffffffffuL,                 			/* Allowed in all sessions */
	  
      0xffffffffuL,           		    						/* Allowed in all security levels */
      0x14,                						/* Subservice Identifier */
	  NULL_PTR                      /* No User specific mode rule function configured */
    }
,

	{
	  0xffffffffuL,                 			/* Allowed in all sessions */
	  
      0xffffffffuL,           		    						/* Allowed in all security levels */
      0x15,                						/* Subservice Identifier */
	  NULL_PTR                      /* No User specific mode rule function configured */
    }
};
#define DCM_STOP_SEC_CONST_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"

#define DCM_START_SEC_CONST_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"


/* Service table for DCM_UDS_ON_CAN  protocol  */
static CONST(Dcm_Dsld_ServiceType, DCM_CONST) Dcm_Dsld_sid_table0_acs[]=
{
    {

	  0xffffffffuL,                 			/* Allowed in all sessions                */

      0xffffffffuL,           		/* Allowed in all security levels                */
	  &Dcm_DcmTesterPresent,         /* Service handler                        */
	  NULL_PTR,                        /* Init function of service               */
	  0x3E,                         /* Service id              */
      TRUE,                         /* Is sub function exist for this service?*/
	  
	  
	  
	  TRUE,                         /* Info about location of service */
	  0x00,                         /* Dummy (unused)                         */

 	  Dcm_SrvTab0_SubSrv0_acs,      /* Pointer to subservice table            */
      1,                             /* Number of subservices */
	  NULL_PTR                      /* No User specific mode rule function configured */
    },
    {

	  0xffffffffuL,                 			/* Allowed in all sessions                */

      0xffffffffuL,           		/* Allowed in all security levels                */
	  &Dcm_DcmReadDTCInformation,    /* Service handler                        */
	  &Dcm_Dsp_ReadDTCInfo_Ini,         /* Init function of service               */
	  0x19,                         /* Service id              */
      TRUE,                         /* Is sub function exist for this service?*/
	  
	  
	  
	  TRUE,                         /* Info about location of service */
	  0x00,                         /* Dummy (unused)                         */

 	  Dcm_SrvTab0_SubSrv1_acs,      /* Pointer to subservice table            */
      14,                             /* Number of subservices */
	  NULL_PTR                      /* No User specific mode rule function configured */
    },
    {

	  0xffffffffuL,                 			/* Allowed in all sessions                */

      0xffffffffuL,           		/* Allowed in all security levels                */
	  &Dcm_DcmClearDiagnosticInformation, /* Service handler                        */
	  &Dcm_Dsp_CDIIni,                  /* Init function of service               */
	  0x14,                         /* Service id              */
      FALSE,                  /* Is sub function exist for this service?*/
	  
	  
	  
	  TRUE,                         /* Info about location of service */
	  0x00,                         /* Dummy (unused)                         */

	  NULL_PTR,        				/* Pointer to subservice table            */
      0,                                                       /* Number of subservices */
	  NULL_PTR                      /* No User specific mode rule function configured */
    },
    {

	  0xffffffffuL,                 			/* Allowed in all sessions                */

      0xffffffffuL,           		/* Allowed in all security levels                */
	  &Dcm_DcmControlDTCSetting,     /* Service handler                        */
	  &Dcm_Dsp_CDTCSIni,                /* Init function of service               */
	  0x85,                         /* Service id              */
      TRUE,                         /* Is sub function exist for this service?*/
	  
	  
	  
	  TRUE,                         /* Info about location of service */
	  0x00,                         /* Dummy (unused)                         */

 	  Dcm_SrvTab0_SubSrv3_acs,      /* Pointer to subservice table            */
      2,                             /* Number of subservices */
	  NULL_PTR                      /* No User specific mode rule function configured */
    },
    {

	  0xffffffffuL,                 			/* Allowed in all sessions                */

      0xffffffffuL,           		/* Allowed in all security levels                */
	  &Dcm_DcmResponseOnEvent,       /* Service handler                        */
	  &Dcm_DcmResponseOnEventIni,       /* Init function of service               */
	  0x86,                         /* Service id              */
      TRUE,                         /* Is sub function exist for this service?*/
	  
	  
	  
	  TRUE,                         /* Info about location of service */
	  0x00,                         /* Dummy (unused)                         */

	  NULL_PTR,        				/* Pointer to subservice table            */
      0,                                                       /* Number of subservices */
	  NULL_PTR                      /* No User specific mode rule function configured */
    },
    {

	  0x4uL,                        		/* Allowed sessions                */

      0xffffffffuL,           		/* Allowed in all security levels                */
	  &Dcm_DcmReadMemoryByAddress,   /* Service handler                        */
	  &Dcm_RMBAIni,                     /* Init function of service               */
	  0x23,                         /* Service id              */
      FALSE,                  /* Is sub function exist for this service?*/
	  
	  
	  
	  TRUE,                         /* Info about location of service */
	  0x00,                         /* Dummy (unused)                         */

	  NULL_PTR,        				/* Pointer to subservice table            */
      0,                                                       /* Number of subservices */
	  NULL_PTR                      /* No User specific mode rule function configured */
    },
    {

	  0x4uL,                        		/* Allowed sessions                */

      0xffffffffuL,           		/* Allowed in all security levels                */
	  &Dcm_DcmWriteMemoryByAddress,  /* Service handler                        */
	  &Dcm_WMBAIni,                     /* Init function of service               */
	  0x3D,                         /* Service id              */
      FALSE,                  /* Is sub function exist for this service?*/
	  
	  
	  
	  TRUE,                         /* Info about location of service */
	  0x00,                         /* Dummy (unused)                         */

	  NULL_PTR,        				/* Pointer to subservice table            */
      0,                                                       /* Number of subservices */
	  NULL_PTR                      /* No User specific mode rule function configured */
    },
    {

	  0xffffffffuL,                 			/* Allowed in all sessions                */

      0xffffffffuL,           		/* Allowed in all security levels                */
	  &Dcm_DcmDiagnosticSessionControl, /* Service handler                        */
	  &Dcm_Dsp_DscIni,                  /* Init function of service               */
	  0x10,                         /* Service id              */
      TRUE,                         /* Is sub function exist for this service?*/
	  
	  
	  
	  TRUE,                         /* Info about location of service */
	  0x00,                         /* Dummy (unused)                         */

 	  Dcm_SrvTab0_SubSrv7_acs,      /* Pointer to subservice table            */
      3,                             /* Number of subservices */
	  NULL_PTR                      /* No User specific mode rule function configured */
    },
    {

	  0x6uL,                        		/* Allowed sessions                */

      0xffffffffuL,           		/* Allowed in all security levels                */
	  &Dcm_DcmSecurityAccess,        /* Service handler                        */
	  &Dcm_Dsp_SecaIni,                 /* Init function of service               */
	  0x27,                         /* Service id              */
      TRUE,                         /* Is sub function exist for this service?*/
	  
	  
	  
	  TRUE,                         /* Info about location of service */
	  0x00,                         /* Dummy (unused)                         */

 	  Dcm_SrvTab0_SubSrv8_acs,      /* Pointer to subservice table            */
      2,                             /* Number of subservices */
	  NULL_PTR                      /* No User specific mode rule function configured */
    },
    {

	  0x5uL,                        		/* Allowed sessions                */

      0xffffffffuL,           		/* Allowed in all security levels                */
	  &Dcm_DcmReadDataByIdentifier,  /* Service handler                        */
	  &Dcm_Dsp_RdbiIni,                 /* Init function of service               */
	  0x22,                         /* Service id              */
      FALSE,                  /* Is sub function exist for this service?*/
	  
	  
	  
	  TRUE,                         /* Info about location of service */
	  0x00,                         /* Dummy (unused)                         */

	  NULL_PTR,        				/* Pointer to subservice table            */
      0,                                                       /* Number of subservices */
	  NULL_PTR                      /* No User specific mode rule function configured */
    },
    {

	  0x4uL,                        		/* Allowed sessions                */

      0xffffffffuL,           		/* Allowed in all security levels                */
	  &Dcm_DcmReadDataByPeriodicIdentifier, /* Service handler                        */
	  &Dcm_Dsp_RdpiIni,                 /* Init function of service               */
	  0x2A,                         /* Service id              */
      FALSE,                  /* Is sub function exist for this service?*/
	  
	  
	  
	  TRUE,                         /* Info about location of service */
	  0x00,                         /* Dummy (unused)                         */

	  NULL_PTR,        				/* Pointer to subservice table            */
      0,                                                       /* Number of subservices */
	  NULL_PTR                      /* No User specific mode rule function configured */
    },
    {

	  0x4uL,                        		/* Allowed sessions                */

      0xffffffffuL,           		/* Allowed in all security levels                */
	  &Dcm_DcmInputOutputControlByIdentifier, /* Service handler                        */
	  &Dcm_Dsp_IOCBI_Ini,               /* Init function of service               */
	  0x2F,                         /* Service id              */
      FALSE,                  /* Is sub function exist for this service?*/
	  
	  
	  
	  TRUE,                         /* Info about location of service */
	  0x00,                         /* Dummy (unused)                         */

	  NULL_PTR,        				/* Pointer to subservice table            */
      0,                                                       /* Number of subservices */
	  NULL_PTR                      /* No User specific mode rule function configured */
    },
    {

	  0x4uL,                        		/* Allowed sessions                */

      0xffffffffuL,           		/* Allowed in all security levels                */
	  &Dcm_DcmWriteDataByIdentifier, /* Service handler                        */
	  &Dcm_Dcm_WDBIInit,                /* Init function of service               */
	  0x2E,                         /* Service id              */
      FALSE,                  /* Is sub function exist for this service?*/
	  
	  
	  
	  TRUE,                         /* Info about location of service */
	  0x00,                         /* Dummy (unused)                         */

	  NULL_PTR,        				/* Pointer to subservice table            */
      0,                                                       /* Number of subservices */
	  NULL_PTR                      /* No User specific mode rule function configured */
    },
    {

	  0x1uL,                        		/* Allowed sessions                */

      0xffffffffuL,           		/* Allowed in all security levels                */
	  &Dcm_DcmDDDI,                  /* Service handler                        */
	  &Dcm_DDDI_Ini,                    /* Init function of service               */
	  0x2C,                         /* Service id              */
      TRUE,                         /* Is sub function exist for this service?*/
	  
	  
	  
	  TRUE,                         /* Info about location of service */
	  0x00,                         /* Dummy (unused)                         */

 	  Dcm_SrvTab0_SubSrv13_acs,     /* Pointer to subservice table            */
      3,                             /* Number of subservices */
	  NULL_PTR                      /* No User specific mode rule function configured */
    },
    {

	  0x4uL,                        		/* Allowed sessions                */

      0xffffffffuL,           		/* Allowed in all security levels                */
	  &Dcm_DcmCommunicationControl,  /* Service handler                        */
	  NULL_PTR,                        /* Init function of service               */
	  0x28,                         /* Service id              */
      TRUE,                         /* Is sub function exist for this service?*/
	  
	  
	  
	  TRUE,                         /* Info about location of service */
	  0x00,                         /* Dummy (unused)                         */

 	  Dcm_SrvTab0_SubSrv14_acs,     /* Pointer to subservice table            */
      4,                             /* Number of subservices */
	  NULL_PTR                      /* No User specific mode rule function configured */
    },
    {

	  0xffffffffuL,                 			/* Allowed in all sessions                */

      0xffffffffuL,           		/* Allowed in all security levels                */
	  &Dcm_DcmEcuReset,              /* Service handler                        */
	  &Dcm_Dsp_EcuReset_Ini,            /* Init function of service               */
	  0x11,                         /* Service id              */
      TRUE,                         /* Is sub function exist for this service?*/
	  
	  
	  
	  TRUE,                         /* Info about location of service */
	  0x00,                         /* Dummy (unused)                         */

 	  Dcm_SrvTab0_SubSrv15_acs,     /* Pointer to subservice table            */
      3,                             /* Number of subservices */
	  NULL_PTR                      /* No User specific mode rule function configured */
    },
    {

	  0x5uL,                        		/* Allowed sessions                */

      0xffffffffuL,           		/* Allowed in all security levels                */
	  &Dcm_DcmRoutineControl,        /* Service handler                        */
	  &Dcm_Dsp_RC_Ini,                  /* Init function of service               */
	  0x31,                         /* Service id              */
      TRUE,                         /* Is sub function exist for this service?*/
	  
	  
	  
	  TRUE,                         /* Info about location of service */
	  0x00,                         /* Dummy (unused)                         */

	  NULL_PTR,        				/* Pointer to subservice table            */
      0,                                                       /* Number of subservices */
	  NULL_PTR                      /* No User specific mode rule function configured */
    }
};

/* Service table for DCM_ROE_ON_CAN  protocol  */
static CONST(Dcm_Dsld_ServiceType, DCM_CONST) Dcm_Dsld_sid_table1_acs[]=
{
    {

	  0x7uL,                        		/* Allowed sessions                */

      0xffffffffuL,           		/* Allowed in all security levels                */
	  &Dcm_DcmReadDataByIdentifier,  /* Service handler                        */
	  &Dcm_Dsp_RdbiIni,                 /* Init function of service               */
	  0x22,                         /* Service id              */
      FALSE,                  /* Is sub function exist for this service?*/
	  
	  
	  
	  TRUE,                         /* Info about location of service */
	  0x00,                         /* Dummy (unused)                         */

	  NULL_PTR,        				/* Pointer to subservice table            */
      0,                                                       /* Number of subservices */
	  NULL_PTR                      /* No User specific mode rule function configured */
    },
    {

	  0xffffffffuL,                 			/* Allowed in all sessions                */

      0xffffffffuL,           		/* Allowed in all security levels                */
	  &Dcm_DcmReadDTCInformation,    /* Service handler                        */
	  &Dcm_Dsp_ReadDTCInfo_Ini,         /* Init function of service               */
	  0x19,                         /* Service id              */
      TRUE,                         /* Is sub function exist for this service?*/
	  
	  
	  
	  TRUE,                         /* Info about location of service */
	  0x00,                         /* Dummy (unused)                         */

 	  Dcm_SrvTab1_SubSrv1_acs,      /* Pointer to subservice table            */
      14,                             /* Number of subservices */
	  NULL_PTR                      /* No User specific mode rule function configured */
    }
};

#define DCM_STOP_SEC_CONST_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"

#define DCM_START_SEC_CONST_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
/* Sid table configuration */
static CONST(Dcm_Dsld_sid_tableType, DCM_CONST) Dcm_DsldServiceTables_cast[]=
{
    {
	  Dcm_Dsld_sid_table0_acs,      /* Pointer to service table               */
	  17,                           /* No of services in the Service table    */
	  0x7F,                         /* NRC for service not supported for active session                        */
	  3 /* Index of the Dcm_DcmControlDTCSetting service in the service table */
    },
    {
	  Dcm_Dsld_sid_table1_acs,      /* Pointer to service table               */
	  2,                            /* No of services in the Service table    */
	  0x7F,                         /* NRC for service not supported for active session                        */
	  0xFF                           /* Dcm_DcmControlDTCSetting is not present in the service list, and invalid index is printed */
    }
};
#define DCM_STOP_SEC_CONST_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"

#define DCM_START_SEC_CONST_8 /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
/* This is the array contains the supported sessions in this ECU                             */
/* sessions id are configured here (eg: default session=0x01, programming session=0x02)      */
/* number of sessions in DSC service is same as here                                         */
/* this lookup table is used to calculate the bit mask from session ID                       */
/* these ids are always in ascending order                                                    */

/* The DscmDsp session and security configuration is used for the UDS protocol */
static CONST(uint8, DCM_CONST) Dcm_DsldSupportedSessions_cau8[]= {0x1,0x2,0x3};

#if (DCM_CFG_KWP_ENABLED != DCM_CFG_OFF)
CONST(uint8, DCM_CONST) Dcm_Dsld_KWPsupported_sessions_acu8[]= {0x86};
#endif

#define DCM_STOP_SEC_CONST_8 /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"








/* this is the array contains the supported security level in this ECU                       */
/* security levels are configured here (eg: DCM_SEC_LEV_LOCKED =0x00)                        */
/* number of security levels here is one more than in SECA service                           */
/* this lookup table is used to calculate the bit mask from security level                   */
/* this ids are always in ascending order                                                    */
/* Allowed range of security levels are 0x00,0x01,0x02,.....0x3F                             */
#define DCM_START_SEC_CONST_8 /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
static CONST(uint8, DCM_CONST) Dcm_Dsld_supported_security_acu8[]= {	0x0,	0x1};
#define DCM_STOP_SEC_CONST_8  /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#define DCM_START_SEC_CONST_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
/* final structre of DSL-DSD */
CONST(Dcm_Dsld_confType, DCM_CONST) Dcm_Dsld_Conf_cs =
{
   Dcm_Dsld_rx_table_acu8,                 /* Reference to Rx table array */
   Dcm_DsldTxTable_cast,                      /* Reference to Tx table array */
   Dcm_DsldConnTable_cast,                /* Reference to Connection table array */
   Dcm_DsldProtocol_cast,                  /* Reference to protocol table */
   Dcm_DsldServiceTables_cast,            /* Reference to sid table      */
   Dcm_DsldSupportedSessions_cau8,       /* Session look up table       */
   Dcm_Dsld_supported_security_acu8        /* Security look up table      */
};
#define DCM_STOP_SEC_CONST_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"

