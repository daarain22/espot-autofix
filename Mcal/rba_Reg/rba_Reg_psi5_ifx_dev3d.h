/*<RBHead>
 ***********************************************************************************************************************
 *                                                                                                                     *
 *                                                  ROBERT BOSCH GMBH                                                  *
 *                                                      STUTTGART                                                      *
 *                                                                                                                     *
 *                                    Alle Rechte vorbehalten - All rights reserved                                    *
 *                                                                                                                     *
 ***********************************************************************************************************************

 ***********************************************************************************************************************
 * Administrative information (automatically filled in by eASEE)
 ***********************************************************************************************************************
 *
 * $Filename__:$
 *
 * $Author____:$
 *
 * $Function__:$
 *
 ***********************************************************************************************************************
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
 ***********************************************************************************************************************
 *
 * $UniqueName:$
 * $Component_:$
 *
 ***********************************************************************************************************************
</RBHead>*/

 #ifndef RBA_PSI5_IFX_DEV3D_H
 #define RBA_PSI5_IFX_DEV3D_H

 #include "rba_Reg_attrb.h"

/* add ul suffix if file is used in C context */

#define RBA_REG_PSI5_UL(x) x##UL

typedef struct
{
    volatile uint32 IOCR;                                            //[0xF0005030] : Input and Output Control Register 0
    volatile uint32 RCRA;                                            //[0xF0005034] : Receiver Control Register A 0
    volatile uint32 RCRB;                                            //[0xF0005038] : Receiver Control Register B 0
    volatile uint32 RCRC;                                            //[0xF000503C] : Receiver Control Register C 0
    volatile uint32 WDT[7];                                          //[0xF0005040...0xF0005058] : Watch Dog Timer Register 00
    volatile uint32 RSR;                                             //[0xF000505C] : Receive Status Register 0
    volatile uint32 SDS[6];                                          //[0xF0005060...0xF0005074] : Serial Data and Status Register 00
    volatile uint32 SPTSC;                                           //[0xF0005078] : SOP TS Capture Register SPTSC0
    volatile uint32 SFTSC;                                           //[0xF000507C] : SOF TS Capture Register SFTSC0
    volatile uint32 RDRL;                                            //[0xF0005080] : Receive Data Register Low 0
    volatile uint32 RDRH;                                            //[0xF0005084] : Receive Data Register High 0
    volatile uint32 PGC;                                             //[0xF0005088] : Pulse Generation Control Register 0
    volatile uint32 CTV;                                             //[0xF000508C] : Channel Trigger Value Register 0
    volatile uint32 SCR;                                             //[0xF0005090] : Send Control Register 0
    volatile uint32 SDRL;                                            //[0xF0005094] : Send Data Register Low 0
    volatile uint32 SDRH;                                            //[0xF0005098] : Send Data Register High 0
    volatile uint32 SSRL;                                            //[0xF000509C] : Send Shift Register Low 0
    volatile uint32 SSRH;                                            //[0xF00050A0] : Send Shift Register High 0
    volatile uint32 SORL;                                            //[0xF00050A4] : Send Output Register Low 0
    volatile uint32 SORH;                                            //[0xF00050A8] : Send Output Register High 0
} rba_Reg_PSI5_Unit_tst;

typedef struct
{
    volatile uint32 A[3];
    volatile uint32 RESERVED0[2];
    volatile uint32 B[3];
    volatile uint32 RESERVED1[2];
} rba_Reg_PSI5_Int_Ab_tst;

typedef struct
{
    volatile uint32 ML;
    volatile uint32 MH;
} rba_Reg_PSI5_Ml_Mh_tst;

typedef struct
{
    rba_Reg_PSI5_Ml_Mh_tst         RDMLH[32];
} rba_Reg_PSI5_Rdmlh_tst;

/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module PSI5 on TC27x-D-C
 *
 * \scope           [API]
 ***************************************************************************************************
*/
/* C-structure definition for hardware module */
typedef struct
{
    volatile uint32 CLC;                                             //[0xF0005000] : Clock Control Register
    volatile uint32 RESERVED0[1];                                    //[0xF0005004...0xF0005007] : reserved space
    volatile uint32 ID;                                              //[0xF0005008] : Module Identification Register
    volatile uint32 FDR;                                             //[0xF000500C] : PSI5 Fractional Divider Register
    volatile uint32 FDRL;                                            //[0xF0005010] : Fractional Divider Register for Lower Bit Rate
    volatile uint32 FDRH;                                            //[0xF0005014] : Fractional Divider Register for Higher Bit Rate
    volatile uint32 FDRT;                                            //[0xF0005018] : Fractional Divider Register for Time Stamp
    volatile uint32 TSRA;                                            //[0xF000501C] : Time Stamp Register A
    volatile uint32 TSRB;                                            //[0xF0005020] : Time Stamp Register B
    volatile uint32 TSRC;                                            //[0xF0005024] : Time Stamp Register C
    volatile uint32 RESERVED1[1];                                    //[0xF0005028...0xF000502B] : reserved space
    volatile uint32 GCR;                                             //[0xF000502C] : Global Control Register
    rba_Reg_PSI5_Unit_tst          UNIT0;
    volatile uint32 RESERVED2[5];                                    //[0xF00050AC...0xF00050BF] : reserved space
    rba_Reg_PSI5_Unit_tst          UNIT1;
    volatile uint32 RESERVED3[5];                                    //[0xF000513C...0xF000514F] : reserved space
    rba_Reg_PSI5_Unit_tst          UNIT2;
    volatile uint32 RESERVED4[75];                                   //[0xF00051CC...0xF00052F7] : reserved space
    volatile uint32 INTOV;                                           //[0xF00052F8] : Interrupt Overview Register
    volatile uint32 INP0;                                            // [0xF00052FC] : Interrupt Node Pointer Register 0
    volatile uint32 INP1;                                            // [0xF0005300] : Interrupt Node Pointer Register 1
    volatile uint32 INP2;                                            // [0xF0005304] : Interrupt Node Pointer Register 2
    volatile uint32 RESERVED5[2];                                    //[0xF0005308...0xF000530F] : reserved space
    rba_Reg_PSI5_Int_Ab_tst        INT_STAT;
    rba_Reg_PSI5_Int_Ab_tst        INT_SET;
    rba_Reg_PSI5_Int_Ab_tst        INT_CLR;
    rba_Reg_PSI5_Int_Ab_tst        INT_EN;
    volatile uint32 OCS;                                             //[0xF00053CC] : OCDS Control and Status
    volatile uint32 ACCEN0;                                          // [0xF00053D0] : Access Enable Register 0
    volatile uint32 ACCEN1;                                          // [0xF00053D4] : Access Enable Register 1
    volatile uint32 KRST0;                                           // [0xF00053D8] : Kernel Reset Register 0
    volatile uint32 KRST1;                                           // [0xF00053DC] : Kernel Reset Register 1
    volatile uint32 KRSTCLR;                                         //[0xF00053E0] : Kernel Reset Status Clear Register
    volatile uint32 RFC0;                                            // [0xF00053E4] : Receive FIFO Control Register 0
    volatile uint32 RFC1;                                            // [0xF00053E8] : Receive FIFO Control Register 1
    volatile uint32 RFC2;                                            // [0xF00053EC] : Receive FIFO Control Register 2
    volatile uint32 RESERVED14[2];                                   //[0xF00053F0...0xF00053F7] : reserved space
    volatile uint32 RDF0;                                            // [0xF00053F8] : Receive Data FIFO 0
    volatile uint32 RDF1;                                            // [0xF00053FC] : Receive Data FIFO 1
    volatile uint32 RDF2;                                            // [0xF0005400] : Receive Data FIFO 2
    volatile uint32 RESERVED15[2];                                   //[0xF0005404...0xF000540B] : reserved space
    volatile uint32 RSIOV0;                                          // [0xF000540C] : RSI Overview Register
    volatile uint32 RSIOV1;                                          // [0xF0005410] : RSI Overview Register
    volatile uint32 RSIOV2;                                          // [0xF0005414] : RSI Overview Register
    volatile uint32 RESERVED16[2];                                   //[0xF0005418...0xF000541F] : reserved space
    volatile uint32 RMIOV0;                                          // [0xF0005420] : RMI Overview Register
    volatile uint32 RMIOV1;                                          // [0xF0005424] : RMI Overview Register
    volatile uint32 RMIOV2;                                          // [0xF0005428] : RMI Overview Register
    volatile uint32 RESERVED17[2];                                   //[0xF000542C...0xF0005433] : reserved space
    volatile uint32 NBIOV0;                                          // [0xF0005434] : NBI Overview Register
    volatile uint32 NBIOV1;                                          // [0xF0005438] : NBI Overview Register
    volatile uint32 NBIOV2;                                          // [0xF000543C] : NBI Overview Register
    volatile uint32 RESERVED18[2];                                   //[0xF0005440...0xF0005447] : reserved space
    volatile uint32 TEIOV0;                                          // [0xF0005448] : TEI Overview Register
    volatile uint32 TEIOV1;                                          // [0xF000544C] : TEI Overview Register
    volatile uint32 TEIOV2;                                          // [0xF0005450] : TEI Overview Register
    volatile uint32 RESERVED19[2];                                   //[0xF0005454...0xF000545B] : reserved space
    volatile uint32 CRCIOV0;                                         // [0xF000545C] : CRCI Overview Register
    volatile uint32 CRCIOV1;                                         // [0xF0005460] : CRCI Overview Register
    volatile uint32 CRCIOV2;                                         // [0xF0005464] : CRCI Overview Register
    volatile uint32 RESERVED20[2];                                   //[0xF0005468...0xF000546F] : reserved space
    volatile uint32 RDIOV0;                                          //[0xF0005470] : RDI Overview Register
    volatile uint32 RDIOV1;                                          //[0xF0005474] : RDI Overview Register
    volatile uint32 RDIOV2;                                          //[0xF0005478] : RDI Overview Register
    volatile uint32 RESERVED21[2];                                   //[0xF000547C...0xF0005483] : reserved space
    volatile uint32 NFIOV0;                                          // [0xF0005484] : NFI Overview Register
    volatile uint32 NFIOV1;                                          // [0xF0005488] : NFI Overview Register
    volatile uint32 NFIOV2;                                          // [0xF000548C] : NFI Overview Register
    volatile uint32 RESERVED22[2];                                   //[0xF0005490...0xF0005497] : reserved space
    volatile uint32 MEIOV0;                                          // [0xF0005498] : MEI Overview Register
    volatile uint32 MEIOV1;                                          // [0xF000549C] : MEI Overview Register
    volatile uint32 MEIOV2;                                          // [0xF00054A0] : MEI Overview Register
    volatile uint32 RESERVED23[2];                                   //[0xF00054A4...0xF00054AB] : reserved space
    volatile uint32 RSISET0;                                         // [0xF00054AC] : RSIOV0 Set Register
    volatile uint32 RSISET1;                                         // [0xF00054B0] : RSIOV1 Set Register
    volatile uint32 RSISET2;                                         // [0xF00054B4] : RSIOV2 Set Register
    volatile uint32 RESERVED24[2];                                   //[0xF00054B8...0xF00054BF] : reserved space
    volatile uint32 RMISET0;                                         // [0xF00054C0] : RMIOV0 Set Register
    volatile uint32 RMISET1;                                         // [0xF00054C4] : RMIOV1 Set Register
    volatile uint32 RMISET2;                                         // [0xF00054C8] : RMIOV2 Set Register
    volatile uint32 RESERVED25[2];                                   //[0xF00054CC...0xF00054D3] : reserved space
    volatile uint32 NBISET0;                                         // [0xF00054D4] : NBIOV0 Set Register
    volatile uint32 NBISET1;                                         // [0xF00054D8] : NBIOV1 Set Register
    volatile uint32 NBISET2;                                         // [0xF00054DC] : NBIOV2 Set Register
    volatile uint32 RESERVED26[2];                                   //[0xF00054E0...0xF00054E7] : reserved space
    volatile uint32 TEISET0;                                         // [0xF00054E8] : TEIOV0 Set Register
    volatile uint32 TEISET1;                                         // [0xF00054EC] : TEIOV1 Set Register
    volatile uint32 TEISET2;                                         // [0xF00054F0] : TEIOV2 Set Register
    volatile uint32 RESERVED27[2];                                   //[0xF00054F4...0xF00054FB] : reserved space
    volatile uint32 CRCISET0;                                        // [0xF00054FC] : CRCIOV0 Set Register
    volatile uint32 CRCISET1;                                        // [0xF0005500] : CRCIOV1 Set Register
    volatile uint32 CRCISET2;                                        // [0xF0005504] : CRCIOV2 Set Register
    volatile uint32 RESERVED28[2];                                   //[0xF0005508...0xF000550F] : reserved space
    volatile uint32 RDISET0;                                         // [0xF0005510] : RDIOV0 Set Register
    volatile uint32 RDISET1;                                         // [0xF0005514] : RDIOV1 Set Register
    volatile uint32 RDISET2;                                         // [0xF0005518] : RDIOV2 Set Register
    volatile uint32 RESERVED29[2];                                   //[0xF000551C...0xF0005523] : reserved space
    volatile uint32 NFISET0;                                         // [0xF0005524] : NFIOV0 Set Register
    volatile uint32 NFISET1;                                         // [0xF0005528] : NFIOV1 Set Register
    volatile uint32 NFISET2;                                         // [0xF000552C] : NFIOV2 Set Register
    volatile uint32 RESERVED30[2];                                   //[0xF0005530...0xF0005537] : reserved space
    volatile uint32 MEISET0;                                         // [0xF0005538] : MEIOV0 Set Register
    volatile uint32 MEISET1;                                         // [0xF000553C] : MEIOV1 Set Register
    volatile uint32 MEISET2;                                         // [0xF0005540] : MEIOV2 Set Register
    volatile uint32 RESERVED31[2];                                   //[0xF0005544...0xF000554B] : reserved space
    volatile uint32 RSICLR0;                                         // [0xF000554C] : RSIOV0 Clear Register
    volatile uint32 RSICLR1;                                         // [0xF0005550] : RSIOV1 Clear Register
    volatile uint32 RSICLR2;                                         // [0xF0005554] : RSIOV2 Clear Register
    volatile uint32 RESERVED32[2];                                   //[0xF0005558...0xF000555F] : reserved space
    volatile uint32 RMICLR0;                                         // [0xF0005560] : RMIOV0 Clear Register
    volatile uint32 RMICLR1;                                         // [0xF0005564] : RMIOV1 Clear Register
    volatile uint32 RMICLR2;                                         // [0xF0005568] : RMIOV2 Clear Register
    volatile uint32 RESERVED33[2];                                   //[0xF000556C...0xF0005573] : reserved space
    volatile uint32 NBICLR0;                                         // [0xF0005574] : NBIOV0 Clear Register
    volatile uint32 NBICLR1;                                         // [0xF0005578] : NBIOV1 Clear Register
    volatile uint32 NBICLR2;                                         // [0xF000557C] : NBIOV2 Clear Register
    volatile uint32 RESERVED34[2];                                   //[0xF0005580...0xF0005587] : reserved space
    volatile uint32 TEICLR0;                                         // [0xF0005588] : TEIOV0 Clear Register
    volatile uint32 TEICLR1;                                         // [0xF000558C] : TEIOV1 Clear Register
    volatile uint32 TEICLR2;                                         // [0xF0005590] : TEIOV2 Clear Register
    volatile uint32 RESERVED35[2];                                   //[0xF0005594...0xF000559B] : reserved space
    volatile uint32 CRCICLR0;                                        // [0xF000559C] : CRCIOV0 Clear Register
    volatile uint32 CRCICLR1;                                        // [0xF00055A0] : CRCIOV1 Clear Register
    volatile uint32 CRCICLR2;                                        // [0xF00055A4] : CRCIOV2 Clear Register
    volatile uint32 RESERVED36[2];                                   //[0xF00055A8...0xF00055AF] : reserved space
    volatile uint32 RDICLR0;                                         // [0xF00055B0] : RDIOV0 Clear Register
    volatile uint32 RDICLR1;                                         // [0xF00055B4] : RDIOV1 Clear Register
    volatile uint32 RDICLR2;                                         // [0xF00055B8] : RDIOV2 Clear Register
    volatile uint32 RESERVED37[2];                                   //[0xF00055BC...0xF00055C3] : reserved space
    volatile uint32 NFICLR0;                                         // [0xF00055C4] : NFIOV0 Clear Register
    volatile uint32 NFICLR1;                                         // [0xF00055C8] : NFIOV1 Clear Register
    volatile uint32 NFICLR2;                                         // [0xF00055CC] : NFIOV2 Clear Register
    volatile uint32 RESERVED38[2];                                   //[0xF00055D0...0xF00055D7] : reserved space
    volatile uint32 MEICLR0;                                         // [0xF00055D8] : MEIOV0 Clear Register
    volatile uint32 MEICLR1;                                         // [0xF00055DC] : MEIOV1 Clear Register
    volatile uint32 MEICLR2;                                         // [0xF00055E0] : MEIOV2 Clear Register
    volatile uint32 RESERVED39[7];                                   //[0xF00055E4...0xF00055FF] : reserved space
    rba_Reg_PSI5_Rdmlh_tst         RD[3];
} rba_Reg_PSI5_tst;

/* 'extern' declaration for the module struct. */
/* The module's base address will be assigned by the linker/locator. */
extern rba_Reg_PSI5_tst PSI5            RBA_REG_ATTR_MEM_BSS_SECTION;

/*
 ***************************************************************************************************
 * Definitions of bits and bitfields.
 * Each bit(field) is defined by its position and length.
 *
 * Example:
 *                       /- length -\
 *           0000 0000 00xx xxxx xxxx 0000 0000 0000
 *           |                      ^              |
 *      Bit 0                      |              Bit 31
 *                                  +-- position
 *
 * Access mode flags:  r  - bit(field) can only be read
 *                     w  - bit(field) can only be written
 *                     rw - bit(field) can be read and written
 *                     h  - bit(field) can also be modified by hardware
 *                          (such as a status bit).
 *                          This symbol can be combined with rw or r
 *
 ***************************************************************************************************
 */

/* RBA_REG_PSI5_CLC_DISR (RW) */
#define RBA_REG_PSI5_CLC_DISR_POS                                          RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_CLC_DISR_LEN                                          RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CLC_DISS (RH) */
#define RBA_REG_PSI5_CLC_DISS_POS                                          RBA_REG_PSI5_UL(1)
#define RBA_REG_PSI5_CLC_DISS_LEN                                          RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_ID_MODREV (R) */
#define RBA_REG_PSI5_ID_MODREV_POS                                         RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_ID_MODREV_LEN                                         RBA_REG_PSI5_UL(8)

/* RBA_REG_PSI5_ID_MODTYPE (R) */
#define RBA_REG_PSI5_ID_MODTYPE_POS                                        RBA_REG_PSI5_UL(8)
#define RBA_REG_PSI5_ID_MODTYPE_LEN                                        RBA_REG_PSI5_UL(8)

/* RBA_REG_PSI5_ID_MODNUMBER (R) */
#define RBA_REG_PSI5_ID_MODNUMBER_POS                                      RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_ID_MODNUMBER_LEN                                      RBA_REG_PSI5_UL(16)

/* RBA_REG_PSI5_FDR_STEP (RW) */
#define RBA_REG_PSI5_FDR_STEP_POS                                          RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_FDR_STEP_LEN                                          RBA_REG_PSI5_UL(10)

/* RBA_REG_PSI5_FDR_DM (RW) */
#define RBA_REG_PSI5_FDR_DM_POS                                            RBA_REG_PSI5_UL(14)
#define RBA_REG_PSI5_FDR_DM_LEN                                            RBA_REG_PSI5_UL(2)

/* RBA_REG_PSI5_FDR_RESULT (RH) */
#define RBA_REG_PSI5_FDR_RESULT_POS                                        RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_FDR_RESULT_LEN                                        RBA_REG_PSI5_UL(10)

/* RBA_REG_PSI5_FDRL_STEP (RW) */
#define RBA_REG_PSI5_FDRL_STEP_POS                                         RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_FDRL_STEP_LEN                                         RBA_REG_PSI5_UL(10)

/* RBA_REG_PSI5_FDRL_DM (RW) */
#define RBA_REG_PSI5_FDRL_DM_POS                                           RBA_REG_PSI5_UL(14)
#define RBA_REG_PSI5_FDRL_DM_LEN                                           RBA_REG_PSI5_UL(2)

/* RBA_REG_PSI5_FDRL_RESULT (RH) */
#define RBA_REG_PSI5_FDRL_RESULT_POS                                       RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_FDRL_RESULT_LEN                                       RBA_REG_PSI5_UL(10)

/* RBA_REG_PSI5_FDRH_STEP (RW) */
#define RBA_REG_PSI5_FDRH_STEP_POS                                         RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_FDRH_STEP_LEN                                         RBA_REG_PSI5_UL(10)

/* RBA_REG_PSI5_FDRH_DM (RW) */
#define RBA_REG_PSI5_FDRH_DM_POS                                           RBA_REG_PSI5_UL(14)
#define RBA_REG_PSI5_FDRH_DM_LEN                                           RBA_REG_PSI5_UL(2)

/* RBA_REG_PSI5_FDRH_RESULT (RH) */
#define RBA_REG_PSI5_FDRH_RESULT_POS                                       RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_FDRH_RESULT_LEN                                       RBA_REG_PSI5_UL(10)

/* RBA_REG_PSI5_FDRT_STEP (RW) */
#define RBA_REG_PSI5_FDRT_STEP_POS                                         RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_FDRT_STEP_LEN                                         RBA_REG_PSI5_UL(10)

/* RBA_REG_PSI5_FDRT_DM (RW) */
#define RBA_REG_PSI5_FDRT_DM_POS                                           RBA_REG_PSI5_UL(14)
#define RBA_REG_PSI5_FDRT_DM_LEN                                           RBA_REG_PSI5_UL(2)

/* RBA_REG_PSI5_FDRT_RESULT (RH) */
#define RBA_REG_PSI5_FDRT_RESULT_POS                                       RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_FDRT_RESULT_LEN                                       RBA_REG_PSI5_UL(10)

/* RBA_REG_PSI5_FDRT_ECS (RW) */
#define RBA_REG_PSI5_FDRT_ECS_POS                                          RBA_REG_PSI5_UL(26)
#define RBA_REG_PSI5_FDRT_ECS_LEN                                          RBA_REG_PSI5_UL(3)

/* RBA_REG_PSI5_FDRT_ECEA (RW) */
#define RBA_REG_PSI5_FDRT_ECEA_POS                                         RBA_REG_PSI5_UL(29)
#define RBA_REG_PSI5_FDRT_ECEA_LEN                                         RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_FDRT_ECEB (RW) */
#define RBA_REG_PSI5_FDRT_ECEB_POS                                         RBA_REG_PSI5_UL(30)
#define RBA_REG_PSI5_FDRT_ECEB_LEN                                         RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_FDRT_ECEC (RW) */
#define RBA_REG_PSI5_FDRT_ECEC_POS                                         RBA_REG_PSI5_UL(31)
#define RBA_REG_PSI5_FDRT_ECEC_LEN                                         RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TSRA_CTS (R) */
#define RBA_REG_PSI5_TSRA_CTS_POS                                          RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_TSRA_CTS_LEN                                          RBA_REG_PSI5_UL(24)

/* RBA_REG_PSI5_TSRA_ETB (RW) */
#define RBA_REG_PSI5_TSRA_ETB_POS                                          RBA_REG_PSI5_UL(24)
#define RBA_REG_PSI5_TSRA_ETB_LEN                                          RBA_REG_PSI5_UL(3)

/* RBA_REG_PSI5_TSRA_TBS (RW) */
#define RBA_REG_PSI5_TSRA_TBS_POS                                          RBA_REG_PSI5_UL(27)
#define RBA_REG_PSI5_TSRA_TBS_LEN                                          RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TSRA_ACLR (W) */
#define RBA_REG_PSI5_TSRA_ACLR_POS                                         RBA_REG_PSI5_UL(30)
#define RBA_REG_PSI5_TSRA_ACLR_LEN                                         RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TSRA_CLR (W) */
#define RBA_REG_PSI5_TSRA_CLR_POS                                          RBA_REG_PSI5_UL(31)
#define RBA_REG_PSI5_TSRA_CLR_LEN                                          RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TSRB_CTS (R) */
#define RBA_REG_PSI5_TSRB_CTS_POS                                          RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_TSRB_CTS_LEN                                          RBA_REG_PSI5_UL(24)

/* RBA_REG_PSI5_TSRB_ETB (RW) */
#define RBA_REG_PSI5_TSRB_ETB_POS                                          RBA_REG_PSI5_UL(24)
#define RBA_REG_PSI5_TSRB_ETB_LEN                                          RBA_REG_PSI5_UL(3)

/* RBA_REG_PSI5_TSRB_TBS (RW) */
#define RBA_REG_PSI5_TSRB_TBS_POS                                          RBA_REG_PSI5_UL(27)
#define RBA_REG_PSI5_TSRB_TBS_LEN                                          RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TSRB_ACLR (W) */
#define RBA_REG_PSI5_TSRB_ACLR_POS                                         RBA_REG_PSI5_UL(30)
#define RBA_REG_PSI5_TSRB_ACLR_LEN                                         RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TSRB_CLR (W) */
#define RBA_REG_PSI5_TSRB_CLR_POS                                          RBA_REG_PSI5_UL(31)
#define RBA_REG_PSI5_TSRB_CLR_LEN                                          RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TSRC_CTS (R) */
#define RBA_REG_PSI5_TSRC_CTS_POS                                          RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_TSRC_CTS_LEN                                          RBA_REG_PSI5_UL(24)

/* RBA_REG_PSI5_TSRC_ETB (RW) */
#define RBA_REG_PSI5_TSRC_ETB_POS                                          RBA_REG_PSI5_UL(24)
#define RBA_REG_PSI5_TSRC_ETB_LEN                                          RBA_REG_PSI5_UL(3)

/* RBA_REG_PSI5_TSRC_TBS (RW) */
#define RBA_REG_PSI5_TSRC_TBS_POS                                          RBA_REG_PSI5_UL(27)
#define RBA_REG_PSI5_TSRC_TBS_LEN                                          RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TSRC_ACLR (W) */
#define RBA_REG_PSI5_TSRC_ACLR_POS                                         RBA_REG_PSI5_UL(30)
#define RBA_REG_PSI5_TSRC_ACLR_LEN                                         RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TSRC_CLR (W) */
#define RBA_REG_PSI5_TSRC_CLR_POS                                          RBA_REG_PSI5_UL(31)
#define RBA_REG_PSI5_TSRC_CLR_LEN                                          RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_GCR_CRCI (RW) */
#define RBA_REG_PSI5_GCR_CRCI_POS                                          RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_GCR_CRCI_LEN                                          RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_GCR_NBI (RW) */
#define RBA_REG_PSI5_GCR_NBI_POS                                           RBA_REG_PSI5_UL(1)
#define RBA_REG_PSI5_GCR_NBI_LEN                                           RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_GCR_MEI (RW) */
#define RBA_REG_PSI5_GCR_MEI_POS                                           RBA_REG_PSI5_UL(2)
#define RBA_REG_PSI5_GCR_MEI_LEN                                           RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_GCR_NFI (RW) */
#define RBA_REG_PSI5_GCR_NFI_POS                                           RBA_REG_PSI5_UL(3)
#define RBA_REG_PSI5_GCR_NFI_LEN                                           RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_GCR_TEI (RW) */
#define RBA_REG_PSI5_GCR_TEI_POS                                           RBA_REG_PSI5_UL(4)
#define RBA_REG_PSI5_GCR_TEI_LEN                                           RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_GCR_ETC0 (RW) */
#define RBA_REG_PSI5_GCR_ETC0_POS                                          RBA_REG_PSI5_UL(8)
#define RBA_REG_PSI5_GCR_ETC0_LEN                                          RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_GCR_ETC1 (RW) */
#define RBA_REG_PSI5_GCR_ETC1_POS                                          RBA_REG_PSI5_UL(9)
#define RBA_REG_PSI5_GCR_ETC1_LEN                                          RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_GCR_ETC2 (RW) */
#define RBA_REG_PSI5_GCR_ETC2_POS                                          RBA_REG_PSI5_UL(10)
#define RBA_REG_PSI5_GCR_ETC2_LEN                                          RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_GCR_ETC3 (RW) */
#define RBA_REG_PSI5_GCR_ETC3_POS                                          RBA_REG_PSI5_UL(11)
#define RBA_REG_PSI5_GCR_ETC3_LEN                                          RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_GCR_ETC4 (RW) */
#define RBA_REG_PSI5_GCR_ETC4_POS                                          RBA_REG_PSI5_UL(12)
#define RBA_REG_PSI5_GCR_ETC4_LEN                                          RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_GCR_CEN0 (RW) */
#define RBA_REG_PSI5_GCR_CEN0_POS                                          RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_GCR_CEN0_LEN                                          RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_GCR_CEN1 (RW) */
#define RBA_REG_PSI5_GCR_CEN1_POS                                          RBA_REG_PSI5_UL(17)
#define RBA_REG_PSI5_GCR_CEN1_LEN                                          RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_GCR_CEN2 (RW) */
#define RBA_REG_PSI5_GCR_CEN2_POS                                          RBA_REG_PSI5_UL(18)
#define RBA_REG_PSI5_GCR_CEN2_LEN                                          RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_GCR_CEN3 (RW) */
#define RBA_REG_PSI5_GCR_CEN3_POS                                          RBA_REG_PSI5_UL(19)
#define RBA_REG_PSI5_GCR_CEN3_LEN                                          RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_GCR_CEN4 (RW) */
#define RBA_REG_PSI5_GCR_CEN4_POS                                          RBA_REG_PSI5_UL(20)
#define RBA_REG_PSI5_GCR_CEN4_LEN                                          RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_IOCRx_ALTI (RW) */
#define RBA_REG_PSI5_IOCRx_ALTI_POS                                        RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_IOCRx_ALTI_LEN                                        RBA_REG_PSI5_UL(2)

/* RBA_REG_PSI5_IOCRx_DEPTH (RW) */
#define RBA_REG_PSI5_IOCRx_DEPTH_POS                                       RBA_REG_PSI5_UL(4)
#define RBA_REG_PSI5_IOCRx_DEPTH_LEN                                       RBA_REG_PSI5_UL(4)

/* RBA_REG_PSI5_IOCRx_OIE (RW) */
#define RBA_REG_PSI5_IOCRx_OIE_POS                                         RBA_REG_PSI5_UL(8)
#define RBA_REG_PSI5_IOCRx_OIE_LEN                                         RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_IOCRx_IIE (RW) */
#define RBA_REG_PSI5_IOCRx_IIE_POS                                         RBA_REG_PSI5_UL(9)
#define RBA_REG_PSI5_IOCRx_IIE_LEN                                         RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_IOCRx_REG (RH) */
#define RBA_REG_PSI5_IOCRx_REG_POS                                         RBA_REG_PSI5_UL(12)
#define RBA_REG_PSI5_IOCRx_REG_LEN                                         RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_IOCRx_FEG (RH) */
#define RBA_REG_PSI5_IOCRx_FEG_POS                                         RBA_REG_PSI5_UL(13)
#define RBA_REG_PSI5_IOCRx_FEG_LEN                                         RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_IOCRx_CREG (W) */
#define RBA_REG_PSI5_IOCRx_CREG_POS                                        RBA_REG_PSI5_UL(14)
#define RBA_REG_PSI5_IOCRx_CREG_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_IOCRx_CFEG (W) */
#define RBA_REG_PSI5_IOCRx_CFEG_POS                                        RBA_REG_PSI5_UL(15)
#define RBA_REG_PSI5_IOCRx_CFEG_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_IOCRx_RXM (RH) */
#define RBA_REG_PSI5_IOCRx_RXM_POS                                         RBA_REG_PSI5_UL(30)
#define RBA_REG_PSI5_IOCRx_RXM_LEN                                         RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_IOCRx_TXM (RH) */
#define RBA_REG_PSI5_IOCRx_TXM_POS                                         RBA_REG_PSI5_UL(31)
#define RBA_REG_PSI5_IOCRx_TXM_LEN                                         RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RCRAx_PDL0 (RW) */
#define RBA_REG_PSI5_RCRAx_PDL0_POS                                        RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_RCRAx_PDL0_LEN                                        RBA_REG_PSI5_UL(5)

/* RBA_REG_PSI5_RCRAx_PDL1 (RW) */
#define RBA_REG_PSI5_RCRAx_PDL1_POS                                        RBA_REG_PSI5_UL(5)
#define RBA_REG_PSI5_RCRAx_PDL1_LEN                                        RBA_REG_PSI5_UL(5)

/* RBA_REG_PSI5_RCRAx_PDL2 (RW) */
#define RBA_REG_PSI5_RCRAx_PDL2_POS                                        RBA_REG_PSI5_UL(10)
#define RBA_REG_PSI5_RCRAx_PDL2_LEN                                        RBA_REG_PSI5_UL(5)

/* RBA_REG_PSI5_RCRAx_PDL3 (RW) */
#define RBA_REG_PSI5_RCRAx_PDL3_POS                                        RBA_REG_PSI5_UL(15)
#define RBA_REG_PSI5_RCRAx_PDL3_LEN                                        RBA_REG_PSI5_UL(5)

/* RBA_REG_PSI5_RCRAx_PDL4 (RW) */
#define RBA_REG_PSI5_RCRAx_PDL4_POS                                        RBA_REG_PSI5_UL(20)
#define RBA_REG_PSI5_RCRAx_PDL4_LEN                                        RBA_REG_PSI5_UL(5)

/* RBA_REG_PSI5_RCRAx_PDL5 (RW) */
#define RBA_REG_PSI5_RCRAx_PDL5_POS                                        RBA_REG_PSI5_UL(25)
#define RBA_REG_PSI5_RCRAx_PDL5_LEN                                        RBA_REG_PSI5_UL(5)

/* RBA_REG_PSI5_RCRAx_ASYN (RW) */
#define RBA_REG_PSI5_RCRAx_ASYN_POS                                        RBA_REG_PSI5_UL(30)
#define RBA_REG_PSI5_RCRAx_ASYN_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RCRAx_AVBS (RW) */
#define RBA_REG_PSI5_RCRAx_AVBS_POS                                        RBA_REG_PSI5_UL(31)
#define RBA_REG_PSI5_RCRAx_AVBS_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RCRBx_MSG0 (RW) */
#define RBA_REG_PSI5_RCRBx_MSG0_POS                                        RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_RCRBx_MSG0_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RCRBx_CRC0 (RW) */
#define RBA_REG_PSI5_RCRBx_CRC0_POS                                        RBA_REG_PSI5_UL(1)
#define RBA_REG_PSI5_RCRBx_CRC0_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RCRBx_FEC0 (RW) */
#define RBA_REG_PSI5_RCRBx_FEC0_POS                                        RBA_REG_PSI5_UL(2)
#define RBA_REG_PSI5_RCRBx_FEC0_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RCRBx_VBS0 (RW) */
#define RBA_REG_PSI5_RCRBx_VBS0_POS                                        RBA_REG_PSI5_UL(3)
#define RBA_REG_PSI5_RCRBx_VBS0_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RCRBx_MSG1 (RW) */
#define RBA_REG_PSI5_RCRBx_MSG1_POS                                        RBA_REG_PSI5_UL(4)
#define RBA_REG_PSI5_RCRBx_MSG1_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RCRBx_CRC1 (RW) */
#define RBA_REG_PSI5_RCRBx_CRC1_POS                                        RBA_REG_PSI5_UL(5)
#define RBA_REG_PSI5_RCRBx_CRC1_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RCRBx_FEC1 (RW) */
#define RBA_REG_PSI5_RCRBx_FEC1_POS                                        RBA_REG_PSI5_UL(6)
#define RBA_REG_PSI5_RCRBx_FEC1_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RCRBx_VBS1 (RW) */
#define RBA_REG_PSI5_RCRBx_VBS1_POS                                        RBA_REG_PSI5_UL(7)
#define RBA_REG_PSI5_RCRBx_VBS1_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RCRBx_MSG2 (RW) */
#define RBA_REG_PSI5_RCRBx_MSG2_POS                                        RBA_REG_PSI5_UL(8)
#define RBA_REG_PSI5_RCRBx_MSG2_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RCRBx_CRC2 (RW) */
#define RBA_REG_PSI5_RCRBx_CRC2_POS                                        RBA_REG_PSI5_UL(9)
#define RBA_REG_PSI5_RCRBx_CRC2_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RCRBx_FEC2 (RW) */
#define RBA_REG_PSI5_RCRBx_FEC2_POS                                        RBA_REG_PSI5_UL(10)
#define RBA_REG_PSI5_RCRBx_FEC2_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RCRBx_VBS2 (RW) */
#define RBA_REG_PSI5_RCRBx_VBS2_POS                                        RBA_REG_PSI5_UL(11)
#define RBA_REG_PSI5_RCRBx_VBS2_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RCRBx_MSG3 (RW) */
#define RBA_REG_PSI5_RCRBx_MSG3_POS                                        RBA_REG_PSI5_UL(12)
#define RBA_REG_PSI5_RCRBx_MSG3_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RCRBx_CRC3 (RW) */
#define RBA_REG_PSI5_RCRBx_CRC3_POS                                        RBA_REG_PSI5_UL(13)
#define RBA_REG_PSI5_RCRBx_CRC3_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RCRBx_FEC3 (RW) */
#define RBA_REG_PSI5_RCRBx_FEC3_POS                                        RBA_REG_PSI5_UL(14)
#define RBA_REG_PSI5_RCRBx_FEC3_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RCRBx_VBS3 (RW) */
#define RBA_REG_PSI5_RCRBx_VBS3_POS                                        RBA_REG_PSI5_UL(15)
#define RBA_REG_PSI5_RCRBx_VBS3_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RCRBx_MSG4 (RW) */
#define RBA_REG_PSI5_RCRBx_MSG4_POS                                        RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_RCRBx_MSG4_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RCRBx_CRC4 (RW) */
#define RBA_REG_PSI5_RCRBx_CRC4_POS                                        RBA_REG_PSI5_UL(17)
#define RBA_REG_PSI5_RCRBx_CRC4_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RCRBx_FEC4 (RW) */
#define RBA_REG_PSI5_RCRBx_FEC4_POS                                        RBA_REG_PSI5_UL(18)
#define RBA_REG_PSI5_RCRBx_FEC4_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RCRBx_VBS4 (RW) */
#define RBA_REG_PSI5_RCRBx_VBS4_POS                                        RBA_REG_PSI5_UL(19)
#define RBA_REG_PSI5_RCRBx_VBS4_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RCRBx_MSG5 (RW) */
#define RBA_REG_PSI5_RCRBx_MSG5_POS                                        RBA_REG_PSI5_UL(20)
#define RBA_REG_PSI5_RCRBx_MSG5_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RCRBx_CRC5 (RW) */
#define RBA_REG_PSI5_RCRBx_CRC5_POS                                        RBA_REG_PSI5_UL(21)
#define RBA_REG_PSI5_RCRBx_CRC5_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RCRBx_FEC5 (RW) */
#define RBA_REG_PSI5_RCRBx_FEC5_POS                                        RBA_REG_PSI5_UL(22)
#define RBA_REG_PSI5_RCRBx_FEC5_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RCRBx_VBS5 (RW) */
#define RBA_REG_PSI5_RCRBx_VBS5_POS                                        RBA_REG_PSI5_UL(23)
#define RBA_REG_PSI5_RCRBx_VBS5_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RCRCx_BRS (RW) */
#define RBA_REG_PSI5_RCRCx_BRS_POS                                         RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_RCRCx_BRS_LEN                                         RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RCRCx_TSP (RW) */
#define RBA_REG_PSI5_RCRCx_TSP_POS                                         RBA_REG_PSI5_UL(1)
#define RBA_REG_PSI5_RCRCx_TSP_LEN                                         RBA_REG_PSI5_UL(2)

/* RBA_REG_PSI5_RCRCx_TSF (RW) */
#define RBA_REG_PSI5_RCRCx_TSF_POS                                         RBA_REG_PSI5_UL(3)
#define RBA_REG_PSI5_RCRCx_TSF_LEN                                         RBA_REG_PSI5_UL(2)

/* RBA_REG_PSI5_RCRCx_TSR (RW) */
#define RBA_REG_PSI5_RCRCx_TSR_POS                                         RBA_REG_PSI5_UL(5)
#define RBA_REG_PSI5_RCRCx_TSR_LEN                                         RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_WDTxy_WDLXW (RW) */
#define RBA_REG_PSI5_WDTxy_WDLXW_POS                                       RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_WDTxy_WDLXW_LEN                                       RBA_REG_PSI5_UL(16)

/* RBA_REG_PSI5_RSRx_CRC (R) */
#define RBA_REG_PSI5_RSRx_CRC_POS                                          RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_RSRx_CRC_LEN                                          RBA_REG_PSI5_UL(3)

/* RBA_REG_PSI5_RSRx_MSG (R) */
#define RBA_REG_PSI5_RSRx_MSG_POS                                          RBA_REG_PSI5_UL(8)
#define RBA_REG_PSI5_RSRx_MSG_LEN                                          RBA_REG_PSI5_UL(2)

/* RBA_REG_PSI5_SDSxy_SD (R) */
#define RBA_REG_PSI5_SDSxy_SD_POS                                          RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_SDSxy_SD_LEN                                          RBA_REG_PSI5_UL(16)

/* RBA_REG_PSI5_SDSxy_MID (R) */
#define RBA_REG_PSI5_SDSxy_MID_POS                                         RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_SDSxy_MID_LEN                                         RBA_REG_PSI5_UL(8)

/* RBA_REG_PSI5_SDSxy_SCRC (R) */
#define RBA_REG_PSI5_SDSxy_SCRC_POS                                        RBA_REG_PSI5_UL(24)
#define RBA_REG_PSI5_SDSxy_SCRC_LEN                                        RBA_REG_PSI5_UL(6)

/* RBA_REG_PSI5_SDSxy_SCRI (R) */
#define RBA_REG_PSI5_SDSxy_SCRI_POS                                        RBA_REG_PSI5_UL(30)
#define RBA_REG_PSI5_SDSxy_SCRI_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SDSxy_CON (R) */
#define RBA_REG_PSI5_SDSxy_CON_POS                                         RBA_REG_PSI5_UL(31)
#define RBA_REG_PSI5_SDSxy_CON_LEN                                         RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SPTSCx_TS (RH) */
#define RBA_REG_PSI5_SPTSCx_TS_POS                                         RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_SPTSCx_TS_LEN                                         RBA_REG_PSI5_UL(24)

/* RBA_REG_PSI5_SFTSCx_TS (RH) */
#define RBA_REG_PSI5_SFTSCx_TS_POS                                         RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_SFTSCx_TS_LEN                                         RBA_REG_PSI5_UL(24)

/* RBA_REG_PSI5_RDRLx_CRCI (RH) */
#define RBA_REG_PSI5_RDRLx_CRCI_POS                                        RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_RDRLx_CRCI_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDRLx_CRC (RH) */
#define RBA_REG_PSI5_RDRLx_CRC_POS                                         RBA_REG_PSI5_UL(1)
#define RBA_REG_PSI5_RDRLx_CRC_LEN                                         RBA_REG_PSI5_UL(3)

/* RBA_REG_PSI5_RDRLx_RD (RH) */
#define RBA_REG_PSI5_RDRLx_RD_POS                                          RBA_REG_PSI5_UL(4)
#define RBA_REG_PSI5_RDRLx_RD_LEN                                          RBA_REG_PSI5_UL(28)

/* RBA_REG_PSI5_RDRHx_TS (RH) */
#define RBA_REG_PSI5_RDRHx_TS_POS                                          RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_RDRHx_TS_LEN                                          RBA_REG_PSI5_UL(24)

/* RBA_REG_PSI5_RDRHx_SC (RH) */
#define RBA_REG_PSI5_RDRHx_SC_POS                                          RBA_REG_PSI5_UL(24)
#define RBA_REG_PSI5_RDRHx_SC_LEN                                          RBA_REG_PSI5_UL(3)

/* RBA_REG_PSI5_RDRHx_TEI (RH) */
#define RBA_REG_PSI5_RDRHx_TEI_POS                                         RBA_REG_PSI5_UL(27)
#define RBA_REG_PSI5_RDRHx_TEI_LEN                                         RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDRHx_NBI (RH) */
#define RBA_REG_PSI5_RDRHx_NBI_POS                                         RBA_REG_PSI5_UL(28)
#define RBA_REG_PSI5_RDRHx_NBI_LEN                                         RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDRHx_MEI (RH) */
#define RBA_REG_PSI5_RDRHx_MEI_POS                                         RBA_REG_PSI5_UL(29)
#define RBA_REG_PSI5_RDRHx_MEI_LEN                                         RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDRHx_NFI (RH) */
#define RBA_REG_PSI5_RDRHx_NFI_POS                                         RBA_REG_PSI5_UL(30)
#define RBA_REG_PSI5_RDRHx_NFI_LEN                                         RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDRHx_RBI (RH) */
#define RBA_REG_PSI5_RDRHx_RBI_POS                                         RBA_REG_PSI5_UL(31)
#define RBA_REG_PSI5_RDRHx_RBI_LEN                                         RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_PGCx_PLEN (RW) */
#define RBA_REG_PSI5_PGCx_PLEN_POS                                         RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_PGCx_PLEN_LEN                                         RBA_REG_PSI5_UL(6)

/* RBA_REG_PSI5_PGCx_DEL (RW) */
#define RBA_REG_PSI5_PGCx_DEL_POS                                          RBA_REG_PSI5_UL(8)
#define RBA_REG_PSI5_PGCx_DEL_LEN                                          RBA_REG_PSI5_UL(6)

/* RBA_REG_PSI5_PGCx_TBS (RW) */
#define RBA_REG_PSI5_PGCx_TBS_POS                                          RBA_REG_PSI5_UL(15)
#define RBA_REG_PSI5_PGCx_TBS_LEN                                          RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_PGCx_ETB (RW) */
#define RBA_REG_PSI5_PGCx_ETB_POS                                          RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_PGCx_ETB_LEN                                          RBA_REG_PSI5_UL(3)

/* RBA_REG_PSI5_PGCx_PTE (RW) */
#define RBA_REG_PSI5_PGCx_PTE_POS                                          RBA_REG_PSI5_UL(19)
#define RBA_REG_PSI5_PGCx_PTE_LEN                                          RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_PGCx_ETS (RW) */
#define RBA_REG_PSI5_PGCx_ETS_POS                                          RBA_REG_PSI5_UL(20)
#define RBA_REG_PSI5_PGCx_ETS_LEN                                          RBA_REG_PSI5_UL(3)

/* RBA_REG_PSI5_PGCx_ETE (RW) */
#define RBA_REG_PSI5_PGCx_ETE_POS                                          RBA_REG_PSI5_UL(23)
#define RBA_REG_PSI5_PGCx_ETE_LEN                                          RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_PGCx_BYP (RW) */
#define RBA_REG_PSI5_PGCx_BYP_POS                                          RBA_REG_PSI5_UL(24)
#define RBA_REG_PSI5_PGCx_BYP_LEN                                          RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_PGCx_BOT (RW) */
#define RBA_REG_PSI5_PGCx_BOT_POS                                          RBA_REG_PSI5_UL(25)
#define RBA_REG_PSI5_PGCx_BOT_LEN                                          RBA_REG_PSI5_UL(7)

/* RBA_REG_PSI5_CTVx_CTV (RW) */
#define RBA_REG_PSI5_CTVx_CTV_POS                                          RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_CTVx_CTV_LEN                                          RBA_REG_PSI5_UL(16)

/* RBA_REG_PSI5_CTVx_CTC (RW) */
#define RBA_REG_PSI5_CTVx_CTC_POS                                          RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_CTVx_CTC_LEN                                          RBA_REG_PSI5_UL(16)

/* RBA_REG_PSI5_SCRx_PLL (RW) */
#define RBA_REG_PSI5_SCRx_PLL_POS                                          RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_SCRx_PLL_LEN                                          RBA_REG_PSI5_UL(6)

/* RBA_REG_PSI5_SCRx_EPS (RW) */
#define RBA_REG_PSI5_SCRx_EPS_POS                                          RBA_REG_PSI5_UL(6)
#define RBA_REG_PSI5_SCRx_EPS_LEN                                          RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SCRx_BSC (RW) */
#define RBA_REG_PSI5_SCRx_BSC_POS                                          RBA_REG_PSI5_UL(7)
#define RBA_REG_PSI5_SCRx_BSC_LEN                                          RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SCRx_SSL (RW) */
#define RBA_REG_PSI5_SCRx_SSL_POS                                          RBA_REG_PSI5_UL(8)
#define RBA_REG_PSI5_SCRx_SSL_LEN                                          RBA_REG_PSI5_UL(6)

/* RBA_REG_PSI5_SCRx_FLUS (W) */
#define RBA_REG_PSI5_SCRx_FLUS_POS                                         RBA_REG_PSI5_UL(14)
#define RBA_REG_PSI5_SCRx_FLUS_LEN                                         RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SCRx_FLUO (W) */
#define RBA_REG_PSI5_SCRx_FLUO_POS                                         RBA_REG_PSI5_UL(15)
#define RBA_REG_PSI5_SCRx_FLUO_LEN                                         RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SCRx_SOL (RW) */
#define RBA_REG_PSI5_SCRx_SOL_POS                                          RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_SCRx_SOL_LEN                                          RBA_REG_PSI5_UL(6)

/* RBA_REG_PSI5_SCRx_CRC (RW) */
#define RBA_REG_PSI5_SCRx_CRC_POS                                          RBA_REG_PSI5_UL(22)
#define RBA_REG_PSI5_SCRx_CRC_LEN                                          RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SCRx_STA (RW) */
#define RBA_REG_PSI5_SCRx_STA_POS                                          RBA_REG_PSI5_UL(23)
#define RBA_REG_PSI5_SCRx_STA_LEN                                          RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SCRx_INH (RW) */
#define RBA_REG_PSI5_SCRx_INH_POS                                          RBA_REG_PSI5_UL(24)
#define RBA_REG_PSI5_SCRx_INH_LEN                                          RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SCRx_GO (W) */
#define RBA_REG_PSI5_SCRx_GO_POS                                           RBA_REG_PSI5_UL(25)
#define RBA_REG_PSI5_SCRx_GO_LEN                                           RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SCRx_TPF (R) */
#define RBA_REG_PSI5_SCRx_TPF_POS                                          RBA_REG_PSI5_UL(26)
#define RBA_REG_PSI5_SCRx_TPF_LEN                                          RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SCRx_TSF (R) */
#define RBA_REG_PSI5_SCRx_TSF_POS                                          RBA_REG_PSI5_UL(27)
#define RBA_REG_PSI5_SCRx_TSF_LEN                                          RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SCRx_TOF (R) */
#define RBA_REG_PSI5_SCRx_TOF_POS                                          RBA_REG_PSI5_UL(28)
#define RBA_REG_PSI5_SCRx_TOF_LEN                                          RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SCRx_TRQ (R) */
#define RBA_REG_PSI5_SCRx_TRQ_POS                                          RBA_REG_PSI5_UL(31)
#define RBA_REG_PSI5_SCRx_TRQ_LEN                                          RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SDRLx_SD0 (RW) */
#define RBA_REG_PSI5_SDRLx_SD0_POS                                         RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_SDRLx_SD0_LEN                                         RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SDRLx_SD1 (RW) */
#define RBA_REG_PSI5_SDRLx_SD1_POS                                         RBA_REG_PSI5_UL(1)
#define RBA_REG_PSI5_SDRLx_SD1_LEN                                         RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SDRLx_SD2 (RW) */
#define RBA_REG_PSI5_SDRLx_SD2_POS                                         RBA_REG_PSI5_UL(2)
#define RBA_REG_PSI5_SDRLx_SD2_LEN                                         RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SDRLx_SD3 (RW) */
#define RBA_REG_PSI5_SDRLx_SD3_POS                                         RBA_REG_PSI5_UL(3)
#define RBA_REG_PSI5_SDRLx_SD3_LEN                                         RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SDRLx_SD4 (RW) */
#define RBA_REG_PSI5_SDRLx_SD4_POS                                         RBA_REG_PSI5_UL(4)
#define RBA_REG_PSI5_SDRLx_SD4_LEN                                         RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SDRLx_SD5 (RW) */
#define RBA_REG_PSI5_SDRLx_SD5_POS                                         RBA_REG_PSI5_UL(5)
#define RBA_REG_PSI5_SDRLx_SD5_LEN                                         RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SDRLx_SD6 (RW) */
#define RBA_REG_PSI5_SDRLx_SD6_POS                                         RBA_REG_PSI5_UL(6)
#define RBA_REG_PSI5_SDRLx_SD6_LEN                                         RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SDRLx_SD7 (RW) */
#define RBA_REG_PSI5_SDRLx_SD7_POS                                         RBA_REG_PSI5_UL(7)
#define RBA_REG_PSI5_SDRLx_SD7_LEN                                         RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SDRLx_SD8 (RW) */
#define RBA_REG_PSI5_SDRLx_SD8_POS                                         RBA_REG_PSI5_UL(8)
#define RBA_REG_PSI5_SDRLx_SD8_LEN                                         RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SDRLx_SD9 (RW) */
#define RBA_REG_PSI5_SDRLx_SD9_POS                                         RBA_REG_PSI5_UL(9)
#define RBA_REG_PSI5_SDRLx_SD9_LEN                                         RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SDRLx_SD10 (RW) */
#define RBA_REG_PSI5_SDRLx_SD10_POS                                        RBA_REG_PSI5_UL(10)
#define RBA_REG_PSI5_SDRLx_SD10_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SDRLx_SD11 (RW) */
#define RBA_REG_PSI5_SDRLx_SD11_POS                                        RBA_REG_PSI5_UL(11)
#define RBA_REG_PSI5_SDRLx_SD11_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SDRLx_SD12 (RW) */
#define RBA_REG_PSI5_SDRLx_SD12_POS                                        RBA_REG_PSI5_UL(12)
#define RBA_REG_PSI5_SDRLx_SD12_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SDRLx_SD13 (RW) */
#define RBA_REG_PSI5_SDRLx_SD13_POS                                        RBA_REG_PSI5_UL(13)
#define RBA_REG_PSI5_SDRLx_SD13_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SDRLx_SD14 (RW) */
#define RBA_REG_PSI5_SDRLx_SD14_POS                                        RBA_REG_PSI5_UL(14)
#define RBA_REG_PSI5_SDRLx_SD14_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SDRLx_SD15 (RW) */
#define RBA_REG_PSI5_SDRLx_SD15_POS                                        RBA_REG_PSI5_UL(15)
#define RBA_REG_PSI5_SDRLx_SD15_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SDRLx_SD16 (RW) */
#define RBA_REG_PSI5_SDRLx_SD16_POS                                        RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_SDRLx_SD16_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SDRLx_SD17 (RW) */
#define RBA_REG_PSI5_SDRLx_SD17_POS                                        RBA_REG_PSI5_UL(17)
#define RBA_REG_PSI5_SDRLx_SD17_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SDRLx_SD18 (RW) */
#define RBA_REG_PSI5_SDRLx_SD18_POS                                        RBA_REG_PSI5_UL(18)
#define RBA_REG_PSI5_SDRLx_SD18_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SDRLx_SD19 (RW) */
#define RBA_REG_PSI5_SDRLx_SD19_POS                                        RBA_REG_PSI5_UL(19)
#define RBA_REG_PSI5_SDRLx_SD19_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SDRLx_SD20 (RW) */
#define RBA_REG_PSI5_SDRLx_SD20_POS                                        RBA_REG_PSI5_UL(20)
#define RBA_REG_PSI5_SDRLx_SD20_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SDRLx_SD21 (RW) */
#define RBA_REG_PSI5_SDRLx_SD21_POS                                        RBA_REG_PSI5_UL(21)
#define RBA_REG_PSI5_SDRLx_SD21_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SDRLx_SD22 (RW) */
#define RBA_REG_PSI5_SDRLx_SD22_POS                                        RBA_REG_PSI5_UL(22)
#define RBA_REG_PSI5_SDRLx_SD22_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SDRLx_SD23 (RW) */
#define RBA_REG_PSI5_SDRLx_SD23_POS                                        RBA_REG_PSI5_UL(23)
#define RBA_REG_PSI5_SDRLx_SD23_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SDRLx_SD24 (RW) */
#define RBA_REG_PSI5_SDRLx_SD24_POS                                        RBA_REG_PSI5_UL(24)
#define RBA_REG_PSI5_SDRLx_SD24_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SDRLx_SD25 (RW) */
#define RBA_REG_PSI5_SDRLx_SD25_POS                                        RBA_REG_PSI5_UL(25)
#define RBA_REG_PSI5_SDRLx_SD25_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SDRLx_SD26 (RW) */
#define RBA_REG_PSI5_SDRLx_SD26_POS                                        RBA_REG_PSI5_UL(26)
#define RBA_REG_PSI5_SDRLx_SD26_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SDRLx_SD27 (RW) */
#define RBA_REG_PSI5_SDRLx_SD27_POS                                        RBA_REG_PSI5_UL(27)
#define RBA_REG_PSI5_SDRLx_SD27_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SDRLx_SD28 (RW) */
#define RBA_REG_PSI5_SDRLx_SD28_POS                                        RBA_REG_PSI5_UL(28)
#define RBA_REG_PSI5_SDRLx_SD28_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SDRLx_SD29 (RW) */
#define RBA_REG_PSI5_SDRLx_SD29_POS                                        RBA_REG_PSI5_UL(29)
#define RBA_REG_PSI5_SDRLx_SD29_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SDRLx_SD30 (RW) */
#define RBA_REG_PSI5_SDRLx_SD30_POS                                        RBA_REG_PSI5_UL(30)
#define RBA_REG_PSI5_SDRLx_SD30_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SDRLx_SD31 (RW) */
#define RBA_REG_PSI5_SDRLx_SD31_POS                                        RBA_REG_PSI5_UL(31)
#define RBA_REG_PSI5_SDRLx_SD31_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SDRHx_SD32 (RW) */
#define RBA_REG_PSI5_SDRHx_SD32_POS                                        RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_SDRHx_SD32_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SDRHx_SD33 (RW) */
#define RBA_REG_PSI5_SDRHx_SD33_POS                                        RBA_REG_PSI5_UL(1)
#define RBA_REG_PSI5_SDRHx_SD33_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SDRHx_SD34 (RW) */
#define RBA_REG_PSI5_SDRHx_SD34_POS                                        RBA_REG_PSI5_UL(2)
#define RBA_REG_PSI5_SDRHx_SD34_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SDRHx_SD35 (RW) */
#define RBA_REG_PSI5_SDRHx_SD35_POS                                        RBA_REG_PSI5_UL(3)
#define RBA_REG_PSI5_SDRHx_SD35_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SDRHx_SD36 (RW) */
#define RBA_REG_PSI5_SDRHx_SD36_POS                                        RBA_REG_PSI5_UL(4)
#define RBA_REG_PSI5_SDRHx_SD36_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SDRHx_SD37 (RW) */
#define RBA_REG_PSI5_SDRHx_SD37_POS                                        RBA_REG_PSI5_UL(5)
#define RBA_REG_PSI5_SDRHx_SD37_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SDRHx_SD38 (RW) */
#define RBA_REG_PSI5_SDRHx_SD38_POS                                        RBA_REG_PSI5_UL(6)
#define RBA_REG_PSI5_SDRHx_SD38_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SDRHx_SD39 (RW) */
#define RBA_REG_PSI5_SDRHx_SD39_POS                                        RBA_REG_PSI5_UL(7)
#define RBA_REG_PSI5_SDRHx_SD39_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SDRHx_SD40 (RW) */
#define RBA_REG_PSI5_SDRHx_SD40_POS                                        RBA_REG_PSI5_UL(8)
#define RBA_REG_PSI5_SDRHx_SD40_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SDRHx_SD41 (RW) */
#define RBA_REG_PSI5_SDRHx_SD41_POS                                        RBA_REG_PSI5_UL(9)
#define RBA_REG_PSI5_SDRHx_SD41_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SDRHx_SD42 (RW) */
#define RBA_REG_PSI5_SDRHx_SD42_POS                                        RBA_REG_PSI5_UL(10)
#define RBA_REG_PSI5_SDRHx_SD42_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SDRHx_SD43 (RW) */
#define RBA_REG_PSI5_SDRHx_SD43_POS                                        RBA_REG_PSI5_UL(11)
#define RBA_REG_PSI5_SDRHx_SD43_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SDRHx_SD44 (RW) */
#define RBA_REG_PSI5_SDRHx_SD44_POS                                        RBA_REG_PSI5_UL(12)
#define RBA_REG_PSI5_SDRHx_SD44_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SDRHx_SD45 (RW) */
#define RBA_REG_PSI5_SDRHx_SD45_POS                                        RBA_REG_PSI5_UL(13)
#define RBA_REG_PSI5_SDRHx_SD45_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SDRHx_SD46 (RW) */
#define RBA_REG_PSI5_SDRHx_SD46_POS                                        RBA_REG_PSI5_UL(14)
#define RBA_REG_PSI5_SDRHx_SD46_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SDRHx_SD47 (RW) */
#define RBA_REG_PSI5_SDRHx_SD47_POS                                        RBA_REG_PSI5_UL(15)
#define RBA_REG_PSI5_SDRHx_SD47_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SDRHx_SD48 (RW) */
#define RBA_REG_PSI5_SDRHx_SD48_POS                                        RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_SDRHx_SD48_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SDRHx_SD49 (RW) */
#define RBA_REG_PSI5_SDRHx_SD49_POS                                        RBA_REG_PSI5_UL(17)
#define RBA_REG_PSI5_SDRHx_SD49_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SDRHx_SD50 (RW) */
#define RBA_REG_PSI5_SDRHx_SD50_POS                                        RBA_REG_PSI5_UL(18)
#define RBA_REG_PSI5_SDRHx_SD50_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SDRHx_SD51 (RW) */
#define RBA_REG_PSI5_SDRHx_SD51_POS                                        RBA_REG_PSI5_UL(19)
#define RBA_REG_PSI5_SDRHx_SD51_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SDRHx_SD52 (RW) */
#define RBA_REG_PSI5_SDRHx_SD52_POS                                        RBA_REG_PSI5_UL(20)
#define RBA_REG_PSI5_SDRHx_SD52_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SDRHx_SD53 (RW) */
#define RBA_REG_PSI5_SDRHx_SD53_POS                                        RBA_REG_PSI5_UL(21)
#define RBA_REG_PSI5_SDRHx_SD53_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SDRHx_SD54 (RW) */
#define RBA_REG_PSI5_SDRHx_SD54_POS                                        RBA_REG_PSI5_UL(22)
#define RBA_REG_PSI5_SDRHx_SD54_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SDRHx_SD55 (RW) */
#define RBA_REG_PSI5_SDRHx_SD55_POS                                        RBA_REG_PSI5_UL(23)
#define RBA_REG_PSI5_SDRHx_SD55_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SDRHx_SD56 (RW) */
#define RBA_REG_PSI5_SDRHx_SD56_POS                                        RBA_REG_PSI5_UL(24)
#define RBA_REG_PSI5_SDRHx_SD56_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SDRHx_SD57 (RW) */
#define RBA_REG_PSI5_SDRHx_SD57_POS                                        RBA_REG_PSI5_UL(25)
#define RBA_REG_PSI5_SDRHx_SD57_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SDRHx_SD58 (RW) */
#define RBA_REG_PSI5_SDRHx_SD58_POS                                        RBA_REG_PSI5_UL(26)
#define RBA_REG_PSI5_SDRHx_SD58_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SDRHx_SD59 (RW) */
#define RBA_REG_PSI5_SDRHx_SD59_POS                                        RBA_REG_PSI5_UL(27)
#define RBA_REG_PSI5_SDRHx_SD59_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SDRHx_SD60 (RW) */
#define RBA_REG_PSI5_SDRHx_SD60_POS                                        RBA_REG_PSI5_UL(28)
#define RBA_REG_PSI5_SDRHx_SD60_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SDRHx_SD61 (RW) */
#define RBA_REG_PSI5_SDRHx_SD61_POS                                        RBA_REG_PSI5_UL(29)
#define RBA_REG_PSI5_SDRHx_SD61_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SDRHx_SD62 (RW) */
#define RBA_REG_PSI5_SDRHx_SD62_POS                                        RBA_REG_PSI5_UL(30)
#define RBA_REG_PSI5_SDRHx_SD62_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SDRHx_SD63 (RW) */
#define RBA_REG_PSI5_SDRHx_SD63_POS                                        RBA_REG_PSI5_UL(31)
#define RBA_REG_PSI5_SDRHx_SD63_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SSRLx_SD0 (RW) */
#define RBA_REG_PSI5_SSRLx_SDx_POS                                         RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_SSRLx_SDx_LEN                                         RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SSRLx_SD1 (RW) */
#define RBA_REG_PSI5_SSRLx_SD1_POS                                         RBA_REG_PSI5_UL(1)
#define RBA_REG_PSI5_SSRLx_SD1_LEN                                         RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SSRLx_SD2 (RW) */
#define RBA_REG_PSI5_SSRLx_SD2_POS                                         RBA_REG_PSI5_UL(2)
#define RBA_REG_PSI5_SSRLx_SD2_LEN                                         RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SSRLx_SD3 (RW) */
#define RBA_REG_PSI5_SSRLx_SD3_POS                                         RBA_REG_PSI5_UL(3)
#define RBA_REG_PSI5_SSRLx_SD3_LEN                                         RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SSRLx_SD4 (RW) */
#define RBA_REG_PSI5_SSRLx_SD4_POS                                         RBA_REG_PSI5_UL(4)
#define RBA_REG_PSI5_SSRLx_SD4_LEN                                         RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SSRLx_SD5 (RW) */
#define RBA_REG_PSI5_SSRLx_SD5_POS                                         RBA_REG_PSI5_UL(5)
#define RBA_REG_PSI5_SSRLx_SD5_LEN                                         RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SSRLx_SD6 (RW) */
#define RBA_REG_PSI5_SSRLx_SD6_POS                                         RBA_REG_PSI5_UL(6)
#define RBA_REG_PSI5_SSRLx_SD6_LEN                                         RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SSRLx_SD7 (RW) */
#define RBA_REG_PSI5_SSRLx_SD7_POS                                         RBA_REG_PSI5_UL(7)
#define RBA_REG_PSI5_SSRLx_SD7_LEN                                         RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SSRLx_SD8 (RW) */
#define RBA_REG_PSI5_SSRLx_SD8_POS                                         RBA_REG_PSI5_UL(8)
#define RBA_REG_PSI5_SSRLx_SD8_LEN                                         RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SSRLx_SD9 (RW) */
#define RBA_REG_PSI5_SSRLx_SD9_POS                                         RBA_REG_PSI5_UL(9)
#define RBA_REG_PSI5_SSRLx_SD9_LEN                                         RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SSRLx_SD10 (RW) */
#define RBA_REG_PSI5_SSRLx_SD10_POS                                        RBA_REG_PSI5_UL(10)
#define RBA_REG_PSI5_SSRLx_SD10_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SSRLx_SD11 (RW) */
#define RBA_REG_PSI5_SSRLx_SD11_POS                                        RBA_REG_PSI5_UL(11)
#define RBA_REG_PSI5_SSRLx_SD11_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SSRLx_SD12 (RW) */
#define RBA_REG_PSI5_SSRLx_SD12_POS                                        RBA_REG_PSI5_UL(12)
#define RBA_REG_PSI5_SSRLx_SD12_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SSRLx_SD13 (RW) */
#define RBA_REG_PSI5_SSRLx_SD13_POS                                        RBA_REG_PSI5_UL(13)
#define RBA_REG_PSI5_SSRLx_SD13_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SSRLx_SD14 (RW) */
#define RBA_REG_PSI5_SSRLx_SD14_POS                                        RBA_REG_PSI5_UL(14)
#define RBA_REG_PSI5_SSRLx_SD14_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SSRLx_SD15 (RW) */
#define RBA_REG_PSI5_SSRLx_SD15_POS                                        RBA_REG_PSI5_UL(15)
#define RBA_REG_PSI5_SSRLx_SD15_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SSRLx_SD16 (RW) */
#define RBA_REG_PSI5_SSRLx_SD16_POS                                        RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_SSRLx_SD16_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SSRLx_SD17 (RW) */
#define RBA_REG_PSI5_SSRLx_SD17_POS                                        RBA_REG_PSI5_UL(17)
#define RBA_REG_PSI5_SSRLx_SD17_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SSRLx_SD18 (RW) */
#define RBA_REG_PSI5_SSRLx_SD18_POS                                        RBA_REG_PSI5_UL(18)
#define RBA_REG_PSI5_SSRLx_SD18_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SSRLx_SD19 (RW) */
#define RBA_REG_PSI5_SSRLx_SD19_POS                                        RBA_REG_PSI5_UL(19)
#define RBA_REG_PSI5_SSRLx_SD19_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SSRLx_SD20 (RW) */
#define RBA_REG_PSI5_SSRLx_SD20_POS                                        RBA_REG_PSI5_UL(20)
#define RBA_REG_PSI5_SSRLx_SD2x_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SSRLx_SD21 (RW) */
#define RBA_REG_PSI5_SSRLx_SD21_POS                                        RBA_REG_PSI5_UL(21)
#define RBA_REG_PSI5_SSRLx_SD21_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SSRLx_SD22 (RW) */
#define RBA_REG_PSI5_SSRLx_SD22_POS                                        RBA_REG_PSI5_UL(22)
#define RBA_REG_PSI5_SSRLx_SD22_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SSRLx_SD23 (RW) */
#define RBA_REG_PSI5_SSRLx_SD23_POS                                        RBA_REG_PSI5_UL(23)
#define RBA_REG_PSI5_SSRLx_SD23_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SSRLx_SD24 (RW) */
#define RBA_REG_PSI5_SSRLx_SD24_POS                                        RBA_REG_PSI5_UL(24)
#define RBA_REG_PSI5_SSRLx_SD24_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SSRLx_SD25 (RW) */
#define RBA_REG_PSI5_SSRLx_SD25_POS                                        RBA_REG_PSI5_UL(25)
#define RBA_REG_PSI5_SSRLx_SD25_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SSRLx_SD26 (RW) */
#define RBA_REG_PSI5_SSRLx_SD26_POS                                        RBA_REG_PSI5_UL(26)
#define RBA_REG_PSI5_SSRLx_SD26_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SSRLx_SD27 (RW) */
#define RBA_REG_PSI5_SSRLx_SD27_POS                                        RBA_REG_PSI5_UL(27)
#define RBA_REG_PSI5_SSRLx_SD27_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SSRLx_SD28 (RW) */
#define RBA_REG_PSI5_SSRLx_SD28_POS                                        RBA_REG_PSI5_UL(28)
#define RBA_REG_PSI5_SSRLx_SD28_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SSRLx_SD29 (RW) */
#define RBA_REG_PSI5_SSRLx_SD29_POS                                        RBA_REG_PSI5_UL(29)
#define RBA_REG_PSI5_SSRLx_SD29_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SSRLx_SD30 (RW) */
#define RBA_REG_PSI5_SSRLx_SD30_POS                                        RBA_REG_PSI5_UL(30)
#define RBA_REG_PSI5_SSRLx_SD3x_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SSRLx_SD31 (RW) */
#define RBA_REG_PSI5_SSRLx_SD31_POS                                        RBA_REG_PSI5_UL(31)
#define RBA_REG_PSI5_SSRLx_SD31_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SSRHx_SD32 (RW) */
#define RBA_REG_PSI5_SSRHx_SD32_POS                                        RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_SSRHx_SD32_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SSRHx_SD33 (RW) */
#define RBA_REG_PSI5_SSRHx_SD33_POS                                        RBA_REG_PSI5_UL(1)
#define RBA_REG_PSI5_SSRHx_SD33_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SSRHx_SD34 (RW) */
#define RBA_REG_PSI5_SSRHx_SD34_POS                                        RBA_REG_PSI5_UL(2)
#define RBA_REG_PSI5_SSRHx_SD34_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SSRHx_SD35 (RW) */
#define RBA_REG_PSI5_SSRHx_SD35_POS                                        RBA_REG_PSI5_UL(3)
#define RBA_REG_PSI5_SSRHx_SD35_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SSRHx_SD36 (RW) */
#define RBA_REG_PSI5_SSRHx_SD36_POS                                        RBA_REG_PSI5_UL(4)
#define RBA_REG_PSI5_SSRHx_SD36_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SSRHx_SD37 (RW) */
#define RBA_REG_PSI5_SSRHx_SD37_POS                                        RBA_REG_PSI5_UL(5)
#define RBA_REG_PSI5_SSRHx_SD37_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SSRHx_SD38 (RW) */
#define RBA_REG_PSI5_SSRHx_SD38_POS                                        RBA_REG_PSI5_UL(6)
#define RBA_REG_PSI5_SSRHx_SD38_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SSRHx_SD39 (RW) */
#define RBA_REG_PSI5_SSRHx_SD39_POS                                        RBA_REG_PSI5_UL(7)
#define RBA_REG_PSI5_SSRHx_SD39_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SSRHx_SD40 (RW) */
#define RBA_REG_PSI5_SSRHx_SD40_POS                                        RBA_REG_PSI5_UL(8)
#define RBA_REG_PSI5_SSRHx_SD4x_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SSRHx_SD41 (RW) */
#define RBA_REG_PSI5_SSRHx_SD41_POS                                        RBA_REG_PSI5_UL(9)
#define RBA_REG_PSI5_SSRHx_SD41_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SSRHx_SD42 (RW) */
#define RBA_REG_PSI5_SSRHx_SD42_POS                                        RBA_REG_PSI5_UL(10)
#define RBA_REG_PSI5_SSRHx_SD42_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SSRHx_SD43 (RW) */
#define RBA_REG_PSI5_SSRHx_SD43_POS                                        RBA_REG_PSI5_UL(11)
#define RBA_REG_PSI5_SSRHx_SD43_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SSRHx_SD44 (RW) */
#define RBA_REG_PSI5_SSRHx_SD44_POS                                        RBA_REG_PSI5_UL(12)
#define RBA_REG_PSI5_SSRHx_SD44_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SSRHx_SD45 (RW) */
#define RBA_REG_PSI5_SSRHx_SD45_POS                                        RBA_REG_PSI5_UL(13)
#define RBA_REG_PSI5_SSRHx_SD45_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SSRHx_SD46 (RW) */
#define RBA_REG_PSI5_SSRHx_SD46_POS                                        RBA_REG_PSI5_UL(14)
#define RBA_REG_PSI5_SSRHx_SD46_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SSRHx_SD47 (RW) */
#define RBA_REG_PSI5_SSRHx_SD47_POS                                        RBA_REG_PSI5_UL(15)
#define RBA_REG_PSI5_SSRHx_SD47_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SSRHx_SD48 (RW) */
#define RBA_REG_PSI5_SSRHx_SD48_POS                                        RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_SSRHx_SD48_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SSRHx_SD49 (RW) */
#define RBA_REG_PSI5_SSRHx_SD49_POS                                        RBA_REG_PSI5_UL(17)
#define RBA_REG_PSI5_SSRHx_SD49_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SSRHx_SD50 (RW) */
#define RBA_REG_PSI5_SSRHx_SD50_POS                                        RBA_REG_PSI5_UL(18)
#define RBA_REG_PSI5_SSRHx_SD5x_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SSRHx_SD51 (RW) */
#define RBA_REG_PSI5_SSRHx_SD51_POS                                        RBA_REG_PSI5_UL(19)
#define RBA_REG_PSI5_SSRHx_SD51_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SSRHx_SD52 (RW) */
#define RBA_REG_PSI5_SSRHx_SD52_POS                                        RBA_REG_PSI5_UL(20)
#define RBA_REG_PSI5_SSRHx_SD52_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SSRHx_SD53 (RW) */
#define RBA_REG_PSI5_SSRHx_SD53_POS                                        RBA_REG_PSI5_UL(21)
#define RBA_REG_PSI5_SSRHx_SD53_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SSRHx_SD54 (RW) */
#define RBA_REG_PSI5_SSRHx_SD54_POS                                        RBA_REG_PSI5_UL(22)
#define RBA_REG_PSI5_SSRHx_SD54_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SSRHx_SD55 (RW) */
#define RBA_REG_PSI5_SSRHx_SD55_POS                                        RBA_REG_PSI5_UL(23)
#define RBA_REG_PSI5_SSRHx_SD55_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SSRHx_SD56 (RW) */
#define RBA_REG_PSI5_SSRHx_SD56_POS                                        RBA_REG_PSI5_UL(24)
#define RBA_REG_PSI5_SSRHx_SD56_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SSRHx_SD57 (RW) */
#define RBA_REG_PSI5_SSRHx_SD57_POS                                        RBA_REG_PSI5_UL(25)
#define RBA_REG_PSI5_SSRHx_SD57_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SSRHx_SD58 (RW) */
#define RBA_REG_PSI5_SSRHx_SD58_POS                                        RBA_REG_PSI5_UL(26)
#define RBA_REG_PSI5_SSRHx_SD58_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SSRHx_SD59 (RW) */
#define RBA_REG_PSI5_SSRHx_SD59_POS                                        RBA_REG_PSI5_UL(27)
#define RBA_REG_PSI5_SSRHx_SD59_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SSRHx_SD60 (RW) */
#define RBA_REG_PSI5_SSRHx_SD60_POS                                        RBA_REG_PSI5_UL(28)
#define RBA_REG_PSI5_SSRHx_SD6x_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SSRHx_SD61 (RW) */
#define RBA_REG_PSI5_SSRHx_SD61_POS                                        RBA_REG_PSI5_UL(29)
#define RBA_REG_PSI5_SSRHx_SD61_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SSRHx_SD62 (RW) */
#define RBA_REG_PSI5_SSRHx_SD62_POS                                        RBA_REG_PSI5_UL(30)
#define RBA_REG_PSI5_SSRHx_SD62_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SSRHx_SD63 (RW) */
#define RBA_REG_PSI5_SSRHx_SD63_POS                                        RBA_REG_PSI5_UL(31)
#define RBA_REG_PSI5_SSRHx_SD63_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SORLx_SD0 (RW) */
#define RBA_REG_PSI5_SORLx_SD0_POS                                         RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_SORLx_SD0_LEN                                         RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SORLx_SD1 (RW) */
#define RBA_REG_PSI5_SORLx_SD1_POS                                         RBA_REG_PSI5_UL(1)
#define RBA_REG_PSI5_SORLx_SD1_LEN                                         RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SORLx_SD2 (RW) */
#define RBA_REG_PSI5_SORLx_SD2_POS                                         RBA_REG_PSI5_UL(2)
#define RBA_REG_PSI5_SORLx_SD2_LEN                                         RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SORLx_SD3 (RW) */
#define RBA_REG_PSI5_SORLx_SD3_POS                                         RBA_REG_PSI5_UL(3)
#define RBA_REG_PSI5_SORLx_SD3_LEN                                         RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SORLx_SD4 (RW) */
#define RBA_REG_PSI5_SORLx_SD4_POS                                         RBA_REG_PSI5_UL(4)
#define RBA_REG_PSI5_SORLx_SD4_LEN                                         RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SORLx_SD5 (RW) */
#define RBA_REG_PSI5_SORLx_SD5_POS                                         RBA_REG_PSI5_UL(5)
#define RBA_REG_PSI5_SORLx_SD5_LEN                                         RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SORLx_SD6 (RW) */
#define RBA_REG_PSI5_SORLx_SD6_POS                                         RBA_REG_PSI5_UL(6)
#define RBA_REG_PSI5_SORLx_SD6_LEN                                         RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SORLx_SD7 (RW) */
#define RBA_REG_PSI5_SORLx_SD7_POS                                         RBA_REG_PSI5_UL(7)
#define RBA_REG_PSI5_SORLx_SD7_LEN                                         RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SORLx_SD8 (RW) */
#define RBA_REG_PSI5_SORLx_SD8_POS                                         RBA_REG_PSI5_UL(8)
#define RBA_REG_PSI5_SORLx_SD8_LEN                                         RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SORLx_SD9 (RW) */
#define RBA_REG_PSI5_SORLx_SD9_POS                                         RBA_REG_PSI5_UL(9)
#define RBA_REG_PSI5_SORLx_SD9_LEN                                         RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SORLx_SD10 (RW) */
#define RBA_REG_PSI5_SORLx_SD10_POS                                        RBA_REG_PSI5_UL(10)
#define RBA_REG_PSI5_SORLx_SD10_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SORLx_SD11 (RW) */
#define RBA_REG_PSI5_SORLx_SD11_POS                                        RBA_REG_PSI5_UL(11)
#define RBA_REG_PSI5_SORLx_SD11_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SORLx_SD12 (RW) */
#define RBA_REG_PSI5_SORLx_SD12_POS                                        RBA_REG_PSI5_UL(12)
#define RBA_REG_PSI5_SORLx_SD12_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SORLx_SD13 (RW) */
#define RBA_REG_PSI5_SORLx_SD13_POS                                        RBA_REG_PSI5_UL(13)
#define RBA_REG_PSI5_SORLx_SD13_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SORLx_SD14 (RW) */
#define RBA_REG_PSI5_SORLx_SD14_POS                                        RBA_REG_PSI5_UL(14)
#define RBA_REG_PSI5_SORLx_SD14_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SORLx_SD15 (RW) */
#define RBA_REG_PSI5_SORLx_SD15_POS                                        RBA_REG_PSI5_UL(15)
#define RBA_REG_PSI5_SORLx_SD15_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SORLx_SD16 (RW) */
#define RBA_REG_PSI5_SORLx_SD16_POS                                        RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_SORLx_SD16_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SORLx_SD17 (RW) */
#define RBA_REG_PSI5_SORLx_SD17_POS                                        RBA_REG_PSI5_UL(17)
#define RBA_REG_PSI5_SORLx_SD17_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SORLx_SD18 (RW) */
#define RBA_REG_PSI5_SORLx_SD18_POS                                        RBA_REG_PSI5_UL(18)
#define RBA_REG_PSI5_SORLx_SD18_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SORLx_SD19 (RW) */
#define RBA_REG_PSI5_SORLx_SD19_POS                                        RBA_REG_PSI5_UL(19)
#define RBA_REG_PSI5_SORLx_SD19_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SORLx_SD20 (RW) */
#define RBA_REG_PSI5_SORLx_SD20_POS                                        RBA_REG_PSI5_UL(20)
#define RBA_REG_PSI5_SORLx_SD20_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SORLx_SD21 (RW) */
#define RBA_REG_PSI5_SORLx_SD21_POS                                        RBA_REG_PSI5_UL(21)
#define RBA_REG_PSI5_SORLx_SD21_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SORLx_SD22 (RW) */
#define RBA_REG_PSI5_SORLx_SD22_POS                                        RBA_REG_PSI5_UL(22)
#define RBA_REG_PSI5_SORLx_SD22_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SORLx_SD23 (RW) */
#define RBA_REG_PSI5_SORLx_SD23_POS                                        RBA_REG_PSI5_UL(23)
#define RBA_REG_PSI5_SORLx_SD23_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SORLx_SD24 (RW) */
#define RBA_REG_PSI5_SORLx_SD24_POS                                        RBA_REG_PSI5_UL(24)
#define RBA_REG_PSI5_SORLx_SD24_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SORLx_SD25 (RW) */
#define RBA_REG_PSI5_SORLx_SD25_POS                                        RBA_REG_PSI5_UL(25)
#define RBA_REG_PSI5_SORLx_SD25_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SORLx_SD26 (RW) */
#define RBA_REG_PSI5_SORLx_SD26_POS                                        RBA_REG_PSI5_UL(26)
#define RBA_REG_PSI5_SORLx_SD26_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SORLx_SD27 (RW) */
#define RBA_REG_PSI5_SORLx_SD27_POS                                        RBA_REG_PSI5_UL(27)
#define RBA_REG_PSI5_SORLx_SD27_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SORLx_SD28 (RW) */
#define RBA_REG_PSI5_SORLx_SD28_POS                                        RBA_REG_PSI5_UL(28)
#define RBA_REG_PSI5_SORLx_SD28_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SORLx_SD29 (RW) */
#define RBA_REG_PSI5_SORLx_SD29_POS                                        RBA_REG_PSI5_UL(29)
#define RBA_REG_PSI5_SORLx_SD29_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SORLx_SD30 (RW) */
#define RBA_REG_PSI5_SORLx_SD30_POS                                        RBA_REG_PSI5_UL(30)
#define RBA_REG_PSI5_SORLx_SD30_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SORLx_SD31 (RW) */
#define RBA_REG_PSI5_SORLx_SD31_POS                                        RBA_REG_PSI5_UL(31)
#define RBA_REG_PSI5_SORLx_SD31_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SORHx_SD32 (RW) */
#define RBA_REG_PSI5_SORHx_SD32_POS                                        RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_SORHx_SD32_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SORHx_SD33 (RW) */
#define RBA_REG_PSI5_SORHx_SD33_POS                                        RBA_REG_PSI5_UL(1)
#define RBA_REG_PSI5_SORHx_SD33_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SORHx_SD34 (RW) */
#define RBA_REG_PSI5_SORHx_SD34_POS                                        RBA_REG_PSI5_UL(2)
#define RBA_REG_PSI5_SORHx_SD34_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SORHx_SD35 (RW) */
#define RBA_REG_PSI5_SORHx_SD35_POS                                        RBA_REG_PSI5_UL(3)
#define RBA_REG_PSI5_SORHx_SD35_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SORHx_SD36 (RW) */
#define RBA_REG_PSI5_SORHx_SD36_POS                                        RBA_REG_PSI5_UL(4)
#define RBA_REG_PSI5_SORHx_SD36_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SORHx_SD37 (RW) */
#define RBA_REG_PSI5_SORHx_SD37_POS                                        RBA_REG_PSI5_UL(5)
#define RBA_REG_PSI5_SORHx_SD37_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SORHx_SD38 (RW) */
#define RBA_REG_PSI5_SORHx_SD38_POS                                        RBA_REG_PSI5_UL(6)
#define RBA_REG_PSI5_SORHx_SD38_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SORHx_SD39 (RW) */
#define RBA_REG_PSI5_SORHx_SD39_POS                                        RBA_REG_PSI5_UL(7)
#define RBA_REG_PSI5_SORHx_SD39_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SORHx_SD40 (RW) */
#define RBA_REG_PSI5_SORHx_SD40_POS                                        RBA_REG_PSI5_UL(8)
#define RBA_REG_PSI5_SORHx_SD40_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SORHx_SD41 (RW) */
#define RBA_REG_PSI5_SORHx_SD41_POS                                        RBA_REG_PSI5_UL(9)
#define RBA_REG_PSI5_SORHx_SD41_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SORHx_SD42 (RW) */
#define RBA_REG_PSI5_SORHx_SD42_POS                                        RBA_REG_PSI5_UL(10)
#define RBA_REG_PSI5_SORHx_SD42_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SORHx_SD43 (RW) */
#define RBA_REG_PSI5_SORHx_SD43_POS                                        RBA_REG_PSI5_UL(11)
#define RBA_REG_PSI5_SORHx_SD43_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SORHx_SD44 (RW) */
#define RBA_REG_PSI5_SORHx_SD44_POS                                        RBA_REG_PSI5_UL(12)
#define RBA_REG_PSI5_SORHx_SD44_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SORHx_SD45 (RW) */
#define RBA_REG_PSI5_SORHx_SD45_POS                                        RBA_REG_PSI5_UL(13)
#define RBA_REG_PSI5_SORHx_SD45_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SORHx_SD46 (RW) */
#define RBA_REG_PSI5_SORHx_SD46_POS                                        RBA_REG_PSI5_UL(14)
#define RBA_REG_PSI5_SORHx_SD46_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SORHx_SD47 (RW) */
#define RBA_REG_PSI5_SORHx_SD47_POS                                        RBA_REG_PSI5_UL(15)
#define RBA_REG_PSI5_SORHx_SD47_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SORHx_SD48 (RW) */
#define RBA_REG_PSI5_SORHx_SD48_POS                                        RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_SORHx_SD48_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SORHx_SD49 (RW) */
#define RBA_REG_PSI5_SORHx_SD49_POS                                        RBA_REG_PSI5_UL(17)
#define RBA_REG_PSI5_SORHx_SD49_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SORHx_SD50 (RW) */
#define RBA_REG_PSI5_SORHx_SD50_POS                                        RBA_REG_PSI5_UL(18)
#define RBA_REG_PSI5_SORHx_SD50_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SORHx_SD51 (RW) */
#define RBA_REG_PSI5_SORHx_SD51_POS                                        RBA_REG_PSI5_UL(19)
#define RBA_REG_PSI5_SORHx_SD51_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SORHx_SD52 (RW) */
#define RBA_REG_PSI5_SORHx_SD52_POS                                        RBA_REG_PSI5_UL(20)
#define RBA_REG_PSI5_SORHx_SD52_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SORHx_SD53 (RW) */
#define RBA_REG_PSI5_SORHx_SD53_POS                                        RBA_REG_PSI5_UL(21)
#define RBA_REG_PSI5_SORHx_SD53_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SORHx_SD54 (RW) */
#define RBA_REG_PSI5_SORHx_SD54_POS                                        RBA_REG_PSI5_UL(22)
#define RBA_REG_PSI5_SORHx_SD54_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SORHx_SD55 (RW) */
#define RBA_REG_PSI5_SORHx_SD55_POS                                        RBA_REG_PSI5_UL(23)
#define RBA_REG_PSI5_SORHx_SD55_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SORHx_SD56 (RW) */
#define RBA_REG_PSI5_SORHx_SD56_POS                                        RBA_REG_PSI5_UL(24)
#define RBA_REG_PSI5_SORHx_SD56_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SORHx_SD57 (RW) */
#define RBA_REG_PSI5_SORHx_SD57_POS                                        RBA_REG_PSI5_UL(25)
#define RBA_REG_PSI5_SORHx_SD57_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SORHx_SD58 (RW) */
#define RBA_REG_PSI5_SORHx_SD58_POS                                        RBA_REG_PSI5_UL(26)
#define RBA_REG_PSI5_SORHx_SD58_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SORHx_SD59 (RW) */
#define RBA_REG_PSI5_SORHx_SD59_POS                                        RBA_REG_PSI5_UL(27)
#define RBA_REG_PSI5_SORHx_SD59_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SORHx_SD60 (RW) */
#define RBA_REG_PSI5_SORHx_SD60_POS                                        RBA_REG_PSI5_UL(28)
#define RBA_REG_PSI5_SORHx_SD60_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SORHx_SD61 (RW) */
#define RBA_REG_PSI5_SORHx_SD61_POS                                        RBA_REG_PSI5_UL(29)
#define RBA_REG_PSI5_SORHx_SD61_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SORHx_SD62 (RW) */
#define RBA_REG_PSI5_SORHx_SD62_POS                                        RBA_REG_PSI5_UL(30)
#define RBA_REG_PSI5_SORHx_SD62_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_SORHx_SD63 (RW) */
#define RBA_REG_PSI5_SORHx_SD63_POS                                        RBA_REG_PSI5_UL(31)
#define RBA_REG_PSI5_SORHx_SD63_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTOV_RSI (RH) */
#define RBA_REG_PSI5_INTOV_RSI_POS                                         RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_INTOV_RSI_LEN                                         RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTOV_RDI (RH) */
#define RBA_REG_PSI5_INTOV_RDI_POS                                         RBA_REG_PSI5_UL(1)
#define RBA_REG_PSI5_INTOV_RDI_LEN                                         RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTOV_RBI (RH) */
#define RBA_REG_PSI5_INTOV_RBI_POS                                         RBA_REG_PSI5_UL(2)
#define RBA_REG_PSI5_INTOV_RBI_LEN                                         RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTOV_TDI (RH) */
#define RBA_REG_PSI5_INTOV_TDI_POS                                         RBA_REG_PSI5_UL(3)
#define RBA_REG_PSI5_INTOV_TDI_LEN                                         RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTOV_TBI (RH) */
#define RBA_REG_PSI5_INTOV_TBI_POS                                         RBA_REG_PSI5_UL(4)
#define RBA_REG_PSI5_INTOV_TBI_LEN                                         RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTOV_ERRI (RH) */
#define RBA_REG_PSI5_INTOV_ERRI_POS                                        RBA_REG_PSI5_UL(5)
#define RBA_REG_PSI5_INTOV_ERRI_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTOV_SDI (RH) */
#define RBA_REG_PSI5_INTOV_SDI_POS                                         RBA_REG_PSI5_UL(6)
#define RBA_REG_PSI5_INTOV_SDI_LEN                                         RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTOV_FWI (RH) */
#define RBA_REG_PSI5_INTOV_FWI_POS                                         RBA_REG_PSI5_UL(7)
#define RBA_REG_PSI5_INTOV_FWI_LEN                                         RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INP0_RSI (rw) */
#define RBA_REG_PSI5_INP0_RSI_POS                                          RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_INP0_RSI_LEN                                          RBA_REG_PSI5_UL(4)

/* RBA_REG_PSI5_INP0_RDI (rw) */
#define RBA_REG_PSI5_INP0_RDI_POS                                          RBA_REG_PSI5_UL(4)
#define RBA_REG_PSI5_INP0_RDI_LEN                                          RBA_REG_PSI5_UL(4)

/* RBA_REG_PSI5_INP0_RBI (rw) */
#define RBA_REG_PSI5_INP0_RBI_POS                                          RBA_REG_PSI5_UL(8)
#define RBA_REG_PSI5_INP0_RBI_LEN                                          RBA_REG_PSI5_UL(4)

/* RBA_REG_PSI5_INP0_TDI (rw) */
#define RBA_REG_PSI5_INP0_TDI_POS                                          RBA_REG_PSI5_UL(12)
#define RBA_REG_PSI5_INP0_TDI_LEN                                          RBA_REG_PSI5_UL(4)

/* RBA_REG_PSI5_INP0_TBI (rw) */
#define RBA_REG_PSI5_INP0_TBI_POS                                          RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_INP0_TBI_LEN                                          RBA_REG_PSI5_UL(4)

/* RBA_REG_PSI5_INP0_ERRI (rw) */
#define RBA_REG_PSI5_INP0_ERRI_POS                                         RBA_REG_PSI5_UL(20)
#define RBA_REG_PSI5_INP0_ERRI_LEN                                         RBA_REG_PSI5_UL(4)

/* RBA_REG_PSI5_INP0_SDI (rw) */
#define RBA_REG_PSI5_INP0_SDI_POS                                          RBA_REG_PSI5_UL(24)
#define RBA_REG_PSI5_INP0_SDI_LEN                                          RBA_REG_PSI5_UL(4)

/* RBA_REG_PSI5_INP0_FWI (rw) */
#define RBA_REG_PSI5_INP0_FWI_POS                                          RBA_REG_PSI5_UL(28)
#define RBA_REG_PSI5_INP0_FWI_LEN                                          RBA_REG_PSI5_UL(4)

/* RBA_REG_PSI5_INP1_RSI (rw) */
#define RBA_REG_PSI5_INP1_RSI_POS                                          RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_INP1_RSI_LEN                                          RBA_REG_PSI5_UL(4)

/* RBA_REG_PSI5_INP1_RDI (rw) */
#define RBA_REG_PSI5_INP1_RDI_POS                                          RBA_REG_PSI5_UL(4)
#define RBA_REG_PSI5_INP1_RDI_LEN                                          RBA_REG_PSI5_UL(4)

/* RBA_REG_PSI5_INP1_RBI (rw) */
#define RBA_REG_PSI5_INP1_RBI_POS                                          RBA_REG_PSI5_UL(8)
#define RBA_REG_PSI5_INP1_RBI_LEN                                          RBA_REG_PSI5_UL(4)

/* RBA_REG_PSI5_INP1_TDI (rw) */
#define RBA_REG_PSI5_INP1_TDI_POS                                          RBA_REG_PSI5_UL(12)
#define RBA_REG_PSI5_INP1_TDI_LEN                                          RBA_REG_PSI5_UL(4)

/* RBA_REG_PSI5_INP1_TBI (rw) */
#define RBA_REG_PSI5_INP1_TBI_POS                                          RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_INP1_TBI_LEN                                          RBA_REG_PSI5_UL(4)

/* RBA_REG_PSI5_INP1_ERRI (rw) */
#define RBA_REG_PSI5_INP1_ERRI_POS                                         RBA_REG_PSI5_UL(20)
#define RBA_REG_PSI5_INP1_ERRI_LEN                                         RBA_REG_PSI5_UL(4)

/* RBA_REG_PSI5_INP1_SDI (rw) */
#define RBA_REG_PSI5_INP1_SDI_POS                                          RBA_REG_PSI5_UL(24)
#define RBA_REG_PSI5_INP1_SDI_LEN                                          RBA_REG_PSI5_UL(4)

/* RBA_REG_PSI5_INP1_FWI (rw) */
#define RBA_REG_PSI5_INP1_FWI_POS                                          RBA_REG_PSI5_UL(28)
#define RBA_REG_PSI5_INP1_FWI_LEN                                          RBA_REG_PSI5_UL(4)

/* RBA_REG_PSI5_INP2_RSI (rw) */
#define RBA_REG_PSI5_INP2_RSI_POS                                          RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_INP2_RSI_LEN                                          RBA_REG_PSI5_UL(4)

/* RBA_REG_PSI5_INP2_RDI (rw) */
#define RBA_REG_PSI5_INP2_RDI_POS                                          RBA_REG_PSI5_UL(4)
#define RBA_REG_PSI5_INP2_RDI_LEN                                          RBA_REG_PSI5_UL(4)

/* RBA_REG_PSI5_INP2_RBI (rw) */
#define RBA_REG_PSI5_INP2_RBI_POS                                          RBA_REG_PSI5_UL(8)
#define RBA_REG_PSI5_INP2_RBI_LEN                                          RBA_REG_PSI5_UL(4)

/* RBA_REG_PSI5_INP2_TDI (rw) */
#define RBA_REG_PSI5_INP2_TDI_POS                                          RBA_REG_PSI5_UL(12)
#define RBA_REG_PSI5_INP2_TDI_LEN                                          RBA_REG_PSI5_UL(4)

/* RBA_REG_PSI5_INP2_TBI (rw) */
#define RBA_REG_PSI5_INP2_TBI_POS                                          RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_INP2_TBI_LEN                                          RBA_REG_PSI5_UL(4)

/* RBA_REG_PSI5_INP2_ERRI (rw) */
#define RBA_REG_PSI5_INP2_ERRI_POS                                         RBA_REG_PSI5_UL(20)
#define RBA_REG_PSI5_INP2_ERRI_LEN                                         RBA_REG_PSI5_UL(4)

/* RBA_REG_PSI5_INP2_SDI (rw) */
#define RBA_REG_PSI5_INP2_SDI_POS                                          RBA_REG_PSI5_UL(24)
#define RBA_REG_PSI5_INP2_SDI_LEN                                          RBA_REG_PSI5_UL(4)

/* RBA_REG_PSI5_INP2_FWI (rw) */
#define RBA_REG_PSI5_INP2_FWI_POS                                          RBA_REG_PSI5_UL(28)
#define RBA_REG_PSI5_INP2_FWI_LEN                                          RBA_REG_PSI5_UL(4)

/* RBA_REG_PSI5_INTSTATAy_RSI (RH) */
#define RBA_REG_PSI5_INTSTATAy_RSI_POS                                     RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_INTSTATAy_RSI_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTSTATAy_RDI (RH) */
#define RBA_REG_PSI5_INTSTATAy_RDI_POS                                     RBA_REG_PSI5_UL(1)
#define RBA_REG_PSI5_INTSTATAy_RDI_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTSTATAy_RBI (RH) */
#define RBA_REG_PSI5_INTSTATAy_RBI_POS                                     RBA_REG_PSI5_UL(2)
#define RBA_REG_PSI5_INTSTATAy_RBI_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTSTATAy_TEI (RH) */
#define RBA_REG_PSI5_INTSTATAy_TEI_POS                                     RBA_REG_PSI5_UL(3)
#define RBA_REG_PSI5_INTSTATAy_TEI_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTSTATAy_NBI (RH) */
#define RBA_REG_PSI5_INTSTATAy_NBI_POS                                     RBA_REG_PSI5_UL(4)
#define RBA_REG_PSI5_INTSTATAy_NBI_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTSTATAy_MEI (RH) */
#define RBA_REG_PSI5_INTSTATAy_MEI_POS                                     RBA_REG_PSI5_UL(5)
#define RBA_REG_PSI5_INTSTATAy_MEI_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTSTATAy_CRCI (RH) */
#define RBA_REG_PSI5_INTSTATAy_CRCI_POS                                    RBA_REG_PSI5_UL(6)
#define RBA_REG_PSI5_INTSTATAy_CRCI_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTSTATAy_FWI (RH) */
#define RBA_REG_PSI5_INTSTATAy_FWI_POS                                     RBA_REG_PSI5_UL(7)
#define RBA_REG_PSI5_INTSTATAy_FWI_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTSTATAy_RUI (RH) */
#define RBA_REG_PSI5_INTSTATAy_RUI_POS                                     RBA_REG_PSI5_UL(8)
#define RBA_REG_PSI5_INTSTATAy_RUI_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTSTATAy_RMI (RH) */
#define RBA_REG_PSI5_INTSTATAy_RMI_POS                                     RBA_REG_PSI5_UL(9)
#define RBA_REG_PSI5_INTSTATAy_RMI_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTSTATAy_TPI (RH) */
#define RBA_REG_PSI5_INTSTATAy_TPI_POS                                     RBA_REG_PSI5_UL(10)
#define RBA_REG_PSI5_INTSTATAy_TPI_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTSTATAy_TPOI (RH) */
#define RBA_REG_PSI5_INTSTATAy_TPOI_POS                                    RBA_REG_PSI5_UL(11)
#define RBA_REG_PSI5_INTSTATAy_TPOI_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTSTATAy_TSI (RH) */
#define RBA_REG_PSI5_INTSTATAy_TSI_POS                                     RBA_REG_PSI5_UL(12)
#define RBA_REG_PSI5_INTSTATAy_TSI_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTSTATAy_TSOI (RH) */
#define RBA_REG_PSI5_INTSTATAy_TSOI_POS                                    RBA_REG_PSI5_UL(13)
#define RBA_REG_PSI5_INTSTATAy_TSOI_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTSTATAy_TOI (RH) */
#define RBA_REG_PSI5_INTSTATAy_TOI_POS                                     RBA_REG_PSI5_UL(14)
#define RBA_REG_PSI5_INTSTATAy_TOI_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTSTATAy_TOOI (RH) */
#define RBA_REG_PSI5_INTSTATAy_TOOI_POS                                    RBA_REG_PSI5_UL(15)
#define RBA_REG_PSI5_INTSTATAy_TOOI_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTSTATAy_NFI (RH) */
#define RBA_REG_PSI5_INTSTATAy_NFI_POS                                     RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_INTSTATAy_NFI_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTSTATBy_WSI0 (RH) */
#define RBA_REG_PSI5_INTSTATBy_WSI0_POS                                    RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_INTSTATBy_WSI0_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTSTATBy_WSI1 (RH) */
#define RBA_REG_PSI5_INTSTATBy_WSI1_POS                                    RBA_REG_PSI5_UL(1)
#define RBA_REG_PSI5_INTSTATBy_WSI1_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTSTATBy_WSI2 (RH) */
#define RBA_REG_PSI5_INTSTATBy_WSI2_POS                                    RBA_REG_PSI5_UL(2)
#define RBA_REG_PSI5_INTSTATBy_WSI2_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTSTATBy_WSI3 (RH) */
#define RBA_REG_PSI5_INTSTATBy_WSI3_POS                                    RBA_REG_PSI5_UL(3)
#define RBA_REG_PSI5_INTSTATBy_WSI3_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTSTATBy_WSI4 (RH) */
#define RBA_REG_PSI5_INTSTATBy_WSI4_POS                                    RBA_REG_PSI5_UL(4)
#define RBA_REG_PSI5_INTSTATBy_WSI4_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTSTATBy_WSI5 (RH) */
#define RBA_REG_PSI5_INTSTATBy_WSI5_POS                                    RBA_REG_PSI5_UL(5)
#define RBA_REG_PSI5_INTSTATBy_WSI5_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTSTATBy_SDI0 (RH) */
#define RBA_REG_PSI5_INTSTATBy_SDI0_POS                                    RBA_REG_PSI5_UL(6)
#define RBA_REG_PSI5_INTSTATBy_SDI0_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTSTATBy_SDI1 (RH) */
#define RBA_REG_PSI5_INTSTATBy_SDI1_POS                                    RBA_REG_PSI5_UL(7)
#define RBA_REG_PSI5_INTSTATBy_SDI1_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTSTATBy_SDI2 (RH) */
#define RBA_REG_PSI5_INTSTATBy_SDI2_POS                                    RBA_REG_PSI5_UL(8)
#define RBA_REG_PSI5_INTSTATBy_SDI2_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTSTATBy_SDI3 (RH) */
#define RBA_REG_PSI5_INTSTATBy_SDI3_POS                                    RBA_REG_PSI5_UL(9)
#define RBA_REG_PSI5_INTSTATBy_SDI3_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTSTATBy_SDI4 (RH) */
#define RBA_REG_PSI5_INTSTATBy_SDI4_POS                                    RBA_REG_PSI5_UL(10)
#define RBA_REG_PSI5_INTSTATBy_SDI4_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTSTATBy_SDI5 (RH) */
#define RBA_REG_PSI5_INTSTATBy_SDI5_POS                                    RBA_REG_PSI5_UL(11)
#define RBA_REG_PSI5_INTSTATBy_SDI5_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTSTATBy_SOI0 (RH) */
#define RBA_REG_PSI5_INTSTATBy_SOI0_POS                                    RBA_REG_PSI5_UL(12)
#define RBA_REG_PSI5_INTSTATBy_SOI0_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTSTATBy_SOI1 (RH) */
#define RBA_REG_PSI5_INTSTATBy_SOI1_POS                                    RBA_REG_PSI5_UL(13)
#define RBA_REG_PSI5_INTSTATBy_SOI1_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTSTATBy_SOI2 (RH) */
#define RBA_REG_PSI5_INTSTATBy_SOI2_POS                                    RBA_REG_PSI5_UL(14)
#define RBA_REG_PSI5_INTSTATBy_SOI2_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTSTATBy_SOI3 (RH) */
#define RBA_REG_PSI5_INTSTATBy_SOI3_POS                                    RBA_REG_PSI5_UL(15)
#define RBA_REG_PSI5_INTSTATBy_SOI3_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTSTATBy_SOI4 (RH) */
#define RBA_REG_PSI5_INTSTATBy_SOI4_POS                                    RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_INTSTATBy_SOI4_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTSTATBy_SOI5 (RH) */
#define RBA_REG_PSI5_INTSTATBy_SOI5_POS                                    RBA_REG_PSI5_UL(17)
#define RBA_REG_PSI5_INTSTATBy_SOI5_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTSTATBy_SCRI0 (RH) */
#define RBA_REG_PSI5_INTSTATBy_SCRI0_POS                                   RBA_REG_PSI5_UL(18)
#define RBA_REG_PSI5_INTSTATBy_SCRI0_LEN                                   RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTSTATBy_SCRI1 (RH) */
#define RBA_REG_PSI5_INTSTATBy_SCRI1_POS                                   RBA_REG_PSI5_UL(19)
#define RBA_REG_PSI5_INTSTATBy_SCRI1_LEN                                   RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTSTATBy_SCRI2 (RH) */
#define RBA_REG_PSI5_INTSTATBy_SCRI2_POS                                   RBA_REG_PSI5_UL(20)
#define RBA_REG_PSI5_INTSTATBy_SCRI2_LEN                                   RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTSTATBy_SCRI3 (RH) */
#define RBA_REG_PSI5_INTSTATBy_SCRI3_POS                                   RBA_REG_PSI5_UL(21)
#define RBA_REG_PSI5_INTSTATBy_SCRI3_LEN                                   RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTSTATBy_SCRI4 (RH) */
#define RBA_REG_PSI5_INTSTATBy_SCRI4_POS                                   RBA_REG_PSI5_UL(22)
#define RBA_REG_PSI5_INTSTATBy_SCRI4_LEN                                   RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTSTATBy_SCRI5 (RH) */
#define RBA_REG_PSI5_INTSTATBy_SCRI5_POS                                   RBA_REG_PSI5_UL(23)
#define RBA_REG_PSI5_INTSTATBy_SCRI5_LEN                                   RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTSETAy_RSI (W) */
#define RBA_REG_PSI5_INTSETAy_RSI_POS                                      RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_INTSETAy_RSI_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTSETAy_RDI (W) */
#define RBA_REG_PSI5_INTSETAy_RDI_POS                                      RBA_REG_PSI5_UL(1)
#define RBA_REG_PSI5_INTSETAy_RDI_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTSETAy_RBI (W) */
#define RBA_REG_PSI5_INTSETAy_RBI_POS                                      RBA_REG_PSI5_UL(2)
#define RBA_REG_PSI5_INTSETAy_RBI_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTSETAy_TEI (W) */
#define RBA_REG_PSI5_INTSETAy_TEI_POS                                      RBA_REG_PSI5_UL(3)
#define RBA_REG_PSI5_INTSETAy_TEI_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTSETAy_NBI (W) */
#define RBA_REG_PSI5_INTSETAy_NBI_POS                                      RBA_REG_PSI5_UL(4)
#define RBA_REG_PSI5_INTSETAy_NBI_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTSETAy_MEI (W) */
#define RBA_REG_PSI5_INTSETAy_MEI_POS                                      RBA_REG_PSI5_UL(5)
#define RBA_REG_PSI5_INTSETAy_MEI_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTSETAy_CRCI (W) */
#define RBA_REG_PSI5_INTSETAy_CRCI_POS                                     RBA_REG_PSI5_UL(6)
#define RBA_REG_PSI5_INTSETAy_CRCI_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTSETAy_FWI (W) */
#define RBA_REG_PSI5_INTSETAy_FWI_POS                                      RBA_REG_PSI5_UL(7)
#define RBA_REG_PSI5_INTSETAy_FWI_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTSETAy_RUI (W) */
#define RBA_REG_PSI5_INTSETAy_RUI_POS                                      RBA_REG_PSI5_UL(8)
#define RBA_REG_PSI5_INTSETAy_RUI_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTSETAy_RMI (W) */
#define RBA_REG_PSI5_INTSETAy_RMI_POS                                      RBA_REG_PSI5_UL(9)
#define RBA_REG_PSI5_INTSETAy_RMI_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTSETAy_TPI (W) */
#define RBA_REG_PSI5_INTSETAy_TPI_POS                                      RBA_REG_PSI5_UL(10)
#define RBA_REG_PSI5_INTSETAy_TPI_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTSETAy_TPOI (W) */
#define RBA_REG_PSI5_INTSETAy_TPOI_POS                                     RBA_REG_PSI5_UL(11)
#define RBA_REG_PSI5_INTSETAy_TPOI_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTSETAy_TSI (W) */
#define RBA_REG_PSI5_INTSETAy_TSI_POS                                      RBA_REG_PSI5_UL(12)
#define RBA_REG_PSI5_INTSETAy_TSI_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTSETAy_TSOI (W) */
#define RBA_REG_PSI5_INTSETAy_TSOI_POS                                     RBA_REG_PSI5_UL(13)
#define RBA_REG_PSI5_INTSETAy_TSOI_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTSETAy_TOI (W) */
#define RBA_REG_PSI5_INTSETAy_TOI_POS                                      RBA_REG_PSI5_UL(14)
#define RBA_REG_PSI5_INTSETAy_TOI_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTSETAy_TOOI (W) */
#define RBA_REG_PSI5_INTSETAy_TOOI_POS                                     RBA_REG_PSI5_UL(15)
#define RBA_REG_PSI5_INTSETAy_TOOI_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTSETAy_NFI (W) */
#define RBA_REG_PSI5_INTSETAy_NFI_POS                                      RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_INTSETAy_NFI_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTSETBy_WSI0 (W) */
#define RBA_REG_PSI5_INTSETBy_WSI0_POS                                     RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_INTSETBy_WSI0_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTSETBy_WSI1 (W) */
#define RBA_REG_PSI5_INTSETBy_WSI1_POS                                     RBA_REG_PSI5_UL(1)
#define RBA_REG_PSI5_INTSETBy_WSI1_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTSETBy_WSI2 (W) */
#define RBA_REG_PSI5_INTSETBy_WSI2_POS                                     RBA_REG_PSI5_UL(2)
#define RBA_REG_PSI5_INTSETBy_WSI2_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTSETBy_WSI3 (W) */
#define RBA_REG_PSI5_INTSETBy_WSI3_POS                                     RBA_REG_PSI5_UL(3)
#define RBA_REG_PSI5_INTSETBy_WSI3_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTSETBy_WSI4 (W) */
#define RBA_REG_PSI5_INTSETBy_WSI4_POS                                     RBA_REG_PSI5_UL(4)
#define RBA_REG_PSI5_INTSETBy_WSI4_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTSETBy_WSI5 (W) */
#define RBA_REG_PSI5_INTSETBy_WSI5_POS                                     RBA_REG_PSI5_UL(5)
#define RBA_REG_PSI5_INTSETBy_WSI5_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTSETBy_SDI0 (W) */
#define RBA_REG_PSI5_INTSETBy_SDI0_POS                                     RBA_REG_PSI5_UL(6)
#define RBA_REG_PSI5_INTSETBy_SDI0_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTSETBy_SDI1 (W) */
#define RBA_REG_PSI5_INTSETBy_SDI1_POS                                     RBA_REG_PSI5_UL(7)
#define RBA_REG_PSI5_INTSETBy_SDI1_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTSETBy_SDI2 (W) */
#define RBA_REG_PSI5_INTSETBy_SDI2_POS                                     RBA_REG_PSI5_UL(8)
#define RBA_REG_PSI5_INTSETBy_SDI2_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTSETBy_SDI3 (W) */
#define RBA_REG_PSI5_INTSETBy_SDI3_POS                                     RBA_REG_PSI5_UL(9)
#define RBA_REG_PSI5_INTSETBy_SDI3_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTSETBy_SDI4 (W) */
#define RBA_REG_PSI5_INTSETBy_SDI4_POS                                     RBA_REG_PSI5_UL(10)
#define RBA_REG_PSI5_INTSETBy_SDI4_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTSETBy_SDI5 (W) */
#define RBA_REG_PSI5_INTSETBy_SDI5_POS                                     RBA_REG_PSI5_UL(11)
#define RBA_REG_PSI5_INTSETBy_SDI5_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTSETBy_SOI0 (W) */
#define RBA_REG_PSI5_INTSETBy_SOI0_POS                                     RBA_REG_PSI5_UL(12)
#define RBA_REG_PSI5_INTSETBy_SOI0_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTSETBy_SOI1 (W) */
#define RBA_REG_PSI5_INTSETBy_SOI1_POS                                     RBA_REG_PSI5_UL(13)
#define RBA_REG_PSI5_INTSETBy_SOI1_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTSETBy_SOI2 (W) */
#define RBA_REG_PSI5_INTSETBy_SOI2_POS                                     RBA_REG_PSI5_UL(14)
#define RBA_REG_PSI5_INTSETBy_SOI2_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTSETBy_SOI3 (W) */
#define RBA_REG_PSI5_INTSETBy_SOI3_POS                                     RBA_REG_PSI5_UL(15)
#define RBA_REG_PSI5_INTSETBy_SOI3_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTSETBy_SOI4 (W) */
#define RBA_REG_PSI5_INTSETBy_SOI4_POS                                     RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_INTSETBy_SOI4_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTSETBy_SOI5 (W) */
#define RBA_REG_PSI5_INTSETBy_SOI5_POS                                     RBA_REG_PSI5_UL(17)
#define RBA_REG_PSI5_INTSETBy_SOI5_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTSETBy_SCRI0 (W) */
#define RBA_REG_PSI5_INTSETBy_SCRI0_POS                                    RBA_REG_PSI5_UL(18)
#define RBA_REG_PSI5_INTSETBy_SCRI0_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTSETBy_SCRI1 (W) */
#define RBA_REG_PSI5_INTSETBy_SCRI1_POS                                    RBA_REG_PSI5_UL(19)
#define RBA_REG_PSI5_INTSETBy_SCRI1_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTSETBy_SCRI2 (W) */
#define RBA_REG_PSI5_INTSETBy_SCRI2_POS                                    RBA_REG_PSI5_UL(20)
#define RBA_REG_PSI5_INTSETBy_SCRI2_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTSETBy_SCRI3 (W) */
#define RBA_REG_PSI5_INTSETBy_SCRI3_POS                                    RBA_REG_PSI5_UL(21)
#define RBA_REG_PSI5_INTSETBy_SCRI3_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTSETBy_SCRI4 (W) */
#define RBA_REG_PSI5_INTSETBy_SCRI4_POS                                    RBA_REG_PSI5_UL(22)
#define RBA_REG_PSI5_INTSETBy_SCRI4_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTSETBy_SCRI5 (W) */
#define RBA_REG_PSI5_INTSETBy_SCRI5_POS                                    RBA_REG_PSI5_UL(23)
#define RBA_REG_PSI5_INTSETBy_SCRI5_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTCLRAy_RSI (W) */
#define RBA_REG_PSI5_INTCLRAy_RSI_POS                                      RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_INTCLRAy_RSI_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTCLRAy_RDI (W) */
#define RBA_REG_PSI5_INTCLRAy_RDI_POS                                      RBA_REG_PSI5_UL(1)
#define RBA_REG_PSI5_INTCLRAy_RDI_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTCLRAy_RBI (W) */
#define RBA_REG_PSI5_INTCLRAy_RBI_POS                                      RBA_REG_PSI5_UL(2)
#define RBA_REG_PSI5_INTCLRAy_RBI_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTCLRAy_TEI (W) */
#define RBA_REG_PSI5_INTCLRAy_TEI_POS                                      RBA_REG_PSI5_UL(3)
#define RBA_REG_PSI5_INTCLRAy_TEI_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTCLRAy_NBI (W) */
#define RBA_REG_PSI5_INTCLRAy_NBI_POS                                      RBA_REG_PSI5_UL(4)
#define RBA_REG_PSI5_INTCLRAy_NBI_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTCLRAy_MEI (W) */
#define RBA_REG_PSI5_INTCLRAy_MEI_POS                                      RBA_REG_PSI5_UL(5)
#define RBA_REG_PSI5_INTCLRAy_MEI_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTCLRAy_CRCI (W) */
#define RBA_REG_PSI5_INTCLRAy_CRCI_POS                                     RBA_REG_PSI5_UL(6)
#define RBA_REG_PSI5_INTCLRAy_CRCI_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTCLRAy_FWI (W) */
#define RBA_REG_PSI5_INTCLRAy_FWI_POS                                      RBA_REG_PSI5_UL(7)
#define RBA_REG_PSI5_INTCLRAy_FWI_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTCLRAy_RUI (W) */
#define RBA_REG_PSI5_INTCLRAy_RUI_POS                                      RBA_REG_PSI5_UL(8)
#define RBA_REG_PSI5_INTCLRAy_RUI_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTCLRAy_RMI (W) */
#define RBA_REG_PSI5_INTCLRAy_RMI_POS                                      RBA_REG_PSI5_UL(9)
#define RBA_REG_PSI5_INTCLRAy_RMI_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTCLRAy_TPI (W) */
#define RBA_REG_PSI5_INTCLRAy_TPI_POS                                      RBA_REG_PSI5_UL(10)
#define RBA_REG_PSI5_INTCLRAy_TPI_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTCLRAy_TPOI (W) */
#define RBA_REG_PSI5_INTCLRAy_TPOI_POS                                     RBA_REG_PSI5_UL(11)
#define RBA_REG_PSI5_INTCLRAy_TPOI_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTCLRAy_TSI (W) */
#define RBA_REG_PSI5_INTCLRAy_TSI_POS                                      RBA_REG_PSI5_UL(12)
#define RBA_REG_PSI5_INTCLRAy_TSI_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTCLRAy_TSOI (W) */
#define RBA_REG_PSI5_INTCLRAy_TSOI_POS                                     RBA_REG_PSI5_UL(13)
#define RBA_REG_PSI5_INTCLRAy_TSOI_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTCLRAy_TOI (W) */
#define RBA_REG_PSI5_INTCLRAy_TOI_POS                                      RBA_REG_PSI5_UL(14)
#define RBA_REG_PSI5_INTCLRAy_TOI_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTCLRAy_TOOI (W) */
#define RBA_REG_PSI5_INTCLRAy_TOOI_POS                                     RBA_REG_PSI5_UL(15)
#define RBA_REG_PSI5_INTCLRAy_TOOI_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTCLRAy_NFI (W) */
#define RBA_REG_PSI5_INTCLRAy_NFI_POS                                      RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_INTCLRAy_NFI_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTCLRBx_WSI0 (W) */
#define RBA_REG_PSI5_INTCLRBy_WSI0_POS                                     RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_INTCLRBy_WSI0_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTCLRBy_WSI1 (W) */
#define RBA_REG_PSI5_INTCLRBy_WSI1_POS                                     RBA_REG_PSI5_UL(1)
#define RBA_REG_PSI5_INTCLRBy_WSI1_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTCLRBy_WSI2 (W) */
#define RBA_REG_PSI5_INTCLRBy_WSI2_POS                                     RBA_REG_PSI5_UL(2)
#define RBA_REG_PSI5_INTCLRBy_WSI2_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTCLRBy_WSI3 (W) */
#define RBA_REG_PSI5_INTCLRBy_WSI3_POS                                     RBA_REG_PSI5_UL(3)
#define RBA_REG_PSI5_INTCLRBy_WSI3_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTCLRBy_WSI4 (W) */
#define RBA_REG_PSI5_INTCLRBy_WSI4_POS                                     RBA_REG_PSI5_UL(4)
#define RBA_REG_PSI5_INTCLRBy_WSI4_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTCLRBy_WSI5 (W) */
#define RBA_REG_PSI5_INTCLRBy_WSI5_POS                                     RBA_REG_PSI5_UL(5)
#define RBA_REG_PSI5_INTCLRBy_WSI5_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTCLRBy_SDI0 (W) */
#define RBA_REG_PSI5_INTCLRBy_SDI0_POS                                     RBA_REG_PSI5_UL(6)
#define RBA_REG_PSI5_INTCLRBy_SDI0_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTCLRBy_SDI1 (W) */
#define RBA_REG_PSI5_INTCLRBy_SDI1_POS                                     RBA_REG_PSI5_UL(7)
#define RBA_REG_PSI5_INTCLRBy_SDI1_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTCLRBy_SDI2 (W) */
#define RBA_REG_PSI5_INTCLRBy_SDI2_POS                                     RBA_REG_PSI5_UL(8)
#define RBA_REG_PSI5_INTCLRBy_SDI2_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTCLRBy_SDI3 (W) */
#define RBA_REG_PSI5_INTCLRBy_SDI3_POS                                     RBA_REG_PSI5_UL(9)
#define RBA_REG_PSI5_INTCLRBy_SDI3_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTCLRBy_SDI4 (W) */
#define RBA_REG_PSI5_INTCLRBy_SDI4_POS                                     RBA_REG_PSI5_UL(10)
#define RBA_REG_PSI5_INTCLRBy_SDI4_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTCLRBy_SDI5 (W) */
#define RBA_REG_PSI5_INTCLRBy_SDI5_POS                                     RBA_REG_PSI5_UL(11)
#define RBA_REG_PSI5_INTCLRBy_SDI5_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTCLRBy_SOI0 (W) */
#define RBA_REG_PSI5_INTCLRBy_SOI0_POS                                     RBA_REG_PSI5_UL(12)
#define RBA_REG_PSI5_INTCLRBy_SOI0_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTCLRBy_SOI1 (W) */
#define RBA_REG_PSI5_INTCLRBy_SOI1_POS                                     RBA_REG_PSI5_UL(13)
#define RBA_REG_PSI5_INTCLRBy_SOI1_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTCLRBy_SOI2 (W) */
#define RBA_REG_PSI5_INTCLRBy_SOI2_POS                                     RBA_REG_PSI5_UL(14)
#define RBA_REG_PSI5_INTCLRBy_SOI2_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTCLRBy_SOI3 (W) */
#define RBA_REG_PSI5_INTCLRBy_SOI3_POS                                     RBA_REG_PSI5_UL(15)
#define RBA_REG_PSI5_INTCLRBy_SOI3_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTCLRBy_SOI4 (W) */
#define RBA_REG_PSI5_INTCLRBy_SOI4_POS                                     RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_INTCLRBy_SOI4_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTCLRBy_SOI5 (W) */
#define RBA_REG_PSI5_INTCLRBy_SOI5_POS                                     RBA_REG_PSI5_UL(17)
#define RBA_REG_PSI5_INTCLRBy_SOI5_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTCLRBy_SCRI0 (W) */
#define RBA_REG_PSI5_INTCLRBy_SCRI0_POS                                    RBA_REG_PSI5_UL(18)
#define RBA_REG_PSI5_INTCLRBy_SCRI0_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTCLRBy_SCRI1 (W) */
#define RBA_REG_PSI5_INTCLRBy_SCRI1_POS                                    RBA_REG_PSI5_UL(19)
#define RBA_REG_PSI5_INTCLRBy_SCRI1_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTCLRBy_SCRI2 (W) */
#define RBA_REG_PSI5_INTCLRBy_SCRI2_POS                                    RBA_REG_PSI5_UL(20)
#define RBA_REG_PSI5_INTCLRBy_SCRI2_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTCLRBy_SCRI3 (W) */
#define RBA_REG_PSI5_INTCLRBy_SCRI3_POS                                    RBA_REG_PSI5_UL(21)
#define RBA_REG_PSI5_INTCLRBy_SCRI3_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTCLRBy_SCRI4 (W) */
#define RBA_REG_PSI5_INTCLRBy_SCRI4_POS                                    RBA_REG_PSI5_UL(22)
#define RBA_REG_PSI5_INTCLRBy_SCRI4_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTCLRBy_SCRI5 (W) */
#define RBA_REG_PSI5_INTCLRBy_SCRI5_POS                                    RBA_REG_PSI5_UL(23)
#define RBA_REG_PSI5_INTCLRBy_SCRI5_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTENAy_RSI (RW) */
#define RBA_REG_PSI5_INTENAy_RSI_POS                                       RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_INTENAy_RSI_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTENAy_RDI (RW) */
#define RBA_REG_PSI5_INTENAy_RDI_POS                                       RBA_REG_PSI5_UL(1)
#define RBA_REG_PSI5_INTENAy_RDI_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTENAy_RBI (RW) */
#define RBA_REG_PSI5_INTENAy_RBI_POS                                       RBA_REG_PSI5_UL(2)
#define RBA_REG_PSI5_INTENAy_RBI_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTENAy_TEI (RW) */
#define RBA_REG_PSI5_INTENAy_TEI_POS                                       RBA_REG_PSI5_UL(3)
#define RBA_REG_PSI5_INTENAy_TEI_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTENAy_NBI (RW) */
#define RBA_REG_PSI5_INTENAy_NBI_POS                                       RBA_REG_PSI5_UL(4)
#define RBA_REG_PSI5_INTENAy_NBI_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTENAy_MEI (RW) */
#define RBA_REG_PSI5_INTENAy_MEI_POS                                       RBA_REG_PSI5_UL(5)
#define RBA_REG_PSI5_INTENAy_MEI_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTENAy_CRCI (RW) */
#define RBA_REG_PSI5_INTENAy_CRCI_POS                                      RBA_REG_PSI5_UL(6)
#define RBA_REG_PSI5_INTENAy_CRCI_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTENAy_FWI (RW) */
#define RBA_REG_PSI5_INTENAy_FWI_POS                                       RBA_REG_PSI5_UL(7)
#define RBA_REG_PSI5_INTENAy_FWI_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTENAy_RUI (RW) */
#define RBA_REG_PSI5_INTENAy_RUI_POS                                       RBA_REG_PSI5_UL(8)
#define RBA_REG_PSI5_INTENAy_RUI_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTENAy_RMI (RW) */
#define RBA_REG_PSI5_INTENAy_RMI_POS                                       RBA_REG_PSI5_UL(9)
#define RBA_REG_PSI5_INTENAy_RMI_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTENAy_TPI (RW) */
#define RBA_REG_PSI5_INTENAy_TPI_POS                                       RBA_REG_PSI5_UL(10)
#define RBA_REG_PSI5_INTENAy_TPI_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTENAy_TPOI (RW) */
#define RBA_REG_PSI5_INTENAy_TPOI_POS                                      RBA_REG_PSI5_UL(11)
#define RBA_REG_PSI5_INTENAy_TPOI_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTENAy_TSI (RW) */
#define RBA_REG_PSI5_INTENAy_TSI_POS                                       RBA_REG_PSI5_UL(12)
#define RBA_REG_PSI5_INTENAy_TSI_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTENAy_TSOI (RW) */
#define RBA_REG_PSI5_INTENAy_TSOI_POS                                      RBA_REG_PSI5_UL(13)
#define RBA_REG_PSI5_INTENAy_TSOI_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTENAy_TOI (RW) */
#define RBA_REG_PSI5_INTENAy_TOI_POS                                       RBA_REG_PSI5_UL(14)
#define RBA_REG_PSI5_INTENAy_TOI_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTENAy_TOOI (RW) */
#define RBA_REG_PSI5_INTENAy_TOOI_POS                                      RBA_REG_PSI5_UL(15)
#define RBA_REG_PSI5_INTENAy_TOOI_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTENAy_NFI (RW) */
#define RBA_REG_PSI5_INTENAy_NFI_POS                                       RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_INTENAy_NFI_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTENBy_WSI0 (RW) */
#define RBA_REG_PSI5_INTENBy_WSI0_POS                                      RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_INTENBy_WSI0_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTENBy_WSI1 (RW) */
#define RBA_REG_PSI5_INTENBy_WSI1_POS                                      RBA_REG_PSI5_UL(1)
#define RBA_REG_PSI5_INTENBy_WSI1_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTENBy_WSI2 (RW) */
#define RBA_REG_PSI5_INTENBy_WSI2_POS                                      RBA_REG_PSI5_UL(2)
#define RBA_REG_PSI5_INTENBy_WSI2_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTENBy_WSI3 (RW) */
#define RBA_REG_PSI5_INTENBy_WSI3_POS                                      RBA_REG_PSI5_UL(3)
#define RBA_REG_PSI5_INTENBy_WSI3_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTENBy_WSI4 (RW) */
#define RBA_REG_PSI5_INTENBy_WSI4_POS                                      RBA_REG_PSI5_UL(4)
#define RBA_REG_PSI5_INTENBy_WSI4_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTENBy_WSI5 (RW) */
#define RBA_REG_PSI5_INTENBy_WSI5_POS                                      RBA_REG_PSI5_UL(5)
#define RBA_REG_PSI5_INTENBy_WSI5_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTENBy_SDI0 (RW) */
#define RBA_REG_PSI5_INTENBy_SDI0_POS                                      RBA_REG_PSI5_UL(6)
#define RBA_REG_PSI5_INTENBy_SDI0_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTENBy_SDI1 (RW) */
#define RBA_REG_PSI5_INTENBy_SDI1_POS                                      RBA_REG_PSI5_UL(7)
#define RBA_REG_PSI5_INTENBy_SDI1_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTENBy_SDI2 (RW) */
#define RBA_REG_PSI5_INTENBy_SDI2_POS                                      RBA_REG_PSI5_UL(8)
#define RBA_REG_PSI5_INTENBy_SDI2_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTENBy_SDI3 (RW) */
#define RBA_REG_PSI5_INTENBy_SDI3_POS                                      RBA_REG_PSI5_UL(9)
#define RBA_REG_PSI5_INTENBy_SDI3_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTENBy_SDI4 (RW) */
#define RBA_REG_PSI5_INTENBy_SDI4_POS                                      RBA_REG_PSI5_UL(10)
#define RBA_REG_PSI5_INTENBy_SDI4_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTENBy_SDI5 (RW) */
#define RBA_REG_PSI5_INTENBy_SDI5_POS                                      RBA_REG_PSI5_UL(11)
#define RBA_REG_PSI5_INTENBy_SDI5_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTENBy_SOI0 (RW) */
#define RBA_REG_PSI5_INTENBy_SOI0_POS                                      RBA_REG_PSI5_UL(12)
#define RBA_REG_PSI5_INTENBy_SOI0_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTENBy_SOI1 (RW) */
#define RBA_REG_PSI5_INTENBy_SOI1_POS                                      RBA_REG_PSI5_UL(13)
#define RBA_REG_PSI5_INTENBy_SOI1_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTENBy_SOI2 (RW) */
#define RBA_REG_PSI5_INTENBy_SOI2_POS                                      RBA_REG_PSI5_UL(14)
#define RBA_REG_PSI5_INTENBy_SOI2_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTENBy_SOI3 (RW) */
#define RBA_REG_PSI5_INTENBy_SOI3_POS                                      RBA_REG_PSI5_UL(15)
#define RBA_REG_PSI5_INTENBy_SOI3_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTENBy_SOI4 (RW) */
#define RBA_REG_PSI5_INTENBy_SOI4_POS                                      RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_INTENBy_SOI4_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTENBy_SOI5 (RW) */
#define RBA_REG_PSI5_INTENBy_SOI5_POS                                      RBA_REG_PSI5_UL(17)
#define RBA_REG_PSI5_INTENBy_SOI5_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTENBy_SCRI0 (RW) */
#define RBA_REG_PSI5_INTENBy_SCRI0_POS                                     RBA_REG_PSI5_UL(18)
#define RBA_REG_PSI5_INTENBy_SCRI0_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTENBy_SCRI1 (RW) */
#define RBA_REG_PSI5_INTENBy_SCRI1_POS                                     RBA_REG_PSI5_UL(19)
#define RBA_REG_PSI5_INTENBy_SCRI1_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTENBy_SCRI2 (RW) */
#define RBA_REG_PSI5_INTENBy_SCRI2_POS                                     RBA_REG_PSI5_UL(20)
#define RBA_REG_PSI5_INTENBy_SCRI2_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTENBy_SCRI3 (RW) */
#define RBA_REG_PSI5_INTENBy_SCRI3_POS                                     RBA_REG_PSI5_UL(21)
#define RBA_REG_PSI5_INTENBy_SCRI3_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTENBy_SCRI4 (RW) */
#define RBA_REG_PSI5_INTENBy_SCRI4_POS                                     RBA_REG_PSI5_UL(22)
#define RBA_REG_PSI5_INTENBy_SCRI4_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_INTENBy_SCRI5 (RW) */
#define RBA_REG_PSI5_INTENBy_SCRI5_POS                                     RBA_REG_PSI5_UL(23)
#define RBA_REG_PSI5_INTENBy_SCRI5_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_OCS_SUS (RW) */
#define RBA_REG_PSI5_OCS_SUS_POS                                           RBA_REG_PSI5_UL(24)
#define RBA_REG_PSI5_OCS_SUS_LEN                                           RBA_REG_PSI5_UL(4)

/* RBA_REG_PSI5_OCS_SUS_P (W) */
#define RBA_REG_PSI5_OCS_SUS_P_POS                                         RBA_REG_PSI5_UL(28)
#define RBA_REG_PSI5_OCS_SUS_P_LEN                                         RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_OCS_SUSSTA (RH) */
#define RBA_REG_PSI5_OCS_SUSSTA_POS                                        RBA_REG_PSI5_UL(29)
#define RBA_REG_PSI5_OCS_SUSSTA_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_ACCEN0_EN0 (rw) */
#define RBA_REG_PSI5_ACCEN0_EN0_POS                                        RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_ACCEN0_EN0_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_ACCEN0_EN1 (rw) */
#define RBA_REG_PSI5_ACCEN0_EN1_POS                                        RBA_REG_PSI5_UL(1)
#define RBA_REG_PSI5_ACCEN0_EN1_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_ACCEN0_EN2 (rw) */
#define RBA_REG_PSI5_ACCEN0_EN2_POS                                        RBA_REG_PSI5_UL(2)
#define RBA_REG_PSI5_ACCEN0_EN2_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_ACCEN0_EN3 (rw) */
#define RBA_REG_PSI5_ACCEN0_EN3_POS                                        RBA_REG_PSI5_UL(3)
#define RBA_REG_PSI5_ACCEN0_EN3_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_ACCEN0_EN4 (rw) */
#define RBA_REG_PSI5_ACCEN0_EN4_POS                                        RBA_REG_PSI5_UL(4)
#define RBA_REG_PSI5_ACCEN0_EN4_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_ACCEN0_EN5 (rw) */
#define RBA_REG_PSI5_ACCEN0_EN5_POS                                        RBA_REG_PSI5_UL(5)
#define RBA_REG_PSI5_ACCEN0_EN5_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_ACCEN0_EN6 (rw) */
#define RBA_REG_PSI5_ACCEN0_EN6_POS                                        RBA_REG_PSI5_UL(6)
#define RBA_REG_PSI5_ACCEN0_EN6_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_ACCEN0_EN7 (rw) */
#define RBA_REG_PSI5_ACCEN0_EN7_POS                                        RBA_REG_PSI5_UL(7)
#define RBA_REG_PSI5_ACCEN0_EN7_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_ACCEN0_EN8 (rw) */
#define RBA_REG_PSI5_ACCEN0_EN8_POS                                        RBA_REG_PSI5_UL(8)
#define RBA_REG_PSI5_ACCEN0_EN8_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_ACCEN0_EN9 (rw) */
#define RBA_REG_PSI5_ACCEN0_EN9_POS                                        RBA_REG_PSI5_UL(9)
#define RBA_REG_PSI5_ACCEN0_EN9_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_ACCEN0_EN10 (rw) */
#define RBA_REG_PSI5_ACCEN0_EN10_POS                                       RBA_REG_PSI5_UL(10)
#define RBA_REG_PSI5_ACCEN0_EN10_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_ACCEN0_EN11 (rw) */
#define RBA_REG_PSI5_ACCEN0_EN11_POS                                       RBA_REG_PSI5_UL(11)
#define RBA_REG_PSI5_ACCEN0_EN11_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_ACCEN0_EN12 (rw) */
#define RBA_REG_PSI5_ACCEN0_EN12_POS                                       RBA_REG_PSI5_UL(12)
#define RBA_REG_PSI5_ACCEN0_EN12_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_ACCEN0_EN13 (rw) */
#define RBA_REG_PSI5_ACCEN0_EN13_POS                                       RBA_REG_PSI5_UL(13)
#define RBA_REG_PSI5_ACCEN0_EN13_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_ACCEN0_EN14 (rw) */
#define RBA_REG_PSI5_ACCEN0_EN14_POS                                       RBA_REG_PSI5_UL(14)
#define RBA_REG_PSI5_ACCEN0_EN14_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_ACCEN0_EN15 (rw) */
#define RBA_REG_PSI5_ACCEN0_EN15_POS                                       RBA_REG_PSI5_UL(15)
#define RBA_REG_PSI5_ACCEN0_EN15_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_ACCEN0_EN16 (rw) */
#define RBA_REG_PSI5_ACCEN0_EN16_POS                                       RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_ACCEN0_EN16_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_ACCEN0_EN17 (rw) */
#define RBA_REG_PSI5_ACCEN0_EN17_POS                                       RBA_REG_PSI5_UL(17)
#define RBA_REG_PSI5_ACCEN0_EN17_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_ACCEN0_EN18 (rw) */
#define RBA_REG_PSI5_ACCEN0_EN18_POS                                       RBA_REG_PSI5_UL(18)
#define RBA_REG_PSI5_ACCEN0_EN18_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_ACCEN0_EN19 (rw) */
#define RBA_REG_PSI5_ACCEN0_EN19_POS                                       RBA_REG_PSI5_UL(19)
#define RBA_REG_PSI5_ACCEN0_EN19_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_ACCEN0_EN20 (rw) */
#define RBA_REG_PSI5_ACCEN0_EN20_POS                                       RBA_REG_PSI5_UL(20)
#define RBA_REG_PSI5_ACCEN0_EN20_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_ACCEN0_EN21 (rw) */
#define RBA_REG_PSI5_ACCEN0_EN21_POS                                       RBA_REG_PSI5_UL(21)
#define RBA_REG_PSI5_ACCEN0_EN21_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_ACCEN0_EN22 (rw) */
#define RBA_REG_PSI5_ACCEN0_EN22_POS                                       RBA_REG_PSI5_UL(22)
#define RBA_REG_PSI5_ACCEN0_EN22_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_ACCEN0_EN23 (rw) */
#define RBA_REG_PSI5_ACCEN0_EN23_POS                                       RBA_REG_PSI5_UL(23)
#define RBA_REG_PSI5_ACCEN0_EN23_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_ACCEN0_EN24 (rw) */
#define RBA_REG_PSI5_ACCEN0_EN24_POS                                       RBA_REG_PSI5_UL(24)
#define RBA_REG_PSI5_ACCEN0_EN24_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_ACCEN0_EN25 (rw) */
#define RBA_REG_PSI5_ACCEN0_EN25_POS                                       RBA_REG_PSI5_UL(25)
#define RBA_REG_PSI5_ACCEN0_EN25_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_ACCEN0_EN26 (rw) */
#define RBA_REG_PSI5_ACCEN0_EN26_POS                                       RBA_REG_PSI5_UL(26)
#define RBA_REG_PSI5_ACCEN0_EN26_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_ACCEN0_EN27 (rw) */
#define RBA_REG_PSI5_ACCEN0_EN27_POS                                       RBA_REG_PSI5_UL(27)
#define RBA_REG_PSI5_ACCEN0_EN27_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_ACCEN0_EN28 (rw) */
#define RBA_REG_PSI5_ACCEN0_EN28_POS                                       RBA_REG_PSI5_UL(28)
#define RBA_REG_PSI5_ACCEN0_EN28_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_ACCEN0_EN29 (rw) */
#define RBA_REG_PSI5_ACCEN0_EN29_POS                                       RBA_REG_PSI5_UL(29)
#define RBA_REG_PSI5_ACCEN0_EN29_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_ACCEN0_EN30 (rw) */
#define RBA_REG_PSI5_ACCEN0_EN30_POS                                       RBA_REG_PSI5_UL(30)
#define RBA_REG_PSI5_ACCEN0_EN30_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_ACCEN0_EN31 (rw) */
#define RBA_REG_PSI5_ACCEN0_EN31_POS                                       RBA_REG_PSI5_UL(31)
#define RBA_REG_PSI5_ACCEN0_EN31_LEN                                       RBA_REG_PSI5_UL(1)
/* RBA_REG_PSI5_KRST0_RST (rwh) */
#define RBA_REG_PSI5_KRST0_RST_POS                                         RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_KRST0_RST_LEN                                         RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_KRST0_RSTSTAT (rh) */
#define RBA_REG_PSI5_KRST0_RSTSTAT_POS                                     RBA_REG_PSI5_UL(1)
#define RBA_REG_PSI5_KRST0_RSTSTAT_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_KRST1_RST (rwh) */
#define RBA_REG_PSI5_KRST1_RST_POS                                         RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_KRST1_RST_LEN                                         RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_KRSTCLR_CLR (W) */
#define RBA_REG_PSI5_KRSTCLR_CLR_POS                                       RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_KRSTCLR_CLR_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RFC0_REP (r) */
#define RBA_REG_PSI5_RFC0_REP_POS                                          RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_RFC0_REP_LEN                                          RBA_REG_PSI5_UL(6)

/* RBA_REG_PSI5_RFC0_WRP (r) */
#define RBA_REG_PSI5_RFC0_WRP_POS                                          RBA_REG_PSI5_UL(8)
#define RBA_REG_PSI5_RFC0_WRP_LEN                                          RBA_REG_PSI5_UL(6)

/* RBA_REG_PSI5_RFC0_FWL (rw) */
#define RBA_REG_PSI5_RFC0_FWL_POS                                          RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_RFC0_FWL_LEN                                          RBA_REG_PSI5_UL(5)

/* RBA_REG_PSI5_RFC0_WRAP (r) */
#define RBA_REG_PSI5_RFC0_WRAP_POS                                         RBA_REG_PSI5_UL(29)
#define RBA_REG_PSI5_RFC0_WRAP_LEN                                         RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RFC0_FRQ (r) */
#define RBA_REG_PSI5_RFC0_FRQ_POS                                          RBA_REG_PSI5_UL(30)
#define RBA_REG_PSI5_RFC0_FRQ_LEN                                          RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RFC0_FLU (w) */
#define RBA_REG_PSI5_RFC0_FLU_POS                                          RBA_REG_PSI5_UL(31)
#define RBA_REG_PSI5_RFC0_FLU_LEN                                          RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RFC1_REP (r) */
#define RBA_REG_PSI5_RFC1_REP_POS                                          RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_RFC1_REP_LEN                                          RBA_REG_PSI5_UL(6)

/* RBA_REG_PSI5_RFC1_WRP (r) */
#define RBA_REG_PSI5_RFC1_WRP_POS                                          RBA_REG_PSI5_UL(8)
#define RBA_REG_PSI5_RFC1_WRP_LEN                                          RBA_REG_PSI5_UL(6)

/* RBA_REG_PSI5_RFC1_FWL (rw) */
#define RBA_REG_PSI5_RFC1_FWL_POS                                          RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_RFC1_FWL_LEN                                          RBA_REG_PSI5_UL(5)

/* RBA_REG_PSI5_RFC1_WRAP (r) */
#define RBA_REG_PSI5_RFC1_WRAP_POS                                         RBA_REG_PSI5_UL(29)
#define RBA_REG_PSI5_RFC1_WRAP_LEN                                         RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RFC1_FRQ (r) */
#define RBA_REG_PSI5_RFC1_FRQ_POS                                          RBA_REG_PSI5_UL(30)
#define RBA_REG_PSI5_RFC1_FRQ_LEN                                          RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RFC1_FLU (w) */
#define RBA_REG_PSI5_RFC1_FLU_POS                                          RBA_REG_PSI5_UL(31)
#define RBA_REG_PSI5_RFC1_FLU_LEN                                          RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RFC2_REP (r) */
#define RBA_REG_PSI5_RFC2_REP_POS                                          RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_RFC2_REP_LEN                                          RBA_REG_PSI5_UL(6)

/* RBA_REG_PSI5_RFC2_WRP (r) */
#define RBA_REG_PSI5_RFC2_WRP_POS                                          RBA_REG_PSI5_UL(8)
#define RBA_REG_PSI5_RFC2_WRP_LEN                                          RBA_REG_PSI5_UL(6)

/* RBA_REG_PSI5_RFC2_FWL (rw) */
#define RBA_REG_PSI5_RFC2_FWL_POS                                          RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_RFC2_FWL_LEN                                          RBA_REG_PSI5_UL(5)

/* RBA_REG_PSI5_RFC2_WRAP (r) */
#define RBA_REG_PSI5_RFC2_WRAP_POS                                         RBA_REG_PSI5_UL(29)
#define RBA_REG_PSI5_RFC2_WRAP_LEN                                         RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RFC2_FRQ (r) */
#define RBA_REG_PSI5_RFC2_FRQ_POS                                          RBA_REG_PSI5_UL(30)
#define RBA_REG_PSI5_RFC2_FRQ_LEN                                          RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RFC2_FLU (w) */
#define RBA_REG_PSI5_RFC2_FLU_POS                                          RBA_REG_PSI5_UL(31)
#define RBA_REG_PSI5_RFC2_FLU_LEN                                          RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDF0_RD (rh) */
#define RBA_REG_PSI5_RDF0_RD_POS                                           RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_RDF0_RD_LEN                                           RBA_REG_PSI5_UL(32)

/* RBA_REG_PSI5_RDF1_RD (rh) */
#define RBA_REG_PSI5_RDF1_RD_POS                                           RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_RDF1_RD_LEN                                           RBA_REG_PSI5_UL(32)

/* RBA_REG_PSI5_RDF2_RD (rh) */
#define RBA_REG_PSI5_RDF2_RD_POS                                           RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_RDF2_RD_LEN                                           RBA_REG_PSI5_UL(32)

/* RBA_REG_PSI5_RSIOV0_RSI0 (rh) */
#define RBA_REG_PSI5_RSIOV0_RSI0_POS                                       RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_RSIOV0_RSI0_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSIOV0_RSI1 (rh) */
#define RBA_REG_PSI5_RSIOV0_RSI1_POS                                       RBA_REG_PSI5_UL(1)
#define RBA_REG_PSI5_RSIOV0_RSI1_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSIOV0_RSI2 (rh) */
#define RBA_REG_PSI5_RSIOV0_RSI2_POS                                       RBA_REG_PSI5_UL(2)
#define RBA_REG_PSI5_RSIOV0_RSI2_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSIOV0_RSI3 (rh) */
#define RBA_REG_PSI5_RSIOV0_RSI3_POS                                       RBA_REG_PSI5_UL(3)
#define RBA_REG_PSI5_RSIOV0_RSI3_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSIOV0_RSI4 (rh) */
#define RBA_REG_PSI5_RSIOV0_RSI4_POS                                       RBA_REG_PSI5_UL(4)
#define RBA_REG_PSI5_RSIOV0_RSI4_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSIOV0_RSI5 (rh) */
#define RBA_REG_PSI5_RSIOV0_RSI5_POS                                       RBA_REG_PSI5_UL(5)
#define RBA_REG_PSI5_RSIOV0_RSI5_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSIOV0_RSI6 (rh) */
#define RBA_REG_PSI5_RSIOV0_RSI6_POS                                       RBA_REG_PSI5_UL(6)
#define RBA_REG_PSI5_RSIOV0_RSI6_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSIOV0_RSI7 (rh) */
#define RBA_REG_PSI5_RSIOV0_RSI7_POS                                       RBA_REG_PSI5_UL(7)
#define RBA_REG_PSI5_RSIOV0_RSI7_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSIOV0_RSI8 (rh) */
#define RBA_REG_PSI5_RSIOV0_RSI8_POS                                       RBA_REG_PSI5_UL(8)
#define RBA_REG_PSI5_RSIOV0_RSI8_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSIOV0_RSI9 (rh) */
#define RBA_REG_PSI5_RSIOV0_RSI9_POS                                       RBA_REG_PSI5_UL(9)
#define RBA_REG_PSI5_RSIOV0_RSI9_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSIOV0_RSI10 (rh) */
#define RBA_REG_PSI5_RSIOV0_RSI10_POS                                      RBA_REG_PSI5_UL(10)
#define RBA_REG_PSI5_RSIOV0_RSI10_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSIOV0_RSI11 (rh) */
#define RBA_REG_PSI5_RSIOV0_RSI11_POS                                      RBA_REG_PSI5_UL(11)
#define RBA_REG_PSI5_RSIOV0_RSI11_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSIOV0_RSI12 (rh) */
#define RBA_REG_PSI5_RSIOV0_RSI12_POS                                      RBA_REG_PSI5_UL(12)
#define RBA_REG_PSI5_RSIOV0_RSI12_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSIOV0_RSI13 (rh) */
#define RBA_REG_PSI5_RSIOV0_RSI13_POS                                      RBA_REG_PSI5_UL(13)
#define RBA_REG_PSI5_RSIOV0_RSI13_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSIOV0_RSI14 (rh) */
#define RBA_REG_PSI5_RSIOV0_RSI14_POS                                      RBA_REG_PSI5_UL(14)
#define RBA_REG_PSI5_RSIOV0_RSI14_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSIOV0_RSI15 (rh) */
#define RBA_REG_PSI5_RSIOV0_RSI15_POS                                      RBA_REG_PSI5_UL(15)
#define RBA_REG_PSI5_RSIOV0_RSI15_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSIOV0_RSI16 (rh) */
#define RBA_REG_PSI5_RSIOV0_RSI16_POS                                      RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_RSIOV0_RSI16_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSIOV0_RSI17 (rh) */
#define RBA_REG_PSI5_RSIOV0_RSI17_POS                                      RBA_REG_PSI5_UL(17)
#define RBA_REG_PSI5_RSIOV0_RSI17_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSIOV0_RSI18 (rh) */
#define RBA_REG_PSI5_RSIOV0_RSI18_POS                                      RBA_REG_PSI5_UL(18)
#define RBA_REG_PSI5_RSIOV0_RSI18_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSIOV0_RSI19 (rh) */
#define RBA_REG_PSI5_RSIOV0_RSI19_POS                                      RBA_REG_PSI5_UL(19)
#define RBA_REG_PSI5_RSIOV0_RSI19_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSIOV0_RSI20 (rh) */
#define RBA_REG_PSI5_RSIOV0_RSI20_POS                                      RBA_REG_PSI5_UL(20)
#define RBA_REG_PSI5_RSIOV0_RSI20_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSIOV0_RSI21 (rh) */
#define RBA_REG_PSI5_RSIOV0_RSI21_POS                                      RBA_REG_PSI5_UL(21)
#define RBA_REG_PSI5_RSIOV0_RSI21_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSIOV0_RSI22 (rh) */
#define RBA_REG_PSI5_RSIOV0_RSI22_POS                                      RBA_REG_PSI5_UL(22)
#define RBA_REG_PSI5_RSIOV0_RSI22_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSIOV0_RSI23 (rh) */
#define RBA_REG_PSI5_RSIOV0_RSI23_POS                                      RBA_REG_PSI5_UL(23)
#define RBA_REG_PSI5_RSIOV0_RSI23_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSIOV0_RSI24 (rh) */
#define RBA_REG_PSI5_RSIOV0_RSI24_POS                                      RBA_REG_PSI5_UL(24)
#define RBA_REG_PSI5_RSIOV0_RSI24_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSIOV0_RSI25 (rh) */
#define RBA_REG_PSI5_RSIOV0_RSI25_POS                                      RBA_REG_PSI5_UL(25)
#define RBA_REG_PSI5_RSIOV0_RSI25_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSIOV0_RSI26 (rh) */
#define RBA_REG_PSI5_RSIOV0_RSI26_POS                                      RBA_REG_PSI5_UL(26)
#define RBA_REG_PSI5_RSIOV0_RSI26_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSIOV0_RSI27 (rh) */
#define RBA_REG_PSI5_RSIOV0_RSI27_POS                                      RBA_REG_PSI5_UL(27)
#define RBA_REG_PSI5_RSIOV0_RSI27_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSIOV0_RSI28 (rh) */
#define RBA_REG_PSI5_RSIOV0_RSI28_POS                                      RBA_REG_PSI5_UL(28)
#define RBA_REG_PSI5_RSIOV0_RSI28_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSIOV0_RSI29 (rh) */
#define RBA_REG_PSI5_RSIOV0_RSI29_POS                                      RBA_REG_PSI5_UL(29)
#define RBA_REG_PSI5_RSIOV0_RSI29_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSIOV0_RSI30 (rh) */
#define RBA_REG_PSI5_RSIOV0_RSI30_POS                                      RBA_REG_PSI5_UL(30)
#define RBA_REG_PSI5_RSIOV0_RSI30_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSIOV0_RSI31 (rh) */
#define RBA_REG_PSI5_RSIOV0_RSI31_POS                                      RBA_REG_PSI5_UL(31)
#define RBA_REG_PSI5_RSIOV0_RSI31_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSIOV1_RSI0 (rh) */
#define RBA_REG_PSI5_RSIOV1_RSI0_POS                                       RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_RSIOV1_RSI0_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSIOV1_RSI1 (rh) */
#define RBA_REG_PSI5_RSIOV1_RSI1_POS                                       RBA_REG_PSI5_UL(1)
#define RBA_REG_PSI5_RSIOV1_RSI1_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSIOV1_RSI2 (rh) */
#define RBA_REG_PSI5_RSIOV1_RSI2_POS                                       RBA_REG_PSI5_UL(2)
#define RBA_REG_PSI5_RSIOV1_RSI2_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSIOV1_RSI3 (rh) */
#define RBA_REG_PSI5_RSIOV1_RSI3_POS                                       RBA_REG_PSI5_UL(3)
#define RBA_REG_PSI5_RSIOV1_RSI3_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSIOV1_RSI4 (rh) */
#define RBA_REG_PSI5_RSIOV1_RSI4_POS                                       RBA_REG_PSI5_UL(4)
#define RBA_REG_PSI5_RSIOV1_RSI4_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSIOV1_RSI5 (rh) */
#define RBA_REG_PSI5_RSIOV1_RSI5_POS                                       RBA_REG_PSI5_UL(5)
#define RBA_REG_PSI5_RSIOV1_RSI5_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSIOV1_RSI6 (rh) */
#define RBA_REG_PSI5_RSIOV1_RSI6_POS                                       RBA_REG_PSI5_UL(6)
#define RBA_REG_PSI5_RSIOV1_RSI6_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSIOV1_RSI7 (rh) */
#define RBA_REG_PSI5_RSIOV1_RSI7_POS                                       RBA_REG_PSI5_UL(7)
#define RBA_REG_PSI5_RSIOV1_RSI7_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSIOV1_RSI8 (rh) */
#define RBA_REG_PSI5_RSIOV1_RSI8_POS                                       RBA_REG_PSI5_UL(8)
#define RBA_REG_PSI5_RSIOV1_RSI8_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSIOV1_RSI9 (rh) */
#define RBA_REG_PSI5_RSIOV1_RSI9_POS                                       RBA_REG_PSI5_UL(9)
#define RBA_REG_PSI5_RSIOV1_RSI9_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSIOV1_RSI10 (rh) */
#define RBA_REG_PSI5_RSIOV1_RSI10_POS                                      RBA_REG_PSI5_UL(10)
#define RBA_REG_PSI5_RSIOV1_RSI10_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSIOV1_RSI11 (rh) */
#define RBA_REG_PSI5_RSIOV1_RSI11_POS                                      RBA_REG_PSI5_UL(11)
#define RBA_REG_PSI5_RSIOV1_RSI11_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSIOV1_RSI12 (rh) */
#define RBA_REG_PSI5_RSIOV1_RSI12_POS                                      RBA_REG_PSI5_UL(12)
#define RBA_REG_PSI5_RSIOV1_RSI12_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSIOV1_RSI13 (rh) */
#define RBA_REG_PSI5_RSIOV1_RSI13_POS                                      RBA_REG_PSI5_UL(13)
#define RBA_REG_PSI5_RSIOV1_RSI13_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSIOV1_RSI14 (rh) */
#define RBA_REG_PSI5_RSIOV1_RSI14_POS                                      RBA_REG_PSI5_UL(14)
#define RBA_REG_PSI5_RSIOV1_RSI14_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSIOV1_RSI15 (rh) */
#define RBA_REG_PSI5_RSIOV1_RSI15_POS                                      RBA_REG_PSI5_UL(15)
#define RBA_REG_PSI5_RSIOV1_RSI15_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSIOV1_RSI16 (rh) */
#define RBA_REG_PSI5_RSIOV1_RSI16_POS                                      RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_RSIOV1_RSI16_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSIOV1_RSI17 (rh) */
#define RBA_REG_PSI5_RSIOV1_RSI17_POS                                      RBA_REG_PSI5_UL(17)
#define RBA_REG_PSI5_RSIOV1_RSI17_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSIOV1_RSI18 (rh) */
#define RBA_REG_PSI5_RSIOV1_RSI18_POS                                      RBA_REG_PSI5_UL(18)
#define RBA_REG_PSI5_RSIOV1_RSI18_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSIOV1_RSI19 (rh) */
#define RBA_REG_PSI5_RSIOV1_RSI19_POS                                      RBA_REG_PSI5_UL(19)
#define RBA_REG_PSI5_RSIOV1_RSI19_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSIOV1_RSI20 (rh) */
#define RBA_REG_PSI5_RSIOV1_RSI20_POS                                      RBA_REG_PSI5_UL(20)
#define RBA_REG_PSI5_RSIOV1_RSI20_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSIOV1_RSI21 (rh) */
#define RBA_REG_PSI5_RSIOV1_RSI21_POS                                      RBA_REG_PSI5_UL(21)
#define RBA_REG_PSI5_RSIOV1_RSI21_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSIOV1_RSI22 (rh) */
#define RBA_REG_PSI5_RSIOV1_RSI22_POS                                      RBA_REG_PSI5_UL(22)
#define RBA_REG_PSI5_RSIOV1_RSI22_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSIOV1_RSI23 (rh) */
#define RBA_REG_PSI5_RSIOV1_RSI23_POS                                      RBA_REG_PSI5_UL(23)
#define RBA_REG_PSI5_RSIOV1_RSI23_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSIOV1_RSI24 (rh) */
#define RBA_REG_PSI5_RSIOV1_RSI24_POS                                      RBA_REG_PSI5_UL(24)
#define RBA_REG_PSI5_RSIOV1_RSI24_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSIOV1_RSI25 (rh) */
#define RBA_REG_PSI5_RSIOV1_RSI25_POS                                      RBA_REG_PSI5_UL(25)
#define RBA_REG_PSI5_RSIOV1_RSI25_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSIOV1_RSI26 (rh) */
#define RBA_REG_PSI5_RSIOV1_RSI26_POS                                      RBA_REG_PSI5_UL(26)
#define RBA_REG_PSI5_RSIOV1_RSI26_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSIOV1_RSI27 (rh) */
#define RBA_REG_PSI5_RSIOV1_RSI27_POS                                      RBA_REG_PSI5_UL(27)
#define RBA_REG_PSI5_RSIOV1_RSI27_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSIOV1_RSI28 (rh) */
#define RBA_REG_PSI5_RSIOV1_RSI28_POS                                      RBA_REG_PSI5_UL(28)
#define RBA_REG_PSI5_RSIOV1_RSI28_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSIOV1_RSI29 (rh) */
#define RBA_REG_PSI5_RSIOV1_RSI29_POS                                      RBA_REG_PSI5_UL(29)
#define RBA_REG_PSI5_RSIOV1_RSI29_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSIOV1_RSI30 (rh) */
#define RBA_REG_PSI5_RSIOV1_RSI30_POS                                      RBA_REG_PSI5_UL(30)
#define RBA_REG_PSI5_RSIOV1_RSI30_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSIOV1_RSI31 (rh) */
#define RBA_REG_PSI5_RSIOV1_RSI31_POS                                      RBA_REG_PSI5_UL(31)
#define RBA_REG_PSI5_RSIOV1_RSI31_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSIOV2_RSI0 (rh) */
#define RBA_REG_PSI5_RSIOV2_RSI0_POS                                       RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_RSIOV2_RSI0_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSIOV2_RSI1 (rh) */
#define RBA_REG_PSI5_RSIOV2_RSI1_POS                                       RBA_REG_PSI5_UL(1)
#define RBA_REG_PSI5_RSIOV2_RSI1_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSIOV2_RSI2 (rh) */
#define RBA_REG_PSI5_RSIOV2_RSI2_POS                                       RBA_REG_PSI5_UL(2)
#define RBA_REG_PSI5_RSIOV2_RSI2_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSIOV2_RSI3 (rh) */
#define RBA_REG_PSI5_RSIOV2_RSI3_POS                                       RBA_REG_PSI5_UL(3)
#define RBA_REG_PSI5_RSIOV2_RSI3_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSIOV2_RSI4 (rh) */
#define RBA_REG_PSI5_RSIOV2_RSI4_POS                                       RBA_REG_PSI5_UL(4)
#define RBA_REG_PSI5_RSIOV2_RSI4_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSIOV2_RSI5 (rh) */
#define RBA_REG_PSI5_RSIOV2_RSI5_POS                                       RBA_REG_PSI5_UL(5)
#define RBA_REG_PSI5_RSIOV2_RSI5_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSIOV2_RSI6 (rh) */
#define RBA_REG_PSI5_RSIOV2_RSI6_POS                                       RBA_REG_PSI5_UL(6)
#define RBA_REG_PSI5_RSIOV2_RSI6_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSIOV2_RSI7 (rh) */
#define RBA_REG_PSI5_RSIOV2_RSI7_POS                                       RBA_REG_PSI5_UL(7)
#define RBA_REG_PSI5_RSIOV2_RSI7_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSIOV2_RSI8 (rh) */
#define RBA_REG_PSI5_RSIOV2_RSI8_POS                                       RBA_REG_PSI5_UL(8)
#define RBA_REG_PSI5_RSIOV2_RSI8_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSIOV2_RSI9 (rh) */
#define RBA_REG_PSI5_RSIOV2_RSI9_POS                                       RBA_REG_PSI5_UL(9)
#define RBA_REG_PSI5_RSIOV2_RSI9_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSIOV2_RSI10 (rh) */
#define RBA_REG_PSI5_RSIOV2_RSI10_POS                                      RBA_REG_PSI5_UL(10)
#define RBA_REG_PSI5_RSIOV2_RSI10_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSIOV2_RSI11 (rh) */
#define RBA_REG_PSI5_RSIOV2_RSI11_POS                                      RBA_REG_PSI5_UL(11)
#define RBA_REG_PSI5_RSIOV2_RSI11_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSIOV2_RSI12 (rh) */
#define RBA_REG_PSI5_RSIOV2_RSI12_POS                                      RBA_REG_PSI5_UL(12)
#define RBA_REG_PSI5_RSIOV2_RSI12_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSIOV2_RSI13 (rh) */
#define RBA_REG_PSI5_RSIOV2_RSI13_POS                                      RBA_REG_PSI5_UL(13)
#define RBA_REG_PSI5_RSIOV2_RSI13_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSIOV2_RSI14 (rh) */
#define RBA_REG_PSI5_RSIOV2_RSI14_POS                                      RBA_REG_PSI5_UL(14)
#define RBA_REG_PSI5_RSIOV2_RSI14_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSIOV2_RSI15 (rh) */
#define RBA_REG_PSI5_RSIOV2_RSI15_POS                                      RBA_REG_PSI5_UL(15)
#define RBA_REG_PSI5_RSIOV2_RSI15_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSIOV2_RSI16 (rh) */
#define RBA_REG_PSI5_RSIOV2_RSI16_POS                                      RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_RSIOV2_RSI16_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSIOV2_RSI17 (rh) */
#define RBA_REG_PSI5_RSIOV2_RSI17_POS                                      RBA_REG_PSI5_UL(17)
#define RBA_REG_PSI5_RSIOV2_RSI17_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSIOV2_RSI18 (rh) */
#define RBA_REG_PSI5_RSIOV2_RSI18_POS                                      RBA_REG_PSI5_UL(18)
#define RBA_REG_PSI5_RSIOV2_RSI18_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSIOV2_RSI19 (rh) */
#define RBA_REG_PSI5_RSIOV2_RSI19_POS                                      RBA_REG_PSI5_UL(19)
#define RBA_REG_PSI5_RSIOV2_RSI19_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSIOV2_RSI20 (rh) */
#define RBA_REG_PSI5_RSIOV2_RSI20_POS                                      RBA_REG_PSI5_UL(20)
#define RBA_REG_PSI5_RSIOV2_RSI20_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSIOV2_RSI21 (rh) */
#define RBA_REG_PSI5_RSIOV2_RSI21_POS                                      RBA_REG_PSI5_UL(21)
#define RBA_REG_PSI5_RSIOV2_RSI21_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSIOV2_RSI22 (rh) */
#define RBA_REG_PSI5_RSIOV2_RSI22_POS                                      RBA_REG_PSI5_UL(22)
#define RBA_REG_PSI5_RSIOV2_RSI22_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSIOV2_RSI23 (rh) */
#define RBA_REG_PSI5_RSIOV2_RSI23_POS                                      RBA_REG_PSI5_UL(23)
#define RBA_REG_PSI5_RSIOV2_RSI23_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSIOV2_RSI24 (rh) */
#define RBA_REG_PSI5_RSIOV2_RSI24_POS                                      RBA_REG_PSI5_UL(24)
#define RBA_REG_PSI5_RSIOV2_RSI24_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSIOV2_RSI25 (rh) */
#define RBA_REG_PSI5_RSIOV2_RSI25_POS                                      RBA_REG_PSI5_UL(25)
#define RBA_REG_PSI5_RSIOV2_RSI25_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSIOV2_RSI26 (rh) */
#define RBA_REG_PSI5_RSIOV2_RSI26_POS                                      RBA_REG_PSI5_UL(26)
#define RBA_REG_PSI5_RSIOV2_RSI26_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSIOV2_RSI27 (rh) */
#define RBA_REG_PSI5_RSIOV2_RSI27_POS                                      RBA_REG_PSI5_UL(27)
#define RBA_REG_PSI5_RSIOV2_RSI27_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSIOV2_RSI28 (rh) */
#define RBA_REG_PSI5_RSIOV2_RSI28_POS                                      RBA_REG_PSI5_UL(28)
#define RBA_REG_PSI5_RSIOV2_RSI28_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSIOV2_RSI29 (rh) */
#define RBA_REG_PSI5_RSIOV2_RSI29_POS                                      RBA_REG_PSI5_UL(29)
#define RBA_REG_PSI5_RSIOV2_RSI29_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSIOV2_RSI30 (rh) */
#define RBA_REG_PSI5_RSIOV2_RSI30_POS                                      RBA_REG_PSI5_UL(30)
#define RBA_REG_PSI5_RSIOV2_RSI30_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSIOV2_RSI31 (rh) */
#define RBA_REG_PSI5_RSIOV2_RSI31_POS                                      RBA_REG_PSI5_UL(31)
#define RBA_REG_PSI5_RSIOV2_RSI31_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMIOV0_RMI0 (rh) */
#define RBA_REG_PSI5_RMIOV0_RMI0_POS                                       RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_RMIOV0_RMI0_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMIOV0_RMI1 (rh) */
#define RBA_REG_PSI5_RMIOV0_RMI1_POS                                       RBA_REG_PSI5_UL(1)
#define RBA_REG_PSI5_RMIOV0_RMI1_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMIOV0_RMI2 (rh) */
#define RBA_REG_PSI5_RMIOV0_RMI2_POS                                       RBA_REG_PSI5_UL(2)
#define RBA_REG_PSI5_RMIOV0_RMI2_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMIOV0_RMI3 (rh) */
#define RBA_REG_PSI5_RMIOV0_RMI3_POS                                       RBA_REG_PSI5_UL(3)
#define RBA_REG_PSI5_RMIOV0_RMI3_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMIOV0_RMI4 (rh) */
#define RBA_REG_PSI5_RMIOV0_RMI4_POS                                       RBA_REG_PSI5_UL(4)
#define RBA_REG_PSI5_RMIOV0_RMI4_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMIOV0_RMI5 (rh) */
#define RBA_REG_PSI5_RMIOV0_RMI5_POS                                       RBA_REG_PSI5_UL(5)
#define RBA_REG_PSI5_RMIOV0_RMI5_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMIOV0_RMI6 (rh) */
#define RBA_REG_PSI5_RMIOV0_RMI6_POS                                       RBA_REG_PSI5_UL(6)
#define RBA_REG_PSI5_RMIOV0_RMI6_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMIOV0_RMI7 (rh) */
#define RBA_REG_PSI5_RMIOV0_RMI7_POS                                       RBA_REG_PSI5_UL(7)
#define RBA_REG_PSI5_RMIOV0_RMI7_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMIOV0_RMI8 (rh) */
#define RBA_REG_PSI5_RMIOV0_RMI8_POS                                       RBA_REG_PSI5_UL(8)
#define RBA_REG_PSI5_RMIOV0_RMI8_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMIOV0_RMI9 (rh) */
#define RBA_REG_PSI5_RMIOV0_RMI9_POS                                       RBA_REG_PSI5_UL(9)
#define RBA_REG_PSI5_RMIOV0_RMI9_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMIOV0_RMI10 (rh) */
#define RBA_REG_PSI5_RMIOV0_RMI10_POS                                      RBA_REG_PSI5_UL(10)
#define RBA_REG_PSI5_RMIOV0_RMI10_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMIOV0_RMI11 (rh) */
#define RBA_REG_PSI5_RMIOV0_RMI11_POS                                      RBA_REG_PSI5_UL(11)
#define RBA_REG_PSI5_RMIOV0_RMI11_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMIOV0_RMI12 (rh) */
#define RBA_REG_PSI5_RMIOV0_RMI12_POS                                      RBA_REG_PSI5_UL(12)
#define RBA_REG_PSI5_RMIOV0_RMI12_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMIOV0_RMI13 (rh) */
#define RBA_REG_PSI5_RMIOV0_RMI13_POS                                      RBA_REG_PSI5_UL(13)
#define RBA_REG_PSI5_RMIOV0_RMI13_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMIOV0_RMI14 (rh) */
#define RBA_REG_PSI5_RMIOV0_RMI14_POS                                      RBA_REG_PSI5_UL(14)
#define RBA_REG_PSI5_RMIOV0_RMI14_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMIOV0_RMI15 (rh) */
#define RBA_REG_PSI5_RMIOV0_RMI15_POS                                      RBA_REG_PSI5_UL(15)
#define RBA_REG_PSI5_RMIOV0_RMI15_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMIOV0_RMI16 (rh) */
#define RBA_REG_PSI5_RMIOV0_RMI16_POS                                      RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_RMIOV0_RMI16_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMIOV0_RMI17 (rh) */
#define RBA_REG_PSI5_RMIOV0_RMI17_POS                                      RBA_REG_PSI5_UL(17)
#define RBA_REG_PSI5_RMIOV0_RMI17_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMIOV0_RMI18 (rh) */
#define RBA_REG_PSI5_RMIOV0_RMI18_POS                                      RBA_REG_PSI5_UL(18)
#define RBA_REG_PSI5_RMIOV0_RMI18_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMIOV0_RMI19 (rh) */
#define RBA_REG_PSI5_RMIOV0_RMI19_POS                                      RBA_REG_PSI5_UL(19)
#define RBA_REG_PSI5_RMIOV0_RMI19_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMIOV0_RMI20 (rh) */
#define RBA_REG_PSI5_RMIOV0_RMI20_POS                                      RBA_REG_PSI5_UL(20)
#define RBA_REG_PSI5_RMIOV0_RMI20_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMIOV0_RMI21 (rh) */
#define RBA_REG_PSI5_RMIOV0_RMI21_POS                                      RBA_REG_PSI5_UL(21)
#define RBA_REG_PSI5_RMIOV0_RMI21_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMIOV0_RMI22 (rh) */
#define RBA_REG_PSI5_RMIOV0_RMI22_POS                                      RBA_REG_PSI5_UL(22)
#define RBA_REG_PSI5_RMIOV0_RMI22_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMIOV0_RMI23 (rh) */
#define RBA_REG_PSI5_RMIOV0_RMI23_POS                                      RBA_REG_PSI5_UL(23)
#define RBA_REG_PSI5_RMIOV0_RMI23_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMIOV0_RMI24 (rh) */
#define RBA_REG_PSI5_RMIOV0_RMI24_POS                                      RBA_REG_PSI5_UL(24)
#define RBA_REG_PSI5_RMIOV0_RMI24_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMIOV0_RMI25 (rh) */
#define RBA_REG_PSI5_RMIOV0_RMI25_POS                                      RBA_REG_PSI5_UL(25)
#define RBA_REG_PSI5_RMIOV0_RMI25_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMIOV0_RMI26 (rh) */
#define RBA_REG_PSI5_RMIOV0_RMI26_POS                                      RBA_REG_PSI5_UL(26)
#define RBA_REG_PSI5_RMIOV0_RMI26_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMIOV0_RMI27 (rh) */
#define RBA_REG_PSI5_RMIOV0_RMI27_POS                                      RBA_REG_PSI5_UL(27)
#define RBA_REG_PSI5_RMIOV0_RMI27_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMIOV0_RMI28 (rh) */
#define RBA_REG_PSI5_RMIOV0_RMI28_POS                                      RBA_REG_PSI5_UL(28)
#define RBA_REG_PSI5_RMIOV0_RMI28_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMIOV0_RMI29 (rh) */
#define RBA_REG_PSI5_RMIOV0_RMI29_POS                                      RBA_REG_PSI5_UL(29)
#define RBA_REG_PSI5_RMIOV0_RMI29_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMIOV0_RMI30 (rh) */
#define RBA_REG_PSI5_RMIOV0_RMI30_POS                                      RBA_REG_PSI5_UL(30)
#define RBA_REG_PSI5_RMIOV0_RMI30_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMIOV0_RMI31 (rh) */
#define RBA_REG_PSI5_RMIOV0_RMI31_POS                                      RBA_REG_PSI5_UL(31)
#define RBA_REG_PSI5_RMIOV0_RMI31_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMIOV1_RMI0 (rh) */
#define RBA_REG_PSI5_RMIOV1_RMI0_POS                                       RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_RMIOV1_RMI0_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMIOV1_RMI1 (rh) */
#define RBA_REG_PSI5_RMIOV1_RMI1_POS                                       RBA_REG_PSI5_UL(1)
#define RBA_REG_PSI5_RMIOV1_RMI1_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMIOV1_RMI2 (rh) */
#define RBA_REG_PSI5_RMIOV1_RMI2_POS                                       RBA_REG_PSI5_UL(2)
#define RBA_REG_PSI5_RMIOV1_RMI2_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMIOV1_RMI3 (rh) */
#define RBA_REG_PSI5_RMIOV1_RMI3_POS                                       RBA_REG_PSI5_UL(3)
#define RBA_REG_PSI5_RMIOV1_RMI3_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMIOV1_RMI4 (rh) */
#define RBA_REG_PSI5_RMIOV1_RMI4_POS                                       RBA_REG_PSI5_UL(4)
#define RBA_REG_PSI5_RMIOV1_RMI4_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMIOV1_RMI5 (rh) */
#define RBA_REG_PSI5_RMIOV1_RMI5_POS                                       RBA_REG_PSI5_UL(5)
#define RBA_REG_PSI5_RMIOV1_RMI5_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMIOV1_RMI6 (rh) */
#define RBA_REG_PSI5_RMIOV1_RMI6_POS                                       RBA_REG_PSI5_UL(6)
#define RBA_REG_PSI5_RMIOV1_RMI6_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMIOV1_RMI7 (rh) */
#define RBA_REG_PSI5_RMIOV1_RMI7_POS                                       RBA_REG_PSI5_UL(7)
#define RBA_REG_PSI5_RMIOV1_RMI7_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMIOV1_RMI8 (rh) */
#define RBA_REG_PSI5_RMIOV1_RMI8_POS                                       RBA_REG_PSI5_UL(8)
#define RBA_REG_PSI5_RMIOV1_RMI8_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMIOV1_RMI9 (rh) */
#define RBA_REG_PSI5_RMIOV1_RMI9_POS                                       RBA_REG_PSI5_UL(9)
#define RBA_REG_PSI5_RMIOV1_RMI9_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMIOV1_RMI10 (rh) */
#define RBA_REG_PSI5_RMIOV1_RMI10_POS                                      RBA_REG_PSI5_UL(10)
#define RBA_REG_PSI5_RMIOV1_RMI10_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMIOV1_RMI11 (rh) */
#define RBA_REG_PSI5_RMIOV1_RMI11_POS                                      RBA_REG_PSI5_UL(11)
#define RBA_REG_PSI5_RMIOV1_RMI11_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMIOV1_RMI12 (rh) */
#define RBA_REG_PSI5_RMIOV1_RMI12_POS                                      RBA_REG_PSI5_UL(12)
#define RBA_REG_PSI5_RMIOV1_RMI12_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMIOV1_RMI13 (rh) */
#define RBA_REG_PSI5_RMIOV1_RMI13_POS                                      RBA_REG_PSI5_UL(13)
#define RBA_REG_PSI5_RMIOV1_RMI13_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMIOV1_RMI14 (rh) */
#define RBA_REG_PSI5_RMIOV1_RMI14_POS                                      RBA_REG_PSI5_UL(14)
#define RBA_REG_PSI5_RMIOV1_RMI14_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMIOV1_RMI15 (rh) */
#define RBA_REG_PSI5_RMIOV1_RMI15_POS                                      RBA_REG_PSI5_UL(15)
#define RBA_REG_PSI5_RMIOV1_RMI15_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMIOV1_RMI16 (rh) */
#define RBA_REG_PSI5_RMIOV1_RMI16_POS                                      RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_RMIOV1_RMI16_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMIOV1_RMI17 (rh) */
#define RBA_REG_PSI5_RMIOV1_RMI17_POS                                      RBA_REG_PSI5_UL(17)
#define RBA_REG_PSI5_RMIOV1_RMI17_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMIOV1_RMI18 (rh) */
#define RBA_REG_PSI5_RMIOV1_RMI18_POS                                      RBA_REG_PSI5_UL(18)
#define RBA_REG_PSI5_RMIOV1_RMI18_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMIOV1_RMI19 (rh) */
#define RBA_REG_PSI5_RMIOV1_RMI19_POS                                      RBA_REG_PSI5_UL(19)
#define RBA_REG_PSI5_RMIOV1_RMI19_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMIOV1_RMI20 (rh) */
#define RBA_REG_PSI5_RMIOV1_RMI20_POS                                      RBA_REG_PSI5_UL(20)
#define RBA_REG_PSI5_RMIOV1_RMI20_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMIOV1_RMI21 (rh) */
#define RBA_REG_PSI5_RMIOV1_RMI21_POS                                      RBA_REG_PSI5_UL(21)
#define RBA_REG_PSI5_RMIOV1_RMI21_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMIOV1_RMI22 (rh) */
#define RBA_REG_PSI5_RMIOV1_RMI22_POS                                      RBA_REG_PSI5_UL(22)
#define RBA_REG_PSI5_RMIOV1_RMI22_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMIOV1_RMI23 (rh) */
#define RBA_REG_PSI5_RMIOV1_RMI23_POS                                      RBA_REG_PSI5_UL(23)
#define RBA_REG_PSI5_RMIOV1_RMI23_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMIOV1_RMI24 (rh) */
#define RBA_REG_PSI5_RMIOV1_RMI24_POS                                      RBA_REG_PSI5_UL(24)
#define RBA_REG_PSI5_RMIOV1_RMI24_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMIOV1_RMI25 (rh) */
#define RBA_REG_PSI5_RMIOV1_RMI25_POS                                      RBA_REG_PSI5_UL(25)
#define RBA_REG_PSI5_RMIOV1_RMI25_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMIOV1_RMI26 (rh) */
#define RBA_REG_PSI5_RMIOV1_RMI26_POS                                      RBA_REG_PSI5_UL(26)
#define RBA_REG_PSI5_RMIOV1_RMI26_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMIOV1_RMI27 (rh) */
#define RBA_REG_PSI5_RMIOV1_RMI27_POS                                      RBA_REG_PSI5_UL(27)
#define RBA_REG_PSI5_RMIOV1_RMI27_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMIOV1_RMI28 (rh) */
#define RBA_REG_PSI5_RMIOV1_RMI28_POS                                      RBA_REG_PSI5_UL(28)
#define RBA_REG_PSI5_RMIOV1_RMI28_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMIOV1_RMI29 (rh) */
#define RBA_REG_PSI5_RMIOV1_RMI29_POS                                      RBA_REG_PSI5_UL(29)
#define RBA_REG_PSI5_RMIOV1_RMI29_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMIOV1_RMI30 (rh) */
#define RBA_REG_PSI5_RMIOV1_RMI30_POS                                      RBA_REG_PSI5_UL(30)
#define RBA_REG_PSI5_RMIOV1_RMI30_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMIOV1_RMI31 (rh) */
#define RBA_REG_PSI5_RMIOV1_RMI31_POS                                      RBA_REG_PSI5_UL(31)
#define RBA_REG_PSI5_RMIOV1_RMI31_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMIOV2_RMI0 (rh) */
#define RBA_REG_PSI5_RMIOV2_RMI0_POS                                       RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_RMIOV2_RMI0_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMIOV2_RMI1 (rh) */
#define RBA_REG_PSI5_RMIOV2_RMI1_POS                                       RBA_REG_PSI5_UL(1)
#define RBA_REG_PSI5_RMIOV2_RMI1_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMIOV2_RMI2 (rh) */
#define RBA_REG_PSI5_RMIOV2_RMI2_POS                                       RBA_REG_PSI5_UL(2)
#define RBA_REG_PSI5_RMIOV2_RMI2_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMIOV2_RMI3 (rh) */
#define RBA_REG_PSI5_RMIOV2_RMI3_POS                                       RBA_REG_PSI5_UL(3)
#define RBA_REG_PSI5_RMIOV2_RMI3_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMIOV2_RMI4 (rh) */
#define RBA_REG_PSI5_RMIOV2_RMI4_POS                                       RBA_REG_PSI5_UL(4)
#define RBA_REG_PSI5_RMIOV2_RMI4_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMIOV2_RMI5 (rh) */
#define RBA_REG_PSI5_RMIOV2_RMI5_POS                                       RBA_REG_PSI5_UL(5)
#define RBA_REG_PSI5_RMIOV2_RMI5_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMIOV2_RMI6 (rh) */
#define RBA_REG_PSI5_RMIOV2_RMI6_POS                                       RBA_REG_PSI5_UL(6)
#define RBA_REG_PSI5_RMIOV2_RMI6_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMIOV2_RMI7 (rh) */
#define RBA_REG_PSI5_RMIOV2_RMI7_POS                                       RBA_REG_PSI5_UL(7)
#define RBA_REG_PSI5_RMIOV2_RMI7_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMIOV2_RMI8 (rh) */
#define RBA_REG_PSI5_RMIOV2_RMI8_POS                                       RBA_REG_PSI5_UL(8)
#define RBA_REG_PSI5_RMIOV2_RMI8_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMIOV2_RMI9 (rh) */
#define RBA_REG_PSI5_RMIOV2_RMI9_POS                                       RBA_REG_PSI5_UL(9)
#define RBA_REG_PSI5_RMIOV2_RMI9_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMIOV2_RMI10 (rh) */
#define RBA_REG_PSI5_RMIOV2_RMI10_POS                                      RBA_REG_PSI5_UL(10)
#define RBA_REG_PSI5_RMIOV2_RMI10_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMIOV2_RMI11 (rh) */
#define RBA_REG_PSI5_RMIOV2_RMI11_POS                                      RBA_REG_PSI5_UL(11)
#define RBA_REG_PSI5_RMIOV2_RMI11_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMIOV2_RMI12 (rh) */
#define RBA_REG_PSI5_RMIOV2_RMI12_POS                                      RBA_REG_PSI5_UL(12)
#define RBA_REG_PSI5_RMIOV2_RMI12_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMIOV2_RMI13 (rh) */
#define RBA_REG_PSI5_RMIOV2_RMI13_POS                                      RBA_REG_PSI5_UL(13)
#define RBA_REG_PSI5_RMIOV2_RMI13_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMIOV2_RMI14 (rh) */
#define RBA_REG_PSI5_RMIOV2_RMI14_POS                                      RBA_REG_PSI5_UL(14)
#define RBA_REG_PSI5_RMIOV2_RMI14_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMIOV2_RMI15 (rh) */
#define RBA_REG_PSI5_RMIOV2_RMI15_POS                                      RBA_REG_PSI5_UL(15)
#define RBA_REG_PSI5_RMIOV2_RMI15_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMIOV2_RMI16 (rh) */
#define RBA_REG_PSI5_RMIOV2_RMI16_POS                                      RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_RMIOV2_RMI16_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMIOV2_RMI17 (rh) */
#define RBA_REG_PSI5_RMIOV2_RMI17_POS                                      RBA_REG_PSI5_UL(17)
#define RBA_REG_PSI5_RMIOV2_RMI17_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMIOV2_RMI18 (rh) */
#define RBA_REG_PSI5_RMIOV2_RMI18_POS                                      RBA_REG_PSI5_UL(18)
#define RBA_REG_PSI5_RMIOV2_RMI18_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMIOV2_RMI19 (rh) */
#define RBA_REG_PSI5_RMIOV2_RMI19_POS                                      RBA_REG_PSI5_UL(19)
#define RBA_REG_PSI5_RMIOV2_RMI19_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMIOV2_RMI20 (rh) */
#define RBA_REG_PSI5_RMIOV2_RMI20_POS                                      RBA_REG_PSI5_UL(20)
#define RBA_REG_PSI5_RMIOV2_RMI20_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMIOV2_RMI21 (rh) */
#define RBA_REG_PSI5_RMIOV2_RMI21_POS                                      RBA_REG_PSI5_UL(21)
#define RBA_REG_PSI5_RMIOV2_RMI21_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMIOV2_RMI22 (rh) */
#define RBA_REG_PSI5_RMIOV2_RMI22_POS                                      RBA_REG_PSI5_UL(22)
#define RBA_REG_PSI5_RMIOV2_RMI22_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMIOV2_RMI23 (rh) */
#define RBA_REG_PSI5_RMIOV2_RMI23_POS                                      RBA_REG_PSI5_UL(23)
#define RBA_REG_PSI5_RMIOV2_RMI23_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMIOV2_RMI24 (rh) */
#define RBA_REG_PSI5_RMIOV2_RMI24_POS                                      RBA_REG_PSI5_UL(24)
#define RBA_REG_PSI5_RMIOV2_RMI24_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMIOV2_RMI25 (rh) */
#define RBA_REG_PSI5_RMIOV2_RMI25_POS                                      RBA_REG_PSI5_UL(25)
#define RBA_REG_PSI5_RMIOV2_RMI25_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMIOV2_RMI26 (rh) */
#define RBA_REG_PSI5_RMIOV2_RMI26_POS                                      RBA_REG_PSI5_UL(26)
#define RBA_REG_PSI5_RMIOV2_RMI26_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMIOV2_RMI27 (rh) */
#define RBA_REG_PSI5_RMIOV2_RMI27_POS                                      RBA_REG_PSI5_UL(27)
#define RBA_REG_PSI5_RMIOV2_RMI27_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMIOV2_RMI28 (rh) */
#define RBA_REG_PSI5_RMIOV2_RMI28_POS                                      RBA_REG_PSI5_UL(28)
#define RBA_REG_PSI5_RMIOV2_RMI28_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMIOV2_RMI29 (rh) */
#define RBA_REG_PSI5_RMIOV2_RMI29_POS                                      RBA_REG_PSI5_UL(29)
#define RBA_REG_PSI5_RMIOV2_RMI29_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMIOV2_RMI30 (rh) */
#define RBA_REG_PSI5_RMIOV2_RMI30_POS                                      RBA_REG_PSI5_UL(30)
#define RBA_REG_PSI5_RMIOV2_RMI30_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMIOV2_RMI31 (rh) */
#define RBA_REG_PSI5_RMIOV2_RMI31_POS                                      RBA_REG_PSI5_UL(31)
#define RBA_REG_PSI5_RMIOV2_RMI31_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBIOV0_NBI0 (rh) */
#define RBA_REG_PSI5_NBIOV0_NBI0_POS                                       RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_NBIOV0_NBI0_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBIOV0_NBI1 (rh) */
#define RBA_REG_PSI5_NBIOV0_NBI1_POS                                       RBA_REG_PSI5_UL(1)
#define RBA_REG_PSI5_NBIOV0_NBI1_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBIOV0_NBI2 (rh) */
#define RBA_REG_PSI5_NBIOV0_NBI2_POS                                       RBA_REG_PSI5_UL(2)
#define RBA_REG_PSI5_NBIOV0_NBI2_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBIOV0_NBI3 (rh) */
#define RBA_REG_PSI5_NBIOV0_NBI3_POS                                       RBA_REG_PSI5_UL(3)
#define RBA_REG_PSI5_NBIOV0_NBI3_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBIOV0_NBI4 (rh) */
#define RBA_REG_PSI5_NBIOV0_NBI4_POS                                       RBA_REG_PSI5_UL(4)
#define RBA_REG_PSI5_NBIOV0_NBI4_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBIOV0_NBI5 (rh) */
#define RBA_REG_PSI5_NBIOV0_NBI5_POS                                       RBA_REG_PSI5_UL(5)
#define RBA_REG_PSI5_NBIOV0_NBI5_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBIOV0_NBI6 (rh) */
#define RBA_REG_PSI5_NBIOV0_NBI6_POS                                       RBA_REG_PSI5_UL(6)
#define RBA_REG_PSI5_NBIOV0_NBI6_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBIOV0_NBI7 (rh) */
#define RBA_REG_PSI5_NBIOV0_NBI7_POS                                       RBA_REG_PSI5_UL(7)
#define RBA_REG_PSI5_NBIOV0_NBI7_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBIOV0_NBI8 (rh) */
#define RBA_REG_PSI5_NBIOV0_NBI8_POS                                       RBA_REG_PSI5_UL(8)
#define RBA_REG_PSI5_NBIOV0_NBI8_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBIOV0_NBI9 (rh) */
#define RBA_REG_PSI5_NBIOV0_NBI9_POS                                       RBA_REG_PSI5_UL(9)
#define RBA_REG_PSI5_NBIOV0_NBI9_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBIOV0_NBI10 (rh) */
#define RBA_REG_PSI5_NBIOV0_NBI10_POS                                      RBA_REG_PSI5_UL(10)
#define RBA_REG_PSI5_NBIOV0_NBI10_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBIOV0_NBI11 (rh) */
#define RBA_REG_PSI5_NBIOV0_NBI11_POS                                      RBA_REG_PSI5_UL(11)
#define RBA_REG_PSI5_NBIOV0_NBI11_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBIOV0_NBI12 (rh) */
#define RBA_REG_PSI5_NBIOV0_NBI12_POS                                      RBA_REG_PSI5_UL(12)
#define RBA_REG_PSI5_NBIOV0_NBI12_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBIOV0_NBI13 (rh) */
#define RBA_REG_PSI5_NBIOV0_NBI13_POS                                      RBA_REG_PSI5_UL(13)
#define RBA_REG_PSI5_NBIOV0_NBI13_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBIOV0_NBI14 (rh) */
#define RBA_REG_PSI5_NBIOV0_NBI14_POS                                      RBA_REG_PSI5_UL(14)
#define RBA_REG_PSI5_NBIOV0_NBI14_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBIOV0_NBI15 (rh) */
#define RBA_REG_PSI5_NBIOV0_NBI15_POS                                      RBA_REG_PSI5_UL(15)
#define RBA_REG_PSI5_NBIOV0_NBI15_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBIOV0_NBI16 (rh) */
#define RBA_REG_PSI5_NBIOV0_NBI16_POS                                      RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_NBIOV0_NBI16_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBIOV0_NBI17 (rh) */
#define RBA_REG_PSI5_NBIOV0_NBI17_POS                                      RBA_REG_PSI5_UL(17)
#define RBA_REG_PSI5_NBIOV0_NBI17_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBIOV0_NBI18 (rh) */
#define RBA_REG_PSI5_NBIOV0_NBI18_POS                                      RBA_REG_PSI5_UL(18)
#define RBA_REG_PSI5_NBIOV0_NBI18_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBIOV0_NBI19 (rh) */
#define RBA_REG_PSI5_NBIOV0_NBI19_POS                                      RBA_REG_PSI5_UL(19)
#define RBA_REG_PSI5_NBIOV0_NBI19_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBIOV0_NBI20 (rh) */
#define RBA_REG_PSI5_NBIOV0_NBI20_POS                                      RBA_REG_PSI5_UL(20)
#define RBA_REG_PSI5_NBIOV0_NBI20_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBIOV0_NBI21 (rh) */
#define RBA_REG_PSI5_NBIOV0_NBI21_POS                                      RBA_REG_PSI5_UL(21)
#define RBA_REG_PSI5_NBIOV0_NBI21_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBIOV0_NBI22 (rh) */
#define RBA_REG_PSI5_NBIOV0_NBI22_POS                                      RBA_REG_PSI5_UL(22)
#define RBA_REG_PSI5_NBIOV0_NBI22_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBIOV0_NBI23 (rh) */
#define RBA_REG_PSI5_NBIOV0_NBI23_POS                                      RBA_REG_PSI5_UL(23)
#define RBA_REG_PSI5_NBIOV0_NBI23_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBIOV0_NBI24 (rh) */
#define RBA_REG_PSI5_NBIOV0_NBI24_POS                                      RBA_REG_PSI5_UL(24)
#define RBA_REG_PSI5_NBIOV0_NBI24_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBIOV0_NBI25 (rh) */
#define RBA_REG_PSI5_NBIOV0_NBI25_POS                                      RBA_REG_PSI5_UL(25)
#define RBA_REG_PSI5_NBIOV0_NBI25_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBIOV0_NBI26 (rh) */
#define RBA_REG_PSI5_NBIOV0_NBI26_POS                                      RBA_REG_PSI5_UL(26)
#define RBA_REG_PSI5_NBIOV0_NBI26_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBIOV0_NBI27 (rh) */
#define RBA_REG_PSI5_NBIOV0_NBI27_POS                                      RBA_REG_PSI5_UL(27)
#define RBA_REG_PSI5_NBIOV0_NBI27_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBIOV0_NBI28 (rh) */
#define RBA_REG_PSI5_NBIOV0_NBI28_POS                                      RBA_REG_PSI5_UL(28)
#define RBA_REG_PSI5_NBIOV0_NBI28_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBIOV0_NBI29 (rh) */
#define RBA_REG_PSI5_NBIOV0_NBI29_POS                                      RBA_REG_PSI5_UL(29)
#define RBA_REG_PSI5_NBIOV0_NBI29_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBIOV0_NBI30 (rh) */
#define RBA_REG_PSI5_NBIOV0_NBI30_POS                                      RBA_REG_PSI5_UL(30)
#define RBA_REG_PSI5_NBIOV0_NBI30_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBIOV0_NBI31 (rh) */
#define RBA_REG_PSI5_NBIOV0_NBI31_POS                                      RBA_REG_PSI5_UL(31)
#define RBA_REG_PSI5_NBIOV0_NBI31_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBIOV1_NBI0 (rh) */
#define RBA_REG_PSI5_NBIOV1_NBI0_POS                                       RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_NBIOV1_NBI0_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBIOV1_NBI1 (rh) */
#define RBA_REG_PSI5_NBIOV1_NBI1_POS                                       RBA_REG_PSI5_UL(1)
#define RBA_REG_PSI5_NBIOV1_NBI1_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBIOV1_NBI2 (rh) */
#define RBA_REG_PSI5_NBIOV1_NBI2_POS                                       RBA_REG_PSI5_UL(2)
#define RBA_REG_PSI5_NBIOV1_NBI2_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBIOV1_NBI3 (rh) */
#define RBA_REG_PSI5_NBIOV1_NBI3_POS                                       RBA_REG_PSI5_UL(3)
#define RBA_REG_PSI5_NBIOV1_NBI3_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBIOV1_NBI4 (rh) */
#define RBA_REG_PSI5_NBIOV1_NBI4_POS                                       RBA_REG_PSI5_UL(4)
#define RBA_REG_PSI5_NBIOV1_NBI4_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBIOV1_NBI5 (rh) */
#define RBA_REG_PSI5_NBIOV1_NBI5_POS                                       RBA_REG_PSI5_UL(5)
#define RBA_REG_PSI5_NBIOV1_NBI5_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBIOV1_NBI6 (rh) */
#define RBA_REG_PSI5_NBIOV1_NBI6_POS                                       RBA_REG_PSI5_UL(6)
#define RBA_REG_PSI5_NBIOV1_NBI6_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBIOV1_NBI7 (rh) */
#define RBA_REG_PSI5_NBIOV1_NBI7_POS                                       RBA_REG_PSI5_UL(7)
#define RBA_REG_PSI5_NBIOV1_NBI7_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBIOV1_NBI8 (rh) */
#define RBA_REG_PSI5_NBIOV1_NBI8_POS                                       RBA_REG_PSI5_UL(8)
#define RBA_REG_PSI5_NBIOV1_NBI8_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBIOV1_NBI9 (rh) */
#define RBA_REG_PSI5_NBIOV1_NBI9_POS                                       RBA_REG_PSI5_UL(9)
#define RBA_REG_PSI5_NBIOV1_NBI9_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBIOV1_NBI10 (rh) */
#define RBA_REG_PSI5_NBIOV1_NBI10_POS                                      RBA_REG_PSI5_UL(10)
#define RBA_REG_PSI5_NBIOV1_NBI10_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBIOV1_NBI11 (rh) */
#define RBA_REG_PSI5_NBIOV1_NBI11_POS                                      RBA_REG_PSI5_UL(11)
#define RBA_REG_PSI5_NBIOV1_NBI11_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBIOV1_NBI12 (rh) */
#define RBA_REG_PSI5_NBIOV1_NBI12_POS                                      RBA_REG_PSI5_UL(12)
#define RBA_REG_PSI5_NBIOV1_NBI12_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBIOV1_NBI13 (rh) */
#define RBA_REG_PSI5_NBIOV1_NBI13_POS                                      RBA_REG_PSI5_UL(13)
#define RBA_REG_PSI5_NBIOV1_NBI13_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBIOV1_NBI14 (rh) */
#define RBA_REG_PSI5_NBIOV1_NBI14_POS                                      RBA_REG_PSI5_UL(14)
#define RBA_REG_PSI5_NBIOV1_NBI14_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBIOV1_NBI15 (rh) */
#define RBA_REG_PSI5_NBIOV1_NBI15_POS                                      RBA_REG_PSI5_UL(15)
#define RBA_REG_PSI5_NBIOV1_NBI15_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBIOV1_NBI16 (rh) */
#define RBA_REG_PSI5_NBIOV1_NBI16_POS                                      RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_NBIOV1_NBI16_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBIOV1_NBI17 (rh) */
#define RBA_REG_PSI5_NBIOV1_NBI17_POS                                      RBA_REG_PSI5_UL(17)
#define RBA_REG_PSI5_NBIOV1_NBI17_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBIOV1_NBI18 (rh) */
#define RBA_REG_PSI5_NBIOV1_NBI18_POS                                      RBA_REG_PSI5_UL(18)
#define RBA_REG_PSI5_NBIOV1_NBI18_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBIOV1_NBI19 (rh) */
#define RBA_REG_PSI5_NBIOV1_NBI19_POS                                      RBA_REG_PSI5_UL(19)
#define RBA_REG_PSI5_NBIOV1_NBI19_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBIOV1_NBI20 (rh) */
#define RBA_REG_PSI5_NBIOV1_NBI20_POS                                      RBA_REG_PSI5_UL(20)
#define RBA_REG_PSI5_NBIOV1_NBI20_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBIOV1_NBI21 (rh) */
#define RBA_REG_PSI5_NBIOV1_NBI21_POS                                      RBA_REG_PSI5_UL(21)
#define RBA_REG_PSI5_NBIOV1_NBI21_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBIOV1_NBI22 (rh) */
#define RBA_REG_PSI5_NBIOV1_NBI22_POS                                      RBA_REG_PSI5_UL(22)
#define RBA_REG_PSI5_NBIOV1_NBI22_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBIOV1_NBI23 (rh) */
#define RBA_REG_PSI5_NBIOV1_NBI23_POS                                      RBA_REG_PSI5_UL(23)
#define RBA_REG_PSI5_NBIOV1_NBI23_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBIOV1_NBI24 (rh) */
#define RBA_REG_PSI5_NBIOV1_NBI24_POS                                      RBA_REG_PSI5_UL(24)
#define RBA_REG_PSI5_NBIOV1_NBI24_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBIOV1_NBI25 (rh) */
#define RBA_REG_PSI5_NBIOV1_NBI25_POS                                      RBA_REG_PSI5_UL(25)
#define RBA_REG_PSI5_NBIOV1_NBI25_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBIOV1_NBI26 (rh) */
#define RBA_REG_PSI5_NBIOV1_NBI26_POS                                      RBA_REG_PSI5_UL(26)
#define RBA_REG_PSI5_NBIOV1_NBI26_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBIOV1_NBI27 (rh) */
#define RBA_REG_PSI5_NBIOV1_NBI27_POS                                      RBA_REG_PSI5_UL(27)
#define RBA_REG_PSI5_NBIOV1_NBI27_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBIOV1_NBI28 (rh) */
#define RBA_REG_PSI5_NBIOV1_NBI28_POS                                      RBA_REG_PSI5_UL(28)
#define RBA_REG_PSI5_NBIOV1_NBI28_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBIOV1_NBI29 (rh) */
#define RBA_REG_PSI5_NBIOV1_NBI29_POS                                      RBA_REG_PSI5_UL(29)
#define RBA_REG_PSI5_NBIOV1_NBI29_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBIOV1_NBI30 (rh) */
#define RBA_REG_PSI5_NBIOV1_NBI30_POS                                      RBA_REG_PSI5_UL(30)
#define RBA_REG_PSI5_NBIOV1_NBI30_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBIOV1_NBI31 (rh) */
#define RBA_REG_PSI5_NBIOV1_NBI31_POS                                      RBA_REG_PSI5_UL(31)
#define RBA_REG_PSI5_NBIOV1_NBI31_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBIOV2_NBI0 (rh) */
#define RBA_REG_PSI5_NBIOV2_NBI0_POS                                       RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_NBIOV2_NBI0_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBIOV2_NBI1 (rh) */
#define RBA_REG_PSI5_NBIOV2_NBI1_POS                                       RBA_REG_PSI5_UL(1)
#define RBA_REG_PSI5_NBIOV2_NBI1_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBIOV2_NBI2 (rh) */
#define RBA_REG_PSI5_NBIOV2_NBI2_POS                                       RBA_REG_PSI5_UL(2)
#define RBA_REG_PSI5_NBIOV2_NBI2_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBIOV2_NBI3 (rh) */
#define RBA_REG_PSI5_NBIOV2_NBI3_POS                                       RBA_REG_PSI5_UL(3)
#define RBA_REG_PSI5_NBIOV2_NBI3_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBIOV2_NBI4 (rh) */
#define RBA_REG_PSI5_NBIOV2_NBI4_POS                                       RBA_REG_PSI5_UL(4)
#define RBA_REG_PSI5_NBIOV2_NBI4_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBIOV2_NBI5 (rh) */
#define RBA_REG_PSI5_NBIOV2_NBI5_POS                                       RBA_REG_PSI5_UL(5)
#define RBA_REG_PSI5_NBIOV2_NBI5_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBIOV2_NBI6 (rh) */
#define RBA_REG_PSI5_NBIOV2_NBI6_POS                                       RBA_REG_PSI5_UL(6)
#define RBA_REG_PSI5_NBIOV2_NBI6_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBIOV2_NBI7 (rh) */
#define RBA_REG_PSI5_NBIOV2_NBI7_POS                                       RBA_REG_PSI5_UL(7)
#define RBA_REG_PSI5_NBIOV2_NBI7_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBIOV2_NBI8 (rh) */
#define RBA_REG_PSI5_NBIOV2_NBI8_POS                                       RBA_REG_PSI5_UL(8)
#define RBA_REG_PSI5_NBIOV2_NBI8_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBIOV2_NBI9 (rh) */
#define RBA_REG_PSI5_NBIOV2_NBI9_POS                                       RBA_REG_PSI5_UL(9)
#define RBA_REG_PSI5_NBIOV2_NBI9_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBIOV2_NBI10 (rh) */
#define RBA_REG_PSI5_NBIOV2_NBI10_POS                                      RBA_REG_PSI5_UL(10)
#define RBA_REG_PSI5_NBIOV2_NBI10_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBIOV2_NBI11 (rh) */
#define RBA_REG_PSI5_NBIOV2_NBI11_POS                                      RBA_REG_PSI5_UL(11)
#define RBA_REG_PSI5_NBIOV2_NBI11_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBIOV2_NBI12 (rh) */
#define RBA_REG_PSI5_NBIOV2_NBI12_POS                                      RBA_REG_PSI5_UL(12)
#define RBA_REG_PSI5_NBIOV2_NBI12_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBIOV2_NBI13 (rh) */
#define RBA_REG_PSI5_NBIOV2_NBI13_POS                                      RBA_REG_PSI5_UL(13)
#define RBA_REG_PSI5_NBIOV2_NBI13_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBIOV2_NBI14 (rh) */
#define RBA_REG_PSI5_NBIOV2_NBI14_POS                                      RBA_REG_PSI5_UL(14)
#define RBA_REG_PSI5_NBIOV2_NBI14_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBIOV2_NBI15 (rh) */
#define RBA_REG_PSI5_NBIOV2_NBI15_POS                                      RBA_REG_PSI5_UL(15)
#define RBA_REG_PSI5_NBIOV2_NBI15_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBIOV2_NBI16 (rh) */
#define RBA_REG_PSI5_NBIOV2_NBI16_POS                                      RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_NBIOV2_NBI16_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBIOV2_NBI17 (rh) */
#define RBA_REG_PSI5_NBIOV2_NBI17_POS                                      RBA_REG_PSI5_UL(17)
#define RBA_REG_PSI5_NBIOV2_NBI17_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBIOV2_NBI18 (rh) */
#define RBA_REG_PSI5_NBIOV2_NBI18_POS                                      RBA_REG_PSI5_UL(18)
#define RBA_REG_PSI5_NBIOV2_NBI18_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBIOV2_NBI19 (rh) */
#define RBA_REG_PSI5_NBIOV2_NBI19_POS                                      RBA_REG_PSI5_UL(19)
#define RBA_REG_PSI5_NBIOV2_NBI19_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBIOV2_NBI20 (rh) */
#define RBA_REG_PSI5_NBIOV2_NBI20_POS                                      RBA_REG_PSI5_UL(20)
#define RBA_REG_PSI5_NBIOV2_NBI20_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBIOV2_NBI21 (rh) */
#define RBA_REG_PSI5_NBIOV2_NBI21_POS                                      RBA_REG_PSI5_UL(21)
#define RBA_REG_PSI5_NBIOV2_NBI21_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBIOV2_NBI22 (rh) */
#define RBA_REG_PSI5_NBIOV2_NBI22_POS                                      RBA_REG_PSI5_UL(22)
#define RBA_REG_PSI5_NBIOV2_NBI22_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBIOV2_NBI23 (rh) */
#define RBA_REG_PSI5_NBIOV2_NBI23_POS                                      RBA_REG_PSI5_UL(23)
#define RBA_REG_PSI5_NBIOV2_NBI23_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBIOV2_NBI24 (rh) */
#define RBA_REG_PSI5_NBIOV2_NBI24_POS                                      RBA_REG_PSI5_UL(24)
#define RBA_REG_PSI5_NBIOV2_NBI24_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBIOV2_NBI25 (rh) */
#define RBA_REG_PSI5_NBIOV2_NBI25_POS                                      RBA_REG_PSI5_UL(25)
#define RBA_REG_PSI5_NBIOV2_NBI25_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBIOV2_NBI26 (rh) */
#define RBA_REG_PSI5_NBIOV2_NBI26_POS                                      RBA_REG_PSI5_UL(26)
#define RBA_REG_PSI5_NBIOV2_NBI26_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBIOV2_NBI27 (rh) */
#define RBA_REG_PSI5_NBIOV2_NBI27_POS                                      RBA_REG_PSI5_UL(27)
#define RBA_REG_PSI5_NBIOV2_NBI27_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBIOV2_NBI28 (rh) */
#define RBA_REG_PSI5_NBIOV2_NBI28_POS                                      RBA_REG_PSI5_UL(28)
#define RBA_REG_PSI5_NBIOV2_NBI28_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBIOV2_NBI29 (rh) */
#define RBA_REG_PSI5_NBIOV2_NBI29_POS                                      RBA_REG_PSI5_UL(29)
#define RBA_REG_PSI5_NBIOV2_NBI29_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBIOV2_NBI30 (rh) */
#define RBA_REG_PSI5_NBIOV2_NBI30_POS                                      RBA_REG_PSI5_UL(30)
#define RBA_REG_PSI5_NBIOV2_NBI30_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBIOV2_NBI31 (rh) */
#define RBA_REG_PSI5_NBIOV2_NBI31_POS                                      RBA_REG_PSI5_UL(31)
#define RBA_REG_PSI5_NBIOV2_NBI31_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEIOV0_TEI0 (rh) */
#define RBA_REG_PSI5_TEIOV0_TEI0_POS                                       RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_TEIOV0_TEI0_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEIOV0_TEI1 (rh) */
#define RBA_REG_PSI5_TEIOV0_TEI1_POS                                       RBA_REG_PSI5_UL(1)
#define RBA_REG_PSI5_TEIOV0_TEI1_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEIOV0_TEI2 (rh) */
#define RBA_REG_PSI5_TEIOV0_TEI2_POS                                       RBA_REG_PSI5_UL(2)
#define RBA_REG_PSI5_TEIOV0_TEI2_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEIOV0_TEI3 (rh) */
#define RBA_REG_PSI5_TEIOV0_TEI3_POS                                       RBA_REG_PSI5_UL(3)
#define RBA_REG_PSI5_TEIOV0_TEI3_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEIOV0_TEI4 (rh) */
#define RBA_REG_PSI5_TEIOV0_TEI4_POS                                       RBA_REG_PSI5_UL(4)
#define RBA_REG_PSI5_TEIOV0_TEI4_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEIOV0_TEI5 (rh) */
#define RBA_REG_PSI5_TEIOV0_TEI5_POS                                       RBA_REG_PSI5_UL(5)
#define RBA_REG_PSI5_TEIOV0_TEI5_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEIOV0_TEI6 (rh) */
#define RBA_REG_PSI5_TEIOV0_TEI6_POS                                       RBA_REG_PSI5_UL(6)
#define RBA_REG_PSI5_TEIOV0_TEI6_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEIOV0_TEI7 (rh) */
#define RBA_REG_PSI5_TEIOV0_TEI7_POS                                       RBA_REG_PSI5_UL(7)
#define RBA_REG_PSI5_TEIOV0_TEI7_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEIOV0_TEI8 (rh) */
#define RBA_REG_PSI5_TEIOV0_TEI8_POS                                       RBA_REG_PSI5_UL(8)
#define RBA_REG_PSI5_TEIOV0_TEI8_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEIOV0_TEI9 (rh) */
#define RBA_REG_PSI5_TEIOV0_TEI9_POS                                       RBA_REG_PSI5_UL(9)
#define RBA_REG_PSI5_TEIOV0_TEI9_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEIOV0_TEI10 (rh) */
#define RBA_REG_PSI5_TEIOV0_TEI10_POS                                      RBA_REG_PSI5_UL(10)
#define RBA_REG_PSI5_TEIOV0_TEI10_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEIOV0_TEI11 (rh) */
#define RBA_REG_PSI5_TEIOV0_TEI11_POS                                      RBA_REG_PSI5_UL(11)
#define RBA_REG_PSI5_TEIOV0_TEI11_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEIOV0_TEI12 (rh) */
#define RBA_REG_PSI5_TEIOV0_TEI12_POS                                      RBA_REG_PSI5_UL(12)
#define RBA_REG_PSI5_TEIOV0_TEI12_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEIOV0_TEI13 (rh) */
#define RBA_REG_PSI5_TEIOV0_TEI13_POS                                      RBA_REG_PSI5_UL(13)
#define RBA_REG_PSI5_TEIOV0_TEI13_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEIOV0_TEI14 (rh) */
#define RBA_REG_PSI5_TEIOV0_TEI14_POS                                      RBA_REG_PSI5_UL(14)
#define RBA_REG_PSI5_TEIOV0_TEI14_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEIOV0_TEI15 (rh) */
#define RBA_REG_PSI5_TEIOV0_TEI15_POS                                      RBA_REG_PSI5_UL(15)
#define RBA_REG_PSI5_TEIOV0_TEI15_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEIOV0_TEI16 (rh) */
#define RBA_REG_PSI5_TEIOV0_TEI16_POS                                      RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_TEIOV0_TEI16_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEIOV0_TEI17 (rh) */
#define RBA_REG_PSI5_TEIOV0_TEI17_POS                                      RBA_REG_PSI5_UL(17)
#define RBA_REG_PSI5_TEIOV0_TEI17_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEIOV0_TEI18 (rh) */
#define RBA_REG_PSI5_TEIOV0_TEI18_POS                                      RBA_REG_PSI5_UL(18)
#define RBA_REG_PSI5_TEIOV0_TEI18_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEIOV0_TEI19 (rh) */
#define RBA_REG_PSI5_TEIOV0_TEI19_POS                                      RBA_REG_PSI5_UL(19)
#define RBA_REG_PSI5_TEIOV0_TEI19_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEIOV0_TEI20 (rh) */
#define RBA_REG_PSI5_TEIOV0_TEI20_POS                                      RBA_REG_PSI5_UL(20)
#define RBA_REG_PSI5_TEIOV0_TEI20_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEIOV0_TEI21 (rh) */
#define RBA_REG_PSI5_TEIOV0_TEI21_POS                                      RBA_REG_PSI5_UL(21)
#define RBA_REG_PSI5_TEIOV0_TEI21_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEIOV0_TEI22 (rh) */
#define RBA_REG_PSI5_TEIOV0_TEI22_POS                                      RBA_REG_PSI5_UL(22)
#define RBA_REG_PSI5_TEIOV0_TEI22_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEIOV0_TEI23 (rh) */
#define RBA_REG_PSI5_TEIOV0_TEI23_POS                                      RBA_REG_PSI5_UL(23)
#define RBA_REG_PSI5_TEIOV0_TEI23_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEIOV0_TEI24 (rh) */
#define RBA_REG_PSI5_TEIOV0_TEI24_POS                                      RBA_REG_PSI5_UL(24)
#define RBA_REG_PSI5_TEIOV0_TEI24_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEIOV0_TEI25 (rh) */
#define RBA_REG_PSI5_TEIOV0_TEI25_POS                                      RBA_REG_PSI5_UL(25)
#define RBA_REG_PSI5_TEIOV0_TEI25_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEIOV0_TEI26 (rh) */
#define RBA_REG_PSI5_TEIOV0_TEI26_POS                                      RBA_REG_PSI5_UL(26)
#define RBA_REG_PSI5_TEIOV0_TEI26_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEIOV0_TEI27 (rh) */
#define RBA_REG_PSI5_TEIOV0_TEI27_POS                                      RBA_REG_PSI5_UL(27)
#define RBA_REG_PSI5_TEIOV0_TEI27_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEIOV0_TEI28 (rh) */
#define RBA_REG_PSI5_TEIOV0_TEI28_POS                                      RBA_REG_PSI5_UL(28)
#define RBA_REG_PSI5_TEIOV0_TEI28_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEIOV0_TEI29 (rh) */
#define RBA_REG_PSI5_TEIOV0_TEI29_POS                                      RBA_REG_PSI5_UL(29)
#define RBA_REG_PSI5_TEIOV0_TEI29_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEIOV0_TEI30 (rh) */
#define RBA_REG_PSI5_TEIOV0_TEI30_POS                                      RBA_REG_PSI5_UL(30)
#define RBA_REG_PSI5_TEIOV0_TEI30_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEIOV0_TEI31 (rh) */
#define RBA_REG_PSI5_TEIOV0_TEI31_POS                                      RBA_REG_PSI5_UL(31)
#define RBA_REG_PSI5_TEIOV0_TEI31_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEIOV1_TEI0 (rh) */
#define RBA_REG_PSI5_TEIOV1_TEI0_POS                                       RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_TEIOV1_TEI0_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEIOV1_TEI1 (rh) */
#define RBA_REG_PSI5_TEIOV1_TEI1_POS                                       RBA_REG_PSI5_UL(1)
#define RBA_REG_PSI5_TEIOV1_TEI1_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEIOV1_TEI2 (rh) */
#define RBA_REG_PSI5_TEIOV1_TEI2_POS                                       RBA_REG_PSI5_UL(2)
#define RBA_REG_PSI5_TEIOV1_TEI2_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEIOV1_TEI3 (rh) */
#define RBA_REG_PSI5_TEIOV1_TEI3_POS                                       RBA_REG_PSI5_UL(3)
#define RBA_REG_PSI5_TEIOV1_TEI3_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEIOV1_TEI4 (rh) */
#define RBA_REG_PSI5_TEIOV1_TEI4_POS                                       RBA_REG_PSI5_UL(4)
#define RBA_REG_PSI5_TEIOV1_TEI4_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEIOV1_TEI5 (rh) */
#define RBA_REG_PSI5_TEIOV1_TEI5_POS                                       RBA_REG_PSI5_UL(5)
#define RBA_REG_PSI5_TEIOV1_TEI5_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEIOV1_TEI6 (rh) */
#define RBA_REG_PSI5_TEIOV1_TEI6_POS                                       RBA_REG_PSI5_UL(6)
#define RBA_REG_PSI5_TEIOV1_TEI6_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEIOV1_TEI7 (rh) */
#define RBA_REG_PSI5_TEIOV1_TEI7_POS                                       RBA_REG_PSI5_UL(7)
#define RBA_REG_PSI5_TEIOV1_TEI7_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEIOV1_TEI8 (rh) */
#define RBA_REG_PSI5_TEIOV1_TEI8_POS                                       RBA_REG_PSI5_UL(8)
#define RBA_REG_PSI5_TEIOV1_TEI8_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEIOV1_TEI9 (rh) */
#define RBA_REG_PSI5_TEIOV1_TEI9_POS                                       RBA_REG_PSI5_UL(9)
#define RBA_REG_PSI5_TEIOV1_TEI9_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEIOV1_TEI10 (rh) */
#define RBA_REG_PSI5_TEIOV1_TEI10_POS                                      RBA_REG_PSI5_UL(10)
#define RBA_REG_PSI5_TEIOV1_TEI10_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEIOV1_TEI11 (rh) */
#define RBA_REG_PSI5_TEIOV1_TEI11_POS                                      RBA_REG_PSI5_UL(11)
#define RBA_REG_PSI5_TEIOV1_TEI11_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEIOV1_TEI12 (rh) */
#define RBA_REG_PSI5_TEIOV1_TEI12_POS                                      RBA_REG_PSI5_UL(12)
#define RBA_REG_PSI5_TEIOV1_TEI12_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEIOV1_TEI13 (rh) */
#define RBA_REG_PSI5_TEIOV1_TEI13_POS                                      RBA_REG_PSI5_UL(13)
#define RBA_REG_PSI5_TEIOV1_TEI13_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEIOV1_TEI14 (rh) */
#define RBA_REG_PSI5_TEIOV1_TEI14_POS                                      RBA_REG_PSI5_UL(14)
#define RBA_REG_PSI5_TEIOV1_TEI14_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEIOV1_TEI15 (rh) */
#define RBA_REG_PSI5_TEIOV1_TEI15_POS                                      RBA_REG_PSI5_UL(15)
#define RBA_REG_PSI5_TEIOV1_TEI15_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEIOV1_TEI16 (rh) */
#define RBA_REG_PSI5_TEIOV1_TEI16_POS                                      RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_TEIOV1_TEI16_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEIOV1_TEI17 (rh) */
#define RBA_REG_PSI5_TEIOV1_TEI17_POS                                      RBA_REG_PSI5_UL(17)
#define RBA_REG_PSI5_TEIOV1_TEI17_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEIOV1_TEI18 (rh) */
#define RBA_REG_PSI5_TEIOV1_TEI18_POS                                      RBA_REG_PSI5_UL(18)
#define RBA_REG_PSI5_TEIOV1_TEI18_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEIOV1_TEI19 (rh) */
#define RBA_REG_PSI5_TEIOV1_TEI19_POS                                      RBA_REG_PSI5_UL(19)
#define RBA_REG_PSI5_TEIOV1_TEI19_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEIOV1_TEI20 (rh) */
#define RBA_REG_PSI5_TEIOV1_TEI20_POS                                      RBA_REG_PSI5_UL(20)
#define RBA_REG_PSI5_TEIOV1_TEI20_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEIOV1_TEI21 (rh) */
#define RBA_REG_PSI5_TEIOV1_TEI21_POS                                      RBA_REG_PSI5_UL(21)
#define RBA_REG_PSI5_TEIOV1_TEI21_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEIOV1_TEI22 (rh) */
#define RBA_REG_PSI5_TEIOV1_TEI22_POS                                      RBA_REG_PSI5_UL(22)
#define RBA_REG_PSI5_TEIOV1_TEI22_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEIOV1_TEI23 (rh) */
#define RBA_REG_PSI5_TEIOV1_TEI23_POS                                      RBA_REG_PSI5_UL(23)
#define RBA_REG_PSI5_TEIOV1_TEI23_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEIOV1_TEI24 (rh) */
#define RBA_REG_PSI5_TEIOV1_TEI24_POS                                      RBA_REG_PSI5_UL(24)
#define RBA_REG_PSI5_TEIOV1_TEI24_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEIOV1_TEI25 (rh) */
#define RBA_REG_PSI5_TEIOV1_TEI25_POS                                      RBA_REG_PSI5_UL(25)
#define RBA_REG_PSI5_TEIOV1_TEI25_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEIOV1_TEI26 (rh) */
#define RBA_REG_PSI5_TEIOV1_TEI26_POS                                      RBA_REG_PSI5_UL(26)
#define RBA_REG_PSI5_TEIOV1_TEI26_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEIOV1_TEI27 (rh) */
#define RBA_REG_PSI5_TEIOV1_TEI27_POS                                      RBA_REG_PSI5_UL(27)
#define RBA_REG_PSI5_TEIOV1_TEI27_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEIOV1_TEI28 (rh) */
#define RBA_REG_PSI5_TEIOV1_TEI28_POS                                      RBA_REG_PSI5_UL(28)
#define RBA_REG_PSI5_TEIOV1_TEI28_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEIOV1_TEI29 (rh) */
#define RBA_REG_PSI5_TEIOV1_TEI29_POS                                      RBA_REG_PSI5_UL(29)
#define RBA_REG_PSI5_TEIOV1_TEI29_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEIOV1_TEI30 (rh) */
#define RBA_REG_PSI5_TEIOV1_TEI30_POS                                      RBA_REG_PSI5_UL(30)
#define RBA_REG_PSI5_TEIOV1_TEI30_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEIOV1_TEI31 (rh) */
#define RBA_REG_PSI5_TEIOV1_TEI31_POS                                      RBA_REG_PSI5_UL(31)
#define RBA_REG_PSI5_TEIOV1_TEI31_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEIOV2_TEI0 (rh) */
#define RBA_REG_PSI5_TEIOV2_TEI0_POS                                       RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_TEIOV2_TEI0_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEIOV2_TEI1 (rh) */
#define RBA_REG_PSI5_TEIOV2_TEI1_POS                                       RBA_REG_PSI5_UL(1)
#define RBA_REG_PSI5_TEIOV2_TEI1_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEIOV2_TEI2 (rh) */
#define RBA_REG_PSI5_TEIOV2_TEI2_POS                                       RBA_REG_PSI5_UL(2)
#define RBA_REG_PSI5_TEIOV2_TEI2_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEIOV2_TEI3 (rh) */
#define RBA_REG_PSI5_TEIOV2_TEI3_POS                                       RBA_REG_PSI5_UL(3)
#define RBA_REG_PSI5_TEIOV2_TEI3_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEIOV2_TEI4 (rh) */
#define RBA_REG_PSI5_TEIOV2_TEI4_POS                                       RBA_REG_PSI5_UL(4)
#define RBA_REG_PSI5_TEIOV2_TEI4_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEIOV2_TEI5 (rh) */
#define RBA_REG_PSI5_TEIOV2_TEI5_POS                                       RBA_REG_PSI5_UL(5)
#define RBA_REG_PSI5_TEIOV2_TEI5_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEIOV2_TEI6 (rh) */
#define RBA_REG_PSI5_TEIOV2_TEI6_POS                                       RBA_REG_PSI5_UL(6)
#define RBA_REG_PSI5_TEIOV2_TEI6_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEIOV2_TEI7 (rh) */
#define RBA_REG_PSI5_TEIOV2_TEI7_POS                                       RBA_REG_PSI5_UL(7)
#define RBA_REG_PSI5_TEIOV2_TEI7_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEIOV2_TEI8 (rh) */
#define RBA_REG_PSI5_TEIOV2_TEI8_POS                                       RBA_REG_PSI5_UL(8)
#define RBA_REG_PSI5_TEIOV2_TEI8_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEIOV2_TEI9 (rh) */
#define RBA_REG_PSI5_TEIOV2_TEI9_POS                                       RBA_REG_PSI5_UL(9)
#define RBA_REG_PSI5_TEIOV2_TEI9_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEIOV2_TEI10 (rh) */
#define RBA_REG_PSI5_TEIOV2_TEI10_POS                                      RBA_REG_PSI5_UL(10)
#define RBA_REG_PSI5_TEIOV2_TEI10_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEIOV2_TEI11 (rh) */
#define RBA_REG_PSI5_TEIOV2_TEI11_POS                                      RBA_REG_PSI5_UL(11)
#define RBA_REG_PSI5_TEIOV2_TEI11_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEIOV2_TEI12 (rh) */
#define RBA_REG_PSI5_TEIOV2_TEI12_POS                                      RBA_REG_PSI5_UL(12)
#define RBA_REG_PSI5_TEIOV2_TEI12_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEIOV2_TEI13 (rh) */
#define RBA_REG_PSI5_TEIOV2_TEI13_POS                                      RBA_REG_PSI5_UL(13)
#define RBA_REG_PSI5_TEIOV2_TEI13_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEIOV2_TEI14 (rh) */
#define RBA_REG_PSI5_TEIOV2_TEI14_POS                                      RBA_REG_PSI5_UL(14)
#define RBA_REG_PSI5_TEIOV2_TEI14_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEIOV2_TEI15 (rh) */
#define RBA_REG_PSI5_TEIOV2_TEI15_POS                                      RBA_REG_PSI5_UL(15)
#define RBA_REG_PSI5_TEIOV2_TEI15_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEIOV2_TEI16 (rh) */
#define RBA_REG_PSI5_TEIOV2_TEI16_POS                                      RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_TEIOV2_TEI16_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEIOV2_TEI17 (rh) */
#define RBA_REG_PSI5_TEIOV2_TEI17_POS                                      RBA_REG_PSI5_UL(17)
#define RBA_REG_PSI5_TEIOV2_TEI17_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEIOV2_TEI18 (rh) */
#define RBA_REG_PSI5_TEIOV2_TEI18_POS                                      RBA_REG_PSI5_UL(18)
#define RBA_REG_PSI5_TEIOV2_TEI18_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEIOV2_TEI19 (rh) */
#define RBA_REG_PSI5_TEIOV2_TEI19_POS                                      RBA_REG_PSI5_UL(19)
#define RBA_REG_PSI5_TEIOV2_TEI19_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEIOV2_TEI20 (rh) */
#define RBA_REG_PSI5_TEIOV2_TEI20_POS                                      RBA_REG_PSI5_UL(20)
#define RBA_REG_PSI5_TEIOV2_TEI20_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEIOV2_TEI21 (rh) */
#define RBA_REG_PSI5_TEIOV2_TEI21_POS                                      RBA_REG_PSI5_UL(21)
#define RBA_REG_PSI5_TEIOV2_TEI21_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEIOV2_TEI22 (rh) */
#define RBA_REG_PSI5_TEIOV2_TEI22_POS                                      RBA_REG_PSI5_UL(22)
#define RBA_REG_PSI5_TEIOV2_TEI22_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEIOV2_TEI23 (rh) */
#define RBA_REG_PSI5_TEIOV2_TEI23_POS                                      RBA_REG_PSI5_UL(23)
#define RBA_REG_PSI5_TEIOV2_TEI23_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEIOV2_TEI24 (rh) */
#define RBA_REG_PSI5_TEIOV2_TEI24_POS                                      RBA_REG_PSI5_UL(24)
#define RBA_REG_PSI5_TEIOV2_TEI24_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEIOV2_TEI25 (rh) */
#define RBA_REG_PSI5_TEIOV2_TEI25_POS                                      RBA_REG_PSI5_UL(25)
#define RBA_REG_PSI5_TEIOV2_TEI25_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEIOV2_TEI26 (rh) */
#define RBA_REG_PSI5_TEIOV2_TEI26_POS                                      RBA_REG_PSI5_UL(26)
#define RBA_REG_PSI5_TEIOV2_TEI26_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEIOV2_TEI27 (rh) */
#define RBA_REG_PSI5_TEIOV2_TEI27_POS                                      RBA_REG_PSI5_UL(27)
#define RBA_REG_PSI5_TEIOV2_TEI27_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEIOV2_TEI28 (rh) */
#define RBA_REG_PSI5_TEIOV2_TEI28_POS                                      RBA_REG_PSI5_UL(28)
#define RBA_REG_PSI5_TEIOV2_TEI28_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEIOV2_TEI29 (rh) */
#define RBA_REG_PSI5_TEIOV2_TEI29_POS                                      RBA_REG_PSI5_UL(29)
#define RBA_REG_PSI5_TEIOV2_TEI29_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEIOV2_TEI30 (rh) */
#define RBA_REG_PSI5_TEIOV2_TEI30_POS                                      RBA_REG_PSI5_UL(30)
#define RBA_REG_PSI5_TEIOV2_TEI30_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEIOV2_TEI31 (rh) */
#define RBA_REG_PSI5_TEIOV2_TEI31_POS                                      RBA_REG_PSI5_UL(31)
#define RBA_REG_PSI5_TEIOV2_TEI31_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCIOV0_CRCI0 (rh) */
#define RBA_REG_PSI5_CRCIOV0_CRCI0_POS                                     RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_CRCIOV0_CRCI0_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCIOV0_CRCI1 (rh) */
#define RBA_REG_PSI5_CRCIOV0_CRCI1_POS                                     RBA_REG_PSI5_UL(1)
#define RBA_REG_PSI5_CRCIOV0_CRCI1_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCIOV0_CRCI2 (rh) */
#define RBA_REG_PSI5_CRCIOV0_CRCI2_POS                                     RBA_REG_PSI5_UL(2)
#define RBA_REG_PSI5_CRCIOV0_CRCI2_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCIOV0_CRCI3 (rh) */
#define RBA_REG_PSI5_CRCIOV0_CRCI3_POS                                     RBA_REG_PSI5_UL(3)
#define RBA_REG_PSI5_CRCIOV0_CRCI3_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCIOV0_CRCI4 (rh) */
#define RBA_REG_PSI5_CRCIOV0_CRCI4_POS                                     RBA_REG_PSI5_UL(4)
#define RBA_REG_PSI5_CRCIOV0_CRCI4_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCIOV0_CRCI5 (rh) */
#define RBA_REG_PSI5_CRCIOV0_CRCI5_POS                                     RBA_REG_PSI5_UL(5)
#define RBA_REG_PSI5_CRCIOV0_CRCI5_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCIOV0_CRCI6 (rh) */
#define RBA_REG_PSI5_CRCIOV0_CRCI6_POS                                     RBA_REG_PSI5_UL(6)
#define RBA_REG_PSI5_CRCIOV0_CRCI6_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCIOV0_CRCI7 (rh) */
#define RBA_REG_PSI5_CRCIOV0_CRCI7_POS                                     RBA_REG_PSI5_UL(7)
#define RBA_REG_PSI5_CRCIOV0_CRCI7_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCIOV0_CRCI8 (rh) */
#define RBA_REG_PSI5_CRCIOV0_CRCI8_POS                                     RBA_REG_PSI5_UL(8)
#define RBA_REG_PSI5_CRCIOV0_CRCI8_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCIOV0_CRCI9 (rh) */
#define RBA_REG_PSI5_CRCIOV0_CRCI9_POS                                     RBA_REG_PSI5_UL(9)
#define RBA_REG_PSI5_CRCIOV0_CRCI9_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCIOV0_CRCI10 (rh) */
#define RBA_REG_PSI5_CRCIOV0_CRCI10_POS                                    RBA_REG_PSI5_UL(10)
#define RBA_REG_PSI5_CRCIOV0_CRCI10_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCIOV0_CRCI11 (rh) */
#define RBA_REG_PSI5_CRCIOV0_CRCI11_POS                                    RBA_REG_PSI5_UL(11)
#define RBA_REG_PSI5_CRCIOV0_CRCI11_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCIOV0_CRCI12 (rh) */
#define RBA_REG_PSI5_CRCIOV0_CRCI12_POS                                    RBA_REG_PSI5_UL(12)
#define RBA_REG_PSI5_CRCIOV0_CRCI12_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCIOV0_CRCI13 (rh) */
#define RBA_REG_PSI5_CRCIOV0_CRCI13_POS                                    RBA_REG_PSI5_UL(13)
#define RBA_REG_PSI5_CRCIOV0_CRCI13_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCIOV0_CRCI14 (rh) */
#define RBA_REG_PSI5_CRCIOV0_CRCI14_POS                                    RBA_REG_PSI5_UL(14)
#define RBA_REG_PSI5_CRCIOV0_CRCI14_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCIOV0_CRCI15 (rh) */
#define RBA_REG_PSI5_CRCIOV0_CRCI15_POS                                    RBA_REG_PSI5_UL(15)
#define RBA_REG_PSI5_CRCIOV0_CRCI15_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCIOV0_CRCI16 (rh) */
#define RBA_REG_PSI5_CRCIOV0_CRCI16_POS                                    RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_CRCIOV0_CRCI16_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCIOV0_CRCI17 (rh) */
#define RBA_REG_PSI5_CRCIOV0_CRCI17_POS                                    RBA_REG_PSI5_UL(17)
#define RBA_REG_PSI5_CRCIOV0_CRCI17_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCIOV0_CRCI18 (rh) */
#define RBA_REG_PSI5_CRCIOV0_CRCI18_POS                                    RBA_REG_PSI5_UL(18)
#define RBA_REG_PSI5_CRCIOV0_CRCI18_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCIOV0_CRCI19 (rh) */
#define RBA_REG_PSI5_CRCIOV0_CRCI19_POS                                    RBA_REG_PSI5_UL(19)
#define RBA_REG_PSI5_CRCIOV0_CRCI19_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCIOV0_CRCI20 (rh) */
#define RBA_REG_PSI5_CRCIOV0_CRCI20_POS                                    RBA_REG_PSI5_UL(20)
#define RBA_REG_PSI5_CRCIOV0_CRCI20_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCIOV0_CRCI21 (rh) */
#define RBA_REG_PSI5_CRCIOV0_CRCI21_POS                                    RBA_REG_PSI5_UL(21)
#define RBA_REG_PSI5_CRCIOV0_CRCI21_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCIOV0_CRCI22 (rh) */
#define RBA_REG_PSI5_CRCIOV0_CRCI22_POS                                    RBA_REG_PSI5_UL(22)
#define RBA_REG_PSI5_CRCIOV0_CRCI22_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCIOV0_CRCI23 (rh) */
#define RBA_REG_PSI5_CRCIOV0_CRCI23_POS                                    RBA_REG_PSI5_UL(23)
#define RBA_REG_PSI5_CRCIOV0_CRCI23_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCIOV0_CRCI24 (rh) */
#define RBA_REG_PSI5_CRCIOV0_CRCI24_POS                                    RBA_REG_PSI5_UL(24)
#define RBA_REG_PSI5_CRCIOV0_CRCI24_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCIOV0_CRCI25 (rh) */
#define RBA_REG_PSI5_CRCIOV0_CRCI25_POS                                    RBA_REG_PSI5_UL(25)
#define RBA_REG_PSI5_CRCIOV0_CRCI25_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCIOV0_CRCI26 (rh) */
#define RBA_REG_PSI5_CRCIOV0_CRCI26_POS                                    RBA_REG_PSI5_UL(26)
#define RBA_REG_PSI5_CRCIOV0_CRCI26_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCIOV0_CRCI27 (rh) */
#define RBA_REG_PSI5_CRCIOV0_CRCI27_POS                                    RBA_REG_PSI5_UL(27)
#define RBA_REG_PSI5_CRCIOV0_CRCI27_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCIOV0_CRCI28 (rh) */
#define RBA_REG_PSI5_CRCIOV0_CRCI28_POS                                    RBA_REG_PSI5_UL(28)
#define RBA_REG_PSI5_CRCIOV0_CRCI28_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCIOV0_CRCI29 (rh) */
#define RBA_REG_PSI5_CRCIOV0_CRCI29_POS                                    RBA_REG_PSI5_UL(29)
#define RBA_REG_PSI5_CRCIOV0_CRCI29_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCIOV0_CRCI30 (rh) */
#define RBA_REG_PSI5_CRCIOV0_CRCI30_POS                                    RBA_REG_PSI5_UL(30)
#define RBA_REG_PSI5_CRCIOV0_CRCI30_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCIOV0_CRCI31 (rh) */
#define RBA_REG_PSI5_CRCIOV0_CRCI31_POS                                    RBA_REG_PSI5_UL(31)
#define RBA_REG_PSI5_CRCIOV0_CRCI31_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCIOV1_CRCI0 (rh) */
#define RBA_REG_PSI5_CRCIOV1_CRCI0_POS                                     RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_CRCIOV1_CRCI0_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCIOV1_CRCI1 (rh) */
#define RBA_REG_PSI5_CRCIOV1_CRCI1_POS                                     RBA_REG_PSI5_UL(1)
#define RBA_REG_PSI5_CRCIOV1_CRCI1_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCIOV1_CRCI2 (rh) */
#define RBA_REG_PSI5_CRCIOV1_CRCI2_POS                                     RBA_REG_PSI5_UL(2)
#define RBA_REG_PSI5_CRCIOV1_CRCI2_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCIOV1_CRCI3 (rh) */
#define RBA_REG_PSI5_CRCIOV1_CRCI3_POS                                     RBA_REG_PSI5_UL(3)
#define RBA_REG_PSI5_CRCIOV1_CRCI3_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCIOV1_CRCI4 (rh) */
#define RBA_REG_PSI5_CRCIOV1_CRCI4_POS                                     RBA_REG_PSI5_UL(4)
#define RBA_REG_PSI5_CRCIOV1_CRCI4_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCIOV1_CRCI5 (rh) */
#define RBA_REG_PSI5_CRCIOV1_CRCI5_POS                                     RBA_REG_PSI5_UL(5)
#define RBA_REG_PSI5_CRCIOV1_CRCI5_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCIOV1_CRCI6 (rh) */
#define RBA_REG_PSI5_CRCIOV1_CRCI6_POS                                     RBA_REG_PSI5_UL(6)
#define RBA_REG_PSI5_CRCIOV1_CRCI6_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCIOV1_CRCI7 (rh) */
#define RBA_REG_PSI5_CRCIOV1_CRCI7_POS                                     RBA_REG_PSI5_UL(7)
#define RBA_REG_PSI5_CRCIOV1_CRCI7_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCIOV1_CRCI8 (rh) */
#define RBA_REG_PSI5_CRCIOV1_CRCI8_POS                                     RBA_REG_PSI5_UL(8)
#define RBA_REG_PSI5_CRCIOV1_CRCI8_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCIOV1_CRCI9 (rh) */
#define RBA_REG_PSI5_CRCIOV1_CRCI9_POS                                     RBA_REG_PSI5_UL(9)
#define RBA_REG_PSI5_CRCIOV1_CRCI9_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCIOV1_CRCI10 (rh) */
#define RBA_REG_PSI5_CRCIOV1_CRCI10_POS                                    RBA_REG_PSI5_UL(10)
#define RBA_REG_PSI5_CRCIOV1_CRCI10_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCIOV1_CRCI11 (rh) */
#define RBA_REG_PSI5_CRCIOV1_CRCI11_POS                                    RBA_REG_PSI5_UL(11)
#define RBA_REG_PSI5_CRCIOV1_CRCI11_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCIOV1_CRCI12 (rh) */
#define RBA_REG_PSI5_CRCIOV1_CRCI12_POS                                    RBA_REG_PSI5_UL(12)
#define RBA_REG_PSI5_CRCIOV1_CRCI12_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCIOV1_CRCI13 (rh) */
#define RBA_REG_PSI5_CRCIOV1_CRCI13_POS                                    RBA_REG_PSI5_UL(13)
#define RBA_REG_PSI5_CRCIOV1_CRCI13_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCIOV1_CRCI14 (rh) */
#define RBA_REG_PSI5_CRCIOV1_CRCI14_POS                                    RBA_REG_PSI5_UL(14)
#define RBA_REG_PSI5_CRCIOV1_CRCI14_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCIOV1_CRCI15 (rh) */
#define RBA_REG_PSI5_CRCIOV1_CRCI15_POS                                    RBA_REG_PSI5_UL(15)
#define RBA_REG_PSI5_CRCIOV1_CRCI15_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCIOV1_CRCI16 (rh) */
#define RBA_REG_PSI5_CRCIOV1_CRCI16_POS                                    RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_CRCIOV1_CRCI16_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCIOV1_CRCI17 (rh) */
#define RBA_REG_PSI5_CRCIOV1_CRCI17_POS                                    RBA_REG_PSI5_UL(17)
#define RBA_REG_PSI5_CRCIOV1_CRCI17_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCIOV1_CRCI18 (rh) */
#define RBA_REG_PSI5_CRCIOV1_CRCI18_POS                                    RBA_REG_PSI5_UL(18)
#define RBA_REG_PSI5_CRCIOV1_CRCI18_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCIOV1_CRCI19 (rh) */
#define RBA_REG_PSI5_CRCIOV1_CRCI19_POS                                    RBA_REG_PSI5_UL(19)
#define RBA_REG_PSI5_CRCIOV1_CRCI19_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCIOV1_CRCI20 (rh) */
#define RBA_REG_PSI5_CRCIOV1_CRCI20_POS                                    RBA_REG_PSI5_UL(20)
#define RBA_REG_PSI5_CRCIOV1_CRCI20_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCIOV1_CRCI21 (rh) */
#define RBA_REG_PSI5_CRCIOV1_CRCI21_POS                                    RBA_REG_PSI5_UL(21)
#define RBA_REG_PSI5_CRCIOV1_CRCI21_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCIOV1_CRCI22 (rh) */
#define RBA_REG_PSI5_CRCIOV1_CRCI22_POS                                    RBA_REG_PSI5_UL(22)
#define RBA_REG_PSI5_CRCIOV1_CRCI22_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCIOV1_CRCI23 (rh) */
#define RBA_REG_PSI5_CRCIOV1_CRCI23_POS                                    RBA_REG_PSI5_UL(23)
#define RBA_REG_PSI5_CRCIOV1_CRCI23_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCIOV1_CRCI24 (rh) */
#define RBA_REG_PSI5_CRCIOV1_CRCI24_POS                                    RBA_REG_PSI5_UL(24)
#define RBA_REG_PSI5_CRCIOV1_CRCI24_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCIOV1_CRCI25 (rh) */
#define RBA_REG_PSI5_CRCIOV1_CRCI25_POS                                    RBA_REG_PSI5_UL(25)
#define RBA_REG_PSI5_CRCIOV1_CRCI25_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCIOV1_CRCI26 (rh) */
#define RBA_REG_PSI5_CRCIOV1_CRCI26_POS                                    RBA_REG_PSI5_UL(26)
#define RBA_REG_PSI5_CRCIOV1_CRCI26_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCIOV1_CRCI27 (rh) */
#define RBA_REG_PSI5_CRCIOV1_CRCI27_POS                                    RBA_REG_PSI5_UL(27)
#define RBA_REG_PSI5_CRCIOV1_CRCI27_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCIOV1_CRCI28 (rh) */
#define RBA_REG_PSI5_CRCIOV1_CRCI28_POS                                    RBA_REG_PSI5_UL(28)
#define RBA_REG_PSI5_CRCIOV1_CRCI28_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCIOV1_CRCI29 (rh) */
#define RBA_REG_PSI5_CRCIOV1_CRCI29_POS                                    RBA_REG_PSI5_UL(29)
#define RBA_REG_PSI5_CRCIOV1_CRCI29_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCIOV1_CRCI30 (rh) */
#define RBA_REG_PSI5_CRCIOV1_CRCI30_POS                                    RBA_REG_PSI5_UL(30)
#define RBA_REG_PSI5_CRCIOV1_CRCI30_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCIOV1_CRCI31 (rh) */
#define RBA_REG_PSI5_CRCIOV1_CRCI31_POS                                    RBA_REG_PSI5_UL(31)
#define RBA_REG_PSI5_CRCIOV1_CRCI31_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCIOV2_CRCI0 (rh) */
#define RBA_REG_PSI5_CRCIOV2_CRCI0_POS                                     RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_CRCIOV2_CRCI0_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCIOV2_CRCI1 (rh) */
#define RBA_REG_PSI5_CRCIOV2_CRCI1_POS                                     RBA_REG_PSI5_UL(1)
#define RBA_REG_PSI5_CRCIOV2_CRCI1_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCIOV2_CRCI2 (rh) */
#define RBA_REG_PSI5_CRCIOV2_CRCI2_POS                                     RBA_REG_PSI5_UL(2)
#define RBA_REG_PSI5_CRCIOV2_CRCI2_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCIOV2_CRCI3 (rh) */
#define RBA_REG_PSI5_CRCIOV2_CRCI3_POS                                     RBA_REG_PSI5_UL(3)
#define RBA_REG_PSI5_CRCIOV2_CRCI3_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCIOV2_CRCI4 (rh) */
#define RBA_REG_PSI5_CRCIOV2_CRCI4_POS                                     RBA_REG_PSI5_UL(4)
#define RBA_REG_PSI5_CRCIOV2_CRCI4_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCIOV2_CRCI5 (rh) */
#define RBA_REG_PSI5_CRCIOV2_CRCI5_POS                                     RBA_REG_PSI5_UL(5)
#define RBA_REG_PSI5_CRCIOV2_CRCI5_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCIOV2_CRCI6 (rh) */
#define RBA_REG_PSI5_CRCIOV2_CRCI6_POS                                     RBA_REG_PSI5_UL(6)
#define RBA_REG_PSI5_CRCIOV2_CRCI6_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCIOV2_CRCI7 (rh) */
#define RBA_REG_PSI5_CRCIOV2_CRCI7_POS                                     RBA_REG_PSI5_UL(7)
#define RBA_REG_PSI5_CRCIOV2_CRCI7_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCIOV2_CRCI8 (rh) */
#define RBA_REG_PSI5_CRCIOV2_CRCI8_POS                                     RBA_REG_PSI5_UL(8)
#define RBA_REG_PSI5_CRCIOV2_CRCI8_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCIOV2_CRCI9 (rh) */
#define RBA_REG_PSI5_CRCIOV2_CRCI9_POS                                     RBA_REG_PSI5_UL(9)
#define RBA_REG_PSI5_CRCIOV2_CRCI9_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCIOV2_CRCI10 (rh) */
#define RBA_REG_PSI5_CRCIOV2_CRCI10_POS                                    RBA_REG_PSI5_UL(10)
#define RBA_REG_PSI5_CRCIOV2_CRCI10_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCIOV2_CRCI11 (rh) */
#define RBA_REG_PSI5_CRCIOV2_CRCI11_POS                                    RBA_REG_PSI5_UL(11)
#define RBA_REG_PSI5_CRCIOV2_CRCI11_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCIOV2_CRCI12 (rh) */
#define RBA_REG_PSI5_CRCIOV2_CRCI12_POS                                    RBA_REG_PSI5_UL(12)
#define RBA_REG_PSI5_CRCIOV2_CRCI12_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCIOV2_CRCI13 (rh) */
#define RBA_REG_PSI5_CRCIOV2_CRCI13_POS                                    RBA_REG_PSI5_UL(13)
#define RBA_REG_PSI5_CRCIOV2_CRCI13_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCIOV2_CRCI14 (rh) */
#define RBA_REG_PSI5_CRCIOV2_CRCI14_POS                                    RBA_REG_PSI5_UL(14)
#define RBA_REG_PSI5_CRCIOV2_CRCI14_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCIOV2_CRCI15 (rh) */
#define RBA_REG_PSI5_CRCIOV2_CRCI15_POS                                    RBA_REG_PSI5_UL(15)
#define RBA_REG_PSI5_CRCIOV2_CRCI15_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCIOV2_CRCI16 (rh) */
#define RBA_REG_PSI5_CRCIOV2_CRCI16_POS                                    RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_CRCIOV2_CRCI16_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCIOV2_CRCI17 (rh) */
#define RBA_REG_PSI5_CRCIOV2_CRCI17_POS                                    RBA_REG_PSI5_UL(17)
#define RBA_REG_PSI5_CRCIOV2_CRCI17_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCIOV2_CRCI18 (rh) */
#define RBA_REG_PSI5_CRCIOV2_CRCI18_POS                                    RBA_REG_PSI5_UL(18)
#define RBA_REG_PSI5_CRCIOV2_CRCI18_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCIOV2_CRCI19 (rh) */
#define RBA_REG_PSI5_CRCIOV2_CRCI19_POS                                    RBA_REG_PSI5_UL(19)
#define RBA_REG_PSI5_CRCIOV2_CRCI19_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCIOV2_CRCI20 (rh) */
#define RBA_REG_PSI5_CRCIOV2_CRCI20_POS                                    RBA_REG_PSI5_UL(20)
#define RBA_REG_PSI5_CRCIOV2_CRCI20_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCIOV2_CRCI21 (rh) */
#define RBA_REG_PSI5_CRCIOV2_CRCI21_POS                                    RBA_REG_PSI5_UL(21)
#define RBA_REG_PSI5_CRCIOV2_CRCI21_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCIOV2_CRCI22 (rh) */
#define RBA_REG_PSI5_CRCIOV2_CRCI22_POS                                    RBA_REG_PSI5_UL(22)
#define RBA_REG_PSI5_CRCIOV2_CRCI22_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCIOV2_CRCI23 (rh) */
#define RBA_REG_PSI5_CRCIOV2_CRCI23_POS                                    RBA_REG_PSI5_UL(23)
#define RBA_REG_PSI5_CRCIOV2_CRCI23_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCIOV2_CRCI24 (rh) */
#define RBA_REG_PSI5_CRCIOV2_CRCI24_POS                                    RBA_REG_PSI5_UL(24)
#define RBA_REG_PSI5_CRCIOV2_CRCI24_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCIOV2_CRCI25 (rh) */
#define RBA_REG_PSI5_CRCIOV2_CRCI25_POS                                    RBA_REG_PSI5_UL(25)
#define RBA_REG_PSI5_CRCIOV2_CRCI25_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCIOV2_CRCI26 (rh) */
#define RBA_REG_PSI5_CRCIOV2_CRCI26_POS                                    RBA_REG_PSI5_UL(26)
#define RBA_REG_PSI5_CRCIOV2_CRCI26_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCIOV2_CRCI27 (rh) */
#define RBA_REG_PSI5_CRCIOV2_CRCI27_POS                                    RBA_REG_PSI5_UL(27)
#define RBA_REG_PSI5_CRCIOV2_CRCI27_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCIOV2_CRCI28 (rh) */
#define RBA_REG_PSI5_CRCIOV2_CRCI28_POS                                    RBA_REG_PSI5_UL(28)
#define RBA_REG_PSI5_CRCIOV2_CRCI28_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCIOV2_CRCI29 (rh) */
#define RBA_REG_PSI5_CRCIOV2_CRCI29_POS                                    RBA_REG_PSI5_UL(29)
#define RBA_REG_PSI5_CRCIOV2_CRCI29_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCIOV2_CRCI30 (rh) */
#define RBA_REG_PSI5_CRCIOV2_CRCI30_POS                                    RBA_REG_PSI5_UL(30)
#define RBA_REG_PSI5_CRCIOV2_CRCI30_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCIOV2_CRCI31 (rh) */
#define RBA_REG_PSI5_CRCIOV2_CRCI31_POS                                    RBA_REG_PSI5_UL(31)
#define RBA_REG_PSI5_CRCIOV2_CRCI31_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDIOV0_RDI0 (rh) */
#define RBA_REG_PSI5_RDIOV0_RDI0_POS                                       RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_RDIOV0_RDI0_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDIOV0_RDI1 (rh) */
#define RBA_REG_PSI5_RDIOV0_RDI1_POS                                       RBA_REG_PSI5_UL(1)
#define RBA_REG_PSI5_RDIOV0_RDI1_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDIOV0_RDI2 (rh) */
#define RBA_REG_PSI5_RDIOV0_RDI2_POS                                       RBA_REG_PSI5_UL(2)
#define RBA_REG_PSI5_RDIOV0_RDI2_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDIOV0_RDI3 (rh) */
#define RBA_REG_PSI5_RDIOV0_RDI3_POS                                       RBA_REG_PSI5_UL(3)
#define RBA_REG_PSI5_RDIOV0_RDI3_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDIOV0_RDI4 (rh) */
#define RBA_REG_PSI5_RDIOV0_RDI4_POS                                       RBA_REG_PSI5_UL(4)
#define RBA_REG_PSI5_RDIOV0_RDI4_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDIOV0_RDI5 (rh) */
#define RBA_REG_PSI5_RDIOV0_RDI5_POS                                       RBA_REG_PSI5_UL(5)
#define RBA_REG_PSI5_RDIOV0_RDI5_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDIOV0_RDI6 (rh) */
#define RBA_REG_PSI5_RDIOV0_RDI6_POS                                       RBA_REG_PSI5_UL(6)
#define RBA_REG_PSI5_RDIOV0_RDI6_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDIOV0_RDI7 (rh) */
#define RBA_REG_PSI5_RDIOV0_RDI7_POS                                       RBA_REG_PSI5_UL(7)
#define RBA_REG_PSI5_RDIOV0_RDI7_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDIOV0_RDI8 (rh) */
#define RBA_REG_PSI5_RDIOV0_RDI8_POS                                       RBA_REG_PSI5_UL(8)
#define RBA_REG_PSI5_RDIOV0_RDI8_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDIOV0_RDI9 (rh) */
#define RBA_REG_PSI5_RDIOV0_RDI9_POS                                       RBA_REG_PSI5_UL(9)
#define RBA_REG_PSI5_RDIOV0_RDI9_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDIOV0_RDI10 (rh) */
#define RBA_REG_PSI5_RDIOV0_RDI10_POS                                      RBA_REG_PSI5_UL(10)
#define RBA_REG_PSI5_RDIOV0_RDI10_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDIOV0_RDI11 (rh) */
#define RBA_REG_PSI5_RDIOV0_RDI11_POS                                      RBA_REG_PSI5_UL(11)
#define RBA_REG_PSI5_RDIOV0_RDI11_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDIOV0_RDI12 (rh) */
#define RBA_REG_PSI5_RDIOV0_RDI12_POS                                      RBA_REG_PSI5_UL(12)
#define RBA_REG_PSI5_RDIOV0_RDI12_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDIOV0_RDI13 (rh) */
#define RBA_REG_PSI5_RDIOV0_RDI13_POS                                      RBA_REG_PSI5_UL(13)
#define RBA_REG_PSI5_RDIOV0_RDI13_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDIOV0_RDI14 (rh) */
#define RBA_REG_PSI5_RDIOV0_RDI14_POS                                      RBA_REG_PSI5_UL(14)
#define RBA_REG_PSI5_RDIOV0_RDI14_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDIOV0_RDI15 (rh) */
#define RBA_REG_PSI5_RDIOV0_RDI15_POS                                      RBA_REG_PSI5_UL(15)
#define RBA_REG_PSI5_RDIOV0_RDI15_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDIOV0_RDI16 (rh) */
#define RBA_REG_PSI5_RDIOV0_RDI16_POS                                      RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_RDIOV0_RDI16_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDIOV0_RDI17 (rh) */
#define RBA_REG_PSI5_RDIOV0_RDI17_POS                                      RBA_REG_PSI5_UL(17)
#define RBA_REG_PSI5_RDIOV0_RDI17_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDIOV0_RDI18 (rh) */
#define RBA_REG_PSI5_RDIOV0_RDI18_POS                                      RBA_REG_PSI5_UL(18)
#define RBA_REG_PSI5_RDIOV0_RDI18_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDIOV0_RDI19 (rh) */
#define RBA_REG_PSI5_RDIOV0_RDI19_POS                                      RBA_REG_PSI5_UL(19)
#define RBA_REG_PSI5_RDIOV0_RDI19_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDIOV0_RDI20 (rh) */
#define RBA_REG_PSI5_RDIOV0_RDI20_POS                                      RBA_REG_PSI5_UL(20)
#define RBA_REG_PSI5_RDIOV0_RDI20_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDIOV0_RDI21 (rh) */
#define RBA_REG_PSI5_RDIOV0_RDI21_POS                                      RBA_REG_PSI5_UL(21)
#define RBA_REG_PSI5_RDIOV0_RDI21_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDIOV0_RDI22 (rh) */
#define RBA_REG_PSI5_RDIOV0_RDI22_POS                                      RBA_REG_PSI5_UL(22)
#define RBA_REG_PSI5_RDIOV0_RDI22_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDIOV0_RDI23 (rh) */
#define RBA_REG_PSI5_RDIOV0_RDI23_POS                                      RBA_REG_PSI5_UL(23)
#define RBA_REG_PSI5_RDIOV0_RDI23_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDIOV0_RDI24 (rh) */
#define RBA_REG_PSI5_RDIOV0_RDI24_POS                                      RBA_REG_PSI5_UL(24)
#define RBA_REG_PSI5_RDIOV0_RDI24_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDIOV0_RDI25 (rh) */
#define RBA_REG_PSI5_RDIOV0_RDI25_POS                                      RBA_REG_PSI5_UL(25)
#define RBA_REG_PSI5_RDIOV0_RDI25_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDIOV0_RDI26 (rh) */
#define RBA_REG_PSI5_RDIOV0_RDI26_POS                                      RBA_REG_PSI5_UL(26)
#define RBA_REG_PSI5_RDIOV0_RDI26_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDIOV0_RDI27 (rh) */
#define RBA_REG_PSI5_RDIOV0_RDI27_POS                                      RBA_REG_PSI5_UL(27)
#define RBA_REG_PSI5_RDIOV0_RDI27_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDIOV0_RDI28 (rh) */
#define RBA_REG_PSI5_RDIOV0_RDI28_POS                                      RBA_REG_PSI5_UL(28)
#define RBA_REG_PSI5_RDIOV0_RDI28_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDIOV0_RDI29 (rh) */
#define RBA_REG_PSI5_RDIOV0_RDI29_POS                                      RBA_REG_PSI5_UL(29)
#define RBA_REG_PSI5_RDIOV0_RDI29_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDIOV0_RDI30 (rh) */
#define RBA_REG_PSI5_RDIOV0_RDI30_POS                                      RBA_REG_PSI5_UL(30)
#define RBA_REG_PSI5_RDIOV0_RDI30_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDIOV0_RDI31 (rh) */
#define RBA_REG_PSI5_RDIOV0_RDI31_POS                                      RBA_REG_PSI5_UL(31)
#define RBA_REG_PSI5_RDIOV0_RDI31_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDIOV1_RDI0 (rh) */
#define RBA_REG_PSI5_RDIOV1_RDI0_POS                                       RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_RDIOV1_RDI0_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDIOV1_RDI1 (rh) */
#define RBA_REG_PSI5_RDIOV1_RDI1_POS                                       RBA_REG_PSI5_UL(1)
#define RBA_REG_PSI5_RDIOV1_RDI1_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDIOV1_RDI2 (rh) */
#define RBA_REG_PSI5_RDIOV1_RDI2_POS                                       RBA_REG_PSI5_UL(2)
#define RBA_REG_PSI5_RDIOV1_RDI2_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDIOV1_RDI3 (rh) */
#define RBA_REG_PSI5_RDIOV1_RDI3_POS                                       RBA_REG_PSI5_UL(3)
#define RBA_REG_PSI5_RDIOV1_RDI3_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDIOV1_RDI4 (rh) */
#define RBA_REG_PSI5_RDIOV1_RDI4_POS                                       RBA_REG_PSI5_UL(4)
#define RBA_REG_PSI5_RDIOV1_RDI4_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDIOV1_RDI5 (rh) */
#define RBA_REG_PSI5_RDIOV1_RDI5_POS                                       RBA_REG_PSI5_UL(5)
#define RBA_REG_PSI5_RDIOV1_RDI5_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDIOV1_RDI6 (rh) */
#define RBA_REG_PSI5_RDIOV1_RDI6_POS                                       RBA_REG_PSI5_UL(6)
#define RBA_REG_PSI5_RDIOV1_RDI6_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDIOV1_RDI7 (rh) */
#define RBA_REG_PSI5_RDIOV1_RDI7_POS                                       RBA_REG_PSI5_UL(7)
#define RBA_REG_PSI5_RDIOV1_RDI7_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDIOV1_RDI8 (rh) */
#define RBA_REG_PSI5_RDIOV1_RDI8_POS                                       RBA_REG_PSI5_UL(8)
#define RBA_REG_PSI5_RDIOV1_RDI8_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDIOV1_RDI9 (rh) */
#define RBA_REG_PSI5_RDIOV1_RDI9_POS                                       RBA_REG_PSI5_UL(9)
#define RBA_REG_PSI5_RDIOV1_RDI9_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDIOV1_RDI10 (rh) */
#define RBA_REG_PSI5_RDIOV1_RDI10_POS                                      RBA_REG_PSI5_UL(10)
#define RBA_REG_PSI5_RDIOV1_RDI10_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDIOV1_RDI11 (rh) */
#define RBA_REG_PSI5_RDIOV1_RDI11_POS                                      RBA_REG_PSI5_UL(11)
#define RBA_REG_PSI5_RDIOV1_RDI11_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDIOV1_RDI12 (rh) */
#define RBA_REG_PSI5_RDIOV1_RDI12_POS                                      RBA_REG_PSI5_UL(12)
#define RBA_REG_PSI5_RDIOV1_RDI12_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDIOV1_RDI13 (rh) */
#define RBA_REG_PSI5_RDIOV1_RDI13_POS                                      RBA_REG_PSI5_UL(13)
#define RBA_REG_PSI5_RDIOV1_RDI13_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDIOV1_RDI14 (rh) */
#define RBA_REG_PSI5_RDIOV1_RDI14_POS                                      RBA_REG_PSI5_UL(14)
#define RBA_REG_PSI5_RDIOV1_RDI14_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDIOV1_RDI15 (rh) */
#define RBA_REG_PSI5_RDIOV1_RDI15_POS                                      RBA_REG_PSI5_UL(15)
#define RBA_REG_PSI5_RDIOV1_RDI15_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDIOV1_RDI16 (rh) */
#define RBA_REG_PSI5_RDIOV1_RDI16_POS                                      RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_RDIOV1_RDI16_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDIOV1_RDI17 (rh) */
#define RBA_REG_PSI5_RDIOV1_RDI17_POS                                      RBA_REG_PSI5_UL(17)
#define RBA_REG_PSI5_RDIOV1_RDI17_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDIOV1_RDI18 (rh) */
#define RBA_REG_PSI5_RDIOV1_RDI18_POS                                      RBA_REG_PSI5_UL(18)
#define RBA_REG_PSI5_RDIOV1_RDI18_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDIOV1_RDI19 (rh) */
#define RBA_REG_PSI5_RDIOV1_RDI19_POS                                      RBA_REG_PSI5_UL(19)
#define RBA_REG_PSI5_RDIOV1_RDI19_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDIOV1_RDI20 (rh) */
#define RBA_REG_PSI5_RDIOV1_RDI20_POS                                      RBA_REG_PSI5_UL(20)
#define RBA_REG_PSI5_RDIOV1_RDI20_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDIOV1_RDI21 (rh) */
#define RBA_REG_PSI5_RDIOV1_RDI21_POS                                      RBA_REG_PSI5_UL(21)
#define RBA_REG_PSI5_RDIOV1_RDI21_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDIOV1_RDI22 (rh) */
#define RBA_REG_PSI5_RDIOV1_RDI22_POS                                      RBA_REG_PSI5_UL(22)
#define RBA_REG_PSI5_RDIOV1_RDI22_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDIOV1_RDI23 (rh) */
#define RBA_REG_PSI5_RDIOV1_RDI23_POS                                      RBA_REG_PSI5_UL(23)
#define RBA_REG_PSI5_RDIOV1_RDI23_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDIOV1_RDI24 (rh) */
#define RBA_REG_PSI5_RDIOV1_RDI24_POS                                      RBA_REG_PSI5_UL(24)
#define RBA_REG_PSI5_RDIOV1_RDI24_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDIOV1_RDI25 (rh) */
#define RBA_REG_PSI5_RDIOV1_RDI25_POS                                      RBA_REG_PSI5_UL(25)
#define RBA_REG_PSI5_RDIOV1_RDI25_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDIOV1_RDI26 (rh) */
#define RBA_REG_PSI5_RDIOV1_RDI26_POS                                      RBA_REG_PSI5_UL(26)
#define RBA_REG_PSI5_RDIOV1_RDI26_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDIOV1_RDI27 (rh) */
#define RBA_REG_PSI5_RDIOV1_RDI27_POS                                      RBA_REG_PSI5_UL(27)
#define RBA_REG_PSI5_RDIOV1_RDI27_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDIOV1_RDI28 (rh) */
#define RBA_REG_PSI5_RDIOV1_RDI28_POS                                      RBA_REG_PSI5_UL(28)
#define RBA_REG_PSI5_RDIOV1_RDI28_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDIOV1_RDI29 (rh) */
#define RBA_REG_PSI5_RDIOV1_RDI29_POS                                      RBA_REG_PSI5_UL(29)
#define RBA_REG_PSI5_RDIOV1_RDI29_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDIOV1_RDI30 (rh) */
#define RBA_REG_PSI5_RDIOV1_RDI30_POS                                      RBA_REG_PSI5_UL(30)
#define RBA_REG_PSI5_RDIOV1_RDI30_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDIOV1_RDI31 (rh) */
#define RBA_REG_PSI5_RDIOV1_RDI31_POS                                      RBA_REG_PSI5_UL(31)
#define RBA_REG_PSI5_RDIOV1_RDI31_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDIOV2_RDI0 (rh) */
#define RBA_REG_PSI5_RDIOV2_RDI0_POS                                       RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_RDIOV2_RDI0_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDIOV2_RDI1 (rh) */
#define RBA_REG_PSI5_RDIOV2_RDI1_POS                                       RBA_REG_PSI5_UL(1)
#define RBA_REG_PSI5_RDIOV2_RDI1_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDIOV2_RDI2 (rh) */
#define RBA_REG_PSI5_RDIOV2_RDI2_POS                                       RBA_REG_PSI5_UL(2)
#define RBA_REG_PSI5_RDIOV2_RDI2_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDIOV2_RDI3 (rh) */
#define RBA_REG_PSI5_RDIOV2_RDI3_POS                                       RBA_REG_PSI5_UL(3)
#define RBA_REG_PSI5_RDIOV2_RDI3_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDIOV2_RDI4 (rh) */
#define RBA_REG_PSI5_RDIOV2_RDI4_POS                                       RBA_REG_PSI5_UL(4)
#define RBA_REG_PSI5_RDIOV2_RDI4_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDIOV2_RDI5 (rh) */
#define RBA_REG_PSI5_RDIOV2_RDI5_POS                                       RBA_REG_PSI5_UL(5)
#define RBA_REG_PSI5_RDIOV2_RDI5_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDIOV2_RDI6 (rh) */
#define RBA_REG_PSI5_RDIOV2_RDI6_POS                                       RBA_REG_PSI5_UL(6)
#define RBA_REG_PSI5_RDIOV2_RDI6_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDIOV2_RDI7 (rh) */
#define RBA_REG_PSI5_RDIOV2_RDI7_POS                                       RBA_REG_PSI5_UL(7)
#define RBA_REG_PSI5_RDIOV2_RDI7_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDIOV2_RDI8 (rh) */
#define RBA_REG_PSI5_RDIOV2_RDI8_POS                                       RBA_REG_PSI5_UL(8)
#define RBA_REG_PSI5_RDIOV2_RDI8_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDIOV2_RDI9 (rh) */
#define RBA_REG_PSI5_RDIOV2_RDI9_POS                                       RBA_REG_PSI5_UL(9)
#define RBA_REG_PSI5_RDIOV2_RDI9_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDIOV2_RDI10 (rh) */
#define RBA_REG_PSI5_RDIOV2_RDI10_POS                                      RBA_REG_PSI5_UL(10)
#define RBA_REG_PSI5_RDIOV2_RDI10_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDIOV2_RDI11 (rh) */
#define RBA_REG_PSI5_RDIOV2_RDI11_POS                                      RBA_REG_PSI5_UL(11)
#define RBA_REG_PSI5_RDIOV2_RDI11_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDIOV2_RDI12 (rh) */
#define RBA_REG_PSI5_RDIOV2_RDI12_POS                                      RBA_REG_PSI5_UL(12)
#define RBA_REG_PSI5_RDIOV2_RDI12_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDIOV2_RDI13 (rh) */
#define RBA_REG_PSI5_RDIOV2_RDI13_POS                                      RBA_REG_PSI5_UL(13)
#define RBA_REG_PSI5_RDIOV2_RDI13_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDIOV2_RDI14 (rh) */
#define RBA_REG_PSI5_RDIOV2_RDI14_POS                                      RBA_REG_PSI5_UL(14)
#define RBA_REG_PSI5_RDIOV2_RDI14_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDIOV2_RDI15 (rh) */
#define RBA_REG_PSI5_RDIOV2_RDI15_POS                                      RBA_REG_PSI5_UL(15)
#define RBA_REG_PSI5_RDIOV2_RDI15_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDIOV2_RDI16 (rh) */
#define RBA_REG_PSI5_RDIOV2_RDI16_POS                                      RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_RDIOV2_RDI16_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDIOV2_RDI17 (rh) */
#define RBA_REG_PSI5_RDIOV2_RDI17_POS                                      RBA_REG_PSI5_UL(17)
#define RBA_REG_PSI5_RDIOV2_RDI17_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDIOV2_RDI18 (rh) */
#define RBA_REG_PSI5_RDIOV2_RDI18_POS                                      RBA_REG_PSI5_UL(18)
#define RBA_REG_PSI5_RDIOV2_RDI18_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDIOV2_RDI19 (rh) */
#define RBA_REG_PSI5_RDIOV2_RDI19_POS                                      RBA_REG_PSI5_UL(19)
#define RBA_REG_PSI5_RDIOV2_RDI19_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDIOV2_RDI20 (rh) */
#define RBA_REG_PSI5_RDIOV2_RDI20_POS                                      RBA_REG_PSI5_UL(20)
#define RBA_REG_PSI5_RDIOV2_RDI20_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDIOV2_RDI21 (rh) */
#define RBA_REG_PSI5_RDIOV2_RDI21_POS                                      RBA_REG_PSI5_UL(21)
#define RBA_REG_PSI5_RDIOV2_RDI21_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDIOV2_RDI22 (rh) */
#define RBA_REG_PSI5_RDIOV2_RDI22_POS                                      RBA_REG_PSI5_UL(22)
#define RBA_REG_PSI5_RDIOV2_RDI22_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDIOV2_RDI23 (rh) */
#define RBA_REG_PSI5_RDIOV2_RDI23_POS                                      RBA_REG_PSI5_UL(23)
#define RBA_REG_PSI5_RDIOV2_RDI23_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDIOV2_RDI24 (rh) */
#define RBA_REG_PSI5_RDIOV2_RDI24_POS                                      RBA_REG_PSI5_UL(24)
#define RBA_REG_PSI5_RDIOV2_RDI24_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDIOV2_RDI25 (rh) */
#define RBA_REG_PSI5_RDIOV2_RDI25_POS                                      RBA_REG_PSI5_UL(25)
#define RBA_REG_PSI5_RDIOV2_RDI25_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDIOV2_RDI26 (rh) */
#define RBA_REG_PSI5_RDIOV2_RDI26_POS                                      RBA_REG_PSI5_UL(26)
#define RBA_REG_PSI5_RDIOV2_RDI26_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDIOV2_RDI27 (rh) */
#define RBA_REG_PSI5_RDIOV2_RDI27_POS                                      RBA_REG_PSI5_UL(27)
#define RBA_REG_PSI5_RDIOV2_RDI27_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDIOV2_RDI28 (rh) */
#define RBA_REG_PSI5_RDIOV2_RDI28_POS                                      RBA_REG_PSI5_UL(28)
#define RBA_REG_PSI5_RDIOV2_RDI28_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDIOV2_RDI29 (rh) */
#define RBA_REG_PSI5_RDIOV2_RDI29_POS                                      RBA_REG_PSI5_UL(29)
#define RBA_REG_PSI5_RDIOV2_RDI29_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDIOV2_RDI30 (rh) */
#define RBA_REG_PSI5_RDIOV2_RDI30_POS                                      RBA_REG_PSI5_UL(30)
#define RBA_REG_PSI5_RDIOV2_RDI30_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDIOV2_RDI31 (rh) */
#define RBA_REG_PSI5_RDIOV2_RDI31_POS                                      RBA_REG_PSI5_UL(31)
#define RBA_REG_PSI5_RDIOV2_RDI31_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFIOV0_NFI0 (rh) */
#define RBA_REG_PSI5_NFIOV0_NFI0_POS                                       RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_NFIOV0_NFI0_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFIOV0_NFI1 (rh) */
#define RBA_REG_PSI5_NFIOV0_NFI1_POS                                       RBA_REG_PSI5_UL(1)
#define RBA_REG_PSI5_NFIOV0_NFI1_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFIOV0_NFI2 (rh) */
#define RBA_REG_PSI5_NFIOV0_NFI2_POS                                       RBA_REG_PSI5_UL(2)
#define RBA_REG_PSI5_NFIOV0_NFI2_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFIOV0_NFI3 (rh) */
#define RBA_REG_PSI5_NFIOV0_NFI3_POS                                       RBA_REG_PSI5_UL(3)
#define RBA_REG_PSI5_NFIOV0_NFI3_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFIOV0_NFI4 (rh) */
#define RBA_REG_PSI5_NFIOV0_NFI4_POS                                       RBA_REG_PSI5_UL(4)
#define RBA_REG_PSI5_NFIOV0_NFI4_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFIOV0_NFI5 (rh) */
#define RBA_REG_PSI5_NFIOV0_NFI5_POS                                       RBA_REG_PSI5_UL(5)
#define RBA_REG_PSI5_NFIOV0_NFI5_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFIOV0_NFI6 (rh) */
#define RBA_REG_PSI5_NFIOV0_NFI6_POS                                       RBA_REG_PSI5_UL(6)
#define RBA_REG_PSI5_NFIOV0_NFI6_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFIOV0_NFI7 (rh) */
#define RBA_REG_PSI5_NFIOV0_NFI7_POS                                       RBA_REG_PSI5_UL(7)
#define RBA_REG_PSI5_NFIOV0_NFI7_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFIOV0_NFI8 (rh) */
#define RBA_REG_PSI5_NFIOV0_NFI8_POS                                       RBA_REG_PSI5_UL(8)
#define RBA_REG_PSI5_NFIOV0_NFI8_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFIOV0_NFI9 (rh) */
#define RBA_REG_PSI5_NFIOV0_NFI9_POS                                       RBA_REG_PSI5_UL(9)
#define RBA_REG_PSI5_NFIOV0_NFI9_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFIOV0_NFI10 (rh) */
#define RBA_REG_PSI5_NFIOV0_NFI10_POS                                      RBA_REG_PSI5_UL(10)
#define RBA_REG_PSI5_NFIOV0_NFI10_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFIOV0_NFI11 (rh) */
#define RBA_REG_PSI5_NFIOV0_NFI11_POS                                      RBA_REG_PSI5_UL(11)
#define RBA_REG_PSI5_NFIOV0_NFI11_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFIOV0_NFI12 (rh) */
#define RBA_REG_PSI5_NFIOV0_NFI12_POS                                      RBA_REG_PSI5_UL(12)
#define RBA_REG_PSI5_NFIOV0_NFI12_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFIOV0_NFI13 (rh) */
#define RBA_REG_PSI5_NFIOV0_NFI13_POS                                      RBA_REG_PSI5_UL(13)
#define RBA_REG_PSI5_NFIOV0_NFI13_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFIOV0_NFI14 (rh) */
#define RBA_REG_PSI5_NFIOV0_NFI14_POS                                      RBA_REG_PSI5_UL(14)
#define RBA_REG_PSI5_NFIOV0_NFI14_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFIOV0_NFI15 (rh) */
#define RBA_REG_PSI5_NFIOV0_NFI15_POS                                      RBA_REG_PSI5_UL(15)
#define RBA_REG_PSI5_NFIOV0_NFI15_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFIOV0_NFI16 (rh) */
#define RBA_REG_PSI5_NFIOV0_NFI16_POS                                      RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_NFIOV0_NFI16_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFIOV0_NFI17 (rh) */
#define RBA_REG_PSI5_NFIOV0_NFI17_POS                                      RBA_REG_PSI5_UL(17)
#define RBA_REG_PSI5_NFIOV0_NFI17_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFIOV0_NFI18 (rh) */
#define RBA_REG_PSI5_NFIOV0_NFI18_POS                                      RBA_REG_PSI5_UL(18)
#define RBA_REG_PSI5_NFIOV0_NFI18_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFIOV0_NFI19 (rh) */
#define RBA_REG_PSI5_NFIOV0_NFI19_POS                                      RBA_REG_PSI5_UL(19)
#define RBA_REG_PSI5_NFIOV0_NFI19_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFIOV0_NFI20 (rh) */
#define RBA_REG_PSI5_NFIOV0_NFI20_POS                                      RBA_REG_PSI5_UL(20)
#define RBA_REG_PSI5_NFIOV0_NFI20_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFIOV0_NFI21 (rh) */
#define RBA_REG_PSI5_NFIOV0_NFI21_POS                                      RBA_REG_PSI5_UL(21)
#define RBA_REG_PSI5_NFIOV0_NFI21_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFIOV0_NFI22 (rh) */
#define RBA_REG_PSI5_NFIOV0_NFI22_POS                                      RBA_REG_PSI5_UL(22)
#define RBA_REG_PSI5_NFIOV0_NFI22_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFIOV0_NFI23 (rh) */
#define RBA_REG_PSI5_NFIOV0_NFI23_POS                                      RBA_REG_PSI5_UL(23)
#define RBA_REG_PSI5_NFIOV0_NFI23_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFIOV0_NFI24 (rh) */
#define RBA_REG_PSI5_NFIOV0_NFI24_POS                                      RBA_REG_PSI5_UL(24)
#define RBA_REG_PSI5_NFIOV0_NFI24_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFIOV0_NFI25 (rh) */
#define RBA_REG_PSI5_NFIOV0_NFI25_POS                                      RBA_REG_PSI5_UL(25)
#define RBA_REG_PSI5_NFIOV0_NFI25_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFIOV0_NFI26 (rh) */
#define RBA_REG_PSI5_NFIOV0_NFI26_POS                                      RBA_REG_PSI5_UL(26)
#define RBA_REG_PSI5_NFIOV0_NFI26_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFIOV0_NFI27 (rh) */
#define RBA_REG_PSI5_NFIOV0_NFI27_POS                                      RBA_REG_PSI5_UL(27)
#define RBA_REG_PSI5_NFIOV0_NFI27_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFIOV0_NFI28 (rh) */
#define RBA_REG_PSI5_NFIOV0_NFI28_POS                                      RBA_REG_PSI5_UL(28)
#define RBA_REG_PSI5_NFIOV0_NFI28_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFIOV0_NFI29 (rh) */
#define RBA_REG_PSI5_NFIOV0_NFI29_POS                                      RBA_REG_PSI5_UL(29)
#define RBA_REG_PSI5_NFIOV0_NFI29_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFIOV0_NFI30 (rh) */
#define RBA_REG_PSI5_NFIOV0_NFI30_POS                                      RBA_REG_PSI5_UL(30)
#define RBA_REG_PSI5_NFIOV0_NFI30_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFIOV0_NFI31 (rh) */
#define RBA_REG_PSI5_NFIOV0_NFI31_POS                                      RBA_REG_PSI5_UL(31)
#define RBA_REG_PSI5_NFIOV0_NFI31_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFIOV1_NFI0 (rh) */
#define RBA_REG_PSI5_NFIOV1_NFI0_POS                                       RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_NFIOV1_NFI0_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFIOV1_NFI1 (rh) */
#define RBA_REG_PSI5_NFIOV1_NFI1_POS                                       RBA_REG_PSI5_UL(1)
#define RBA_REG_PSI5_NFIOV1_NFI1_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFIOV1_NFI2 (rh) */
#define RBA_REG_PSI5_NFIOV1_NFI2_POS                                       RBA_REG_PSI5_UL(2)
#define RBA_REG_PSI5_NFIOV1_NFI2_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFIOV1_NFI3 (rh) */
#define RBA_REG_PSI5_NFIOV1_NFI3_POS                                       RBA_REG_PSI5_UL(3)
#define RBA_REG_PSI5_NFIOV1_NFI3_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFIOV1_NFI4 (rh) */
#define RBA_REG_PSI5_NFIOV1_NFI4_POS                                       RBA_REG_PSI5_UL(4)
#define RBA_REG_PSI5_NFIOV1_NFI4_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFIOV1_NFI5 (rh) */
#define RBA_REG_PSI5_NFIOV1_NFI5_POS                                       RBA_REG_PSI5_UL(5)
#define RBA_REG_PSI5_NFIOV1_NFI5_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFIOV1_NFI6 (rh) */
#define RBA_REG_PSI5_NFIOV1_NFI6_POS                                       RBA_REG_PSI5_UL(6)
#define RBA_REG_PSI5_NFIOV1_NFI6_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFIOV1_NFI7 (rh) */
#define RBA_REG_PSI5_NFIOV1_NFI7_POS                                       RBA_REG_PSI5_UL(7)
#define RBA_REG_PSI5_NFIOV1_NFI7_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFIOV1_NFI8 (rh) */
#define RBA_REG_PSI5_NFIOV1_NFI8_POS                                       RBA_REG_PSI5_UL(8)
#define RBA_REG_PSI5_NFIOV1_NFI8_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFIOV1_NFI9 (rh) */
#define RBA_REG_PSI5_NFIOV1_NFI9_POS                                       RBA_REG_PSI5_UL(9)
#define RBA_REG_PSI5_NFIOV1_NFI9_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFIOV1_NFI10 (rh) */
#define RBA_REG_PSI5_NFIOV1_NFI10_POS                                      RBA_REG_PSI5_UL(10)
#define RBA_REG_PSI5_NFIOV1_NFI10_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFIOV1_NFI11 (rh) */
#define RBA_REG_PSI5_NFIOV1_NFI11_POS                                      RBA_REG_PSI5_UL(11)
#define RBA_REG_PSI5_NFIOV1_NFI11_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFIOV1_NFI12 (rh) */
#define RBA_REG_PSI5_NFIOV1_NFI12_POS                                      RBA_REG_PSI5_UL(12)
#define RBA_REG_PSI5_NFIOV1_NFI12_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFIOV1_NFI13 (rh) */
#define RBA_REG_PSI5_NFIOV1_NFI13_POS                                      RBA_REG_PSI5_UL(13)
#define RBA_REG_PSI5_NFIOV1_NFI13_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFIOV1_NFI14 (rh) */
#define RBA_REG_PSI5_NFIOV1_NFI14_POS                                      RBA_REG_PSI5_UL(14)
#define RBA_REG_PSI5_NFIOV1_NFI14_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFIOV1_NFI15 (rh) */
#define RBA_REG_PSI5_NFIOV1_NFI15_POS                                      RBA_REG_PSI5_UL(15)
#define RBA_REG_PSI5_NFIOV1_NFI15_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFIOV1_NFI16 (rh) */
#define RBA_REG_PSI5_NFIOV1_NFI16_POS                                      RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_NFIOV1_NFI16_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFIOV1_NFI17 (rh) */
#define RBA_REG_PSI5_NFIOV1_NFI17_POS                                      RBA_REG_PSI5_UL(17)
#define RBA_REG_PSI5_NFIOV1_NFI17_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFIOV1_NFI18 (rh) */
#define RBA_REG_PSI5_NFIOV1_NFI18_POS                                      RBA_REG_PSI5_UL(18)
#define RBA_REG_PSI5_NFIOV1_NFI18_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFIOV1_NFI19 (rh) */
#define RBA_REG_PSI5_NFIOV1_NFI19_POS                                      RBA_REG_PSI5_UL(19)
#define RBA_REG_PSI5_NFIOV1_NFI19_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFIOV1_NFI20 (rh) */
#define RBA_REG_PSI5_NFIOV1_NFI20_POS                                      RBA_REG_PSI5_UL(20)
#define RBA_REG_PSI5_NFIOV1_NFI20_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFIOV1_NFI21 (rh) */
#define RBA_REG_PSI5_NFIOV1_NFI21_POS                                      RBA_REG_PSI5_UL(21)
#define RBA_REG_PSI5_NFIOV1_NFI21_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFIOV1_NFI22 (rh) */
#define RBA_REG_PSI5_NFIOV1_NFI22_POS                                      RBA_REG_PSI5_UL(22)
#define RBA_REG_PSI5_NFIOV1_NFI22_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFIOV1_NFI23 (rh) */
#define RBA_REG_PSI5_NFIOV1_NFI23_POS                                      RBA_REG_PSI5_UL(23)
#define RBA_REG_PSI5_NFIOV1_NFI23_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFIOV1_NFI24 (rh) */
#define RBA_REG_PSI5_NFIOV1_NFI24_POS                                      RBA_REG_PSI5_UL(24)
#define RBA_REG_PSI5_NFIOV1_NFI24_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFIOV1_NFI25 (rh) */
#define RBA_REG_PSI5_NFIOV1_NFI25_POS                                      RBA_REG_PSI5_UL(25)
#define RBA_REG_PSI5_NFIOV1_NFI25_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFIOV1_NFI26 (rh) */
#define RBA_REG_PSI5_NFIOV1_NFI26_POS                                      RBA_REG_PSI5_UL(26)
#define RBA_REG_PSI5_NFIOV1_NFI26_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFIOV1_NFI27 (rh) */
#define RBA_REG_PSI5_NFIOV1_NFI27_POS                                      RBA_REG_PSI5_UL(27)
#define RBA_REG_PSI5_NFIOV1_NFI27_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFIOV1_NFI28 (rh) */
#define RBA_REG_PSI5_NFIOV1_NFI28_POS                                      RBA_REG_PSI5_UL(28)
#define RBA_REG_PSI5_NFIOV1_NFI28_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFIOV1_NFI29 (rh) */
#define RBA_REG_PSI5_NFIOV1_NFI29_POS                                      RBA_REG_PSI5_UL(29)
#define RBA_REG_PSI5_NFIOV1_NFI29_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFIOV1_NFI30 (rh) */
#define RBA_REG_PSI5_NFIOV1_NFI30_POS                                      RBA_REG_PSI5_UL(30)
#define RBA_REG_PSI5_NFIOV1_NFI30_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFIOV1_NFI31 (rh) */
#define RBA_REG_PSI5_NFIOV1_NFI31_POS                                      RBA_REG_PSI5_UL(31)
#define RBA_REG_PSI5_NFIOV1_NFI31_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFIOV2_NFI0 (rh) */
#define RBA_REG_PSI5_NFIOV2_NFI0_POS                                       RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_NFIOV2_NFI0_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFIOV2_NFI1 (rh) */
#define RBA_REG_PSI5_NFIOV2_NFI1_POS                                       RBA_REG_PSI5_UL(1)
#define RBA_REG_PSI5_NFIOV2_NFI1_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFIOV2_NFI2 (rh) */
#define RBA_REG_PSI5_NFIOV2_NFI2_POS                                       RBA_REG_PSI5_UL(2)
#define RBA_REG_PSI5_NFIOV2_NFI2_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFIOV2_NFI3 (rh) */
#define RBA_REG_PSI5_NFIOV2_NFI3_POS                                       RBA_REG_PSI5_UL(3)
#define RBA_REG_PSI5_NFIOV2_NFI3_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFIOV2_NFI4 (rh) */
#define RBA_REG_PSI5_NFIOV2_NFI4_POS                                       RBA_REG_PSI5_UL(4)
#define RBA_REG_PSI5_NFIOV2_NFI4_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFIOV2_NFI5 (rh) */
#define RBA_REG_PSI5_NFIOV2_NFI5_POS                                       RBA_REG_PSI5_UL(5)
#define RBA_REG_PSI5_NFIOV2_NFI5_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFIOV2_NFI6 (rh) */
#define RBA_REG_PSI5_NFIOV2_NFI6_POS                                       RBA_REG_PSI5_UL(6)
#define RBA_REG_PSI5_NFIOV2_NFI6_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFIOV2_NFI7 (rh) */
#define RBA_REG_PSI5_NFIOV2_NFI7_POS                                       RBA_REG_PSI5_UL(7)
#define RBA_REG_PSI5_NFIOV2_NFI7_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFIOV2_NFI8 (rh) */
#define RBA_REG_PSI5_NFIOV2_NFI8_POS                                       RBA_REG_PSI5_UL(8)
#define RBA_REG_PSI5_NFIOV2_NFI8_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFIOV2_NFI9 (rh) */
#define RBA_REG_PSI5_NFIOV2_NFI9_POS                                       RBA_REG_PSI5_UL(9)
#define RBA_REG_PSI5_NFIOV2_NFI9_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFIOV2_NFI10 (rh) */
#define RBA_REG_PSI5_NFIOV2_NFI10_POS                                      RBA_REG_PSI5_UL(10)
#define RBA_REG_PSI5_NFIOV2_NFI10_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFIOV2_NFI11 (rh) */
#define RBA_REG_PSI5_NFIOV2_NFI11_POS                                      RBA_REG_PSI5_UL(11)
#define RBA_REG_PSI5_NFIOV2_NFI11_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFIOV2_NFI12 (rh) */
#define RBA_REG_PSI5_NFIOV2_NFI12_POS                                      RBA_REG_PSI5_UL(12)
#define RBA_REG_PSI5_NFIOV2_NFI12_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFIOV2_NFI13 (rh) */
#define RBA_REG_PSI5_NFIOV2_NFI13_POS                                      RBA_REG_PSI5_UL(13)
#define RBA_REG_PSI5_NFIOV2_NFI13_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFIOV2_NFI14 (rh) */
#define RBA_REG_PSI5_NFIOV2_NFI14_POS                                      RBA_REG_PSI5_UL(14)
#define RBA_REG_PSI5_NFIOV2_NFI14_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFIOV2_NFI15 (rh) */
#define RBA_REG_PSI5_NFIOV2_NFI15_POS                                      RBA_REG_PSI5_UL(15)
#define RBA_REG_PSI5_NFIOV2_NFI15_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFIOV2_NFI16 (rh) */
#define RBA_REG_PSI5_NFIOV2_NFI16_POS                                      RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_NFIOV2_NFI16_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFIOV2_NFI17 (rh) */
#define RBA_REG_PSI5_NFIOV2_NFI17_POS                                      RBA_REG_PSI5_UL(17)
#define RBA_REG_PSI5_NFIOV2_NFI17_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFIOV2_NFI18 (rh) */
#define RBA_REG_PSI5_NFIOV2_NFI18_POS                                      RBA_REG_PSI5_UL(18)
#define RBA_REG_PSI5_NFIOV2_NFI18_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFIOV2_NFI19 (rh) */
#define RBA_REG_PSI5_NFIOV2_NFI19_POS                                      RBA_REG_PSI5_UL(19)
#define RBA_REG_PSI5_NFIOV2_NFI19_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFIOV2_NFI20 (rh) */
#define RBA_REG_PSI5_NFIOV2_NFI20_POS                                      RBA_REG_PSI5_UL(20)
#define RBA_REG_PSI5_NFIOV2_NFI20_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFIOV2_NFI21 (rh) */
#define RBA_REG_PSI5_NFIOV2_NFI21_POS                                      RBA_REG_PSI5_UL(21)
#define RBA_REG_PSI5_NFIOV2_NFI21_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFIOV2_NFI22 (rh) */
#define RBA_REG_PSI5_NFIOV2_NFI22_POS                                      RBA_REG_PSI5_UL(22)
#define RBA_REG_PSI5_NFIOV2_NFI22_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFIOV2_NFI23 (rh) */
#define RBA_REG_PSI5_NFIOV2_NFI23_POS                                      RBA_REG_PSI5_UL(23)
#define RBA_REG_PSI5_NFIOV2_NFI23_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFIOV2_NFI24 (rh) */
#define RBA_REG_PSI5_NFIOV2_NFI24_POS                                      RBA_REG_PSI5_UL(24)
#define RBA_REG_PSI5_NFIOV2_NFI24_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFIOV2_NFI25 (rh) */
#define RBA_REG_PSI5_NFIOV2_NFI25_POS                                      RBA_REG_PSI5_UL(25)
#define RBA_REG_PSI5_NFIOV2_NFI25_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFIOV2_NFI26 (rh) */
#define RBA_REG_PSI5_NFIOV2_NFI26_POS                                      RBA_REG_PSI5_UL(26)
#define RBA_REG_PSI5_NFIOV2_NFI26_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFIOV2_NFI27 (rh) */
#define RBA_REG_PSI5_NFIOV2_NFI27_POS                                      RBA_REG_PSI5_UL(27)
#define RBA_REG_PSI5_NFIOV2_NFI27_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFIOV2_NFI28 (rh) */
#define RBA_REG_PSI5_NFIOV2_NFI28_POS                                      RBA_REG_PSI5_UL(28)
#define RBA_REG_PSI5_NFIOV2_NFI28_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFIOV2_NFI29 (rh) */
#define RBA_REG_PSI5_NFIOV2_NFI29_POS                                      RBA_REG_PSI5_UL(29)
#define RBA_REG_PSI5_NFIOV2_NFI29_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFIOV2_NFI30 (rh) */
#define RBA_REG_PSI5_NFIOV2_NFI30_POS                                      RBA_REG_PSI5_UL(30)
#define RBA_REG_PSI5_NFIOV2_NFI30_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFIOV2_NFI31 (rh) */
#define RBA_REG_PSI5_NFIOV2_NFI31_POS                                      RBA_REG_PSI5_UL(31)
#define RBA_REG_PSI5_NFIOV2_NFI31_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEIOV0_MEI0 (rh) */
#define RBA_REG_PSI5_MEIOV0_MEI0_POS                                       RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_MEIOV0_MEI0_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEIOV0_MEI1 (rh) */
#define RBA_REG_PSI5_MEIOV0_MEI1_POS                                       RBA_REG_PSI5_UL(1)
#define RBA_REG_PSI5_MEIOV0_MEI1_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEIOV0_MEI2 (rh) */
#define RBA_REG_PSI5_MEIOV0_MEI2_POS                                       RBA_REG_PSI5_UL(2)
#define RBA_REG_PSI5_MEIOV0_MEI2_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEIOV0_MEI3 (rh) */
#define RBA_REG_PSI5_MEIOV0_MEI3_POS                                       RBA_REG_PSI5_UL(3)
#define RBA_REG_PSI5_MEIOV0_MEI3_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEIOV0_MEI4 (rh) */
#define RBA_REG_PSI5_MEIOV0_MEI4_POS                                       RBA_REG_PSI5_UL(4)
#define RBA_REG_PSI5_MEIOV0_MEI4_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEIOV0_MEI5 (rh) */
#define RBA_REG_PSI5_MEIOV0_MEI5_POS                                       RBA_REG_PSI5_UL(5)
#define RBA_REG_PSI5_MEIOV0_MEI5_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEIOV0_MEI6 (rh) */
#define RBA_REG_PSI5_MEIOV0_MEI6_POS                                       RBA_REG_PSI5_UL(6)
#define RBA_REG_PSI5_MEIOV0_MEI6_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEIOV0_MEI7 (rh) */
#define RBA_REG_PSI5_MEIOV0_MEI7_POS                                       RBA_REG_PSI5_UL(7)
#define RBA_REG_PSI5_MEIOV0_MEI7_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEIOV0_MEI8 (rh) */
#define RBA_REG_PSI5_MEIOV0_MEI8_POS                                       RBA_REG_PSI5_UL(8)
#define RBA_REG_PSI5_MEIOV0_MEI8_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEIOV0_MEI9 (rh) */
#define RBA_REG_PSI5_MEIOV0_MEI9_POS                                       RBA_REG_PSI5_UL(9)
#define RBA_REG_PSI5_MEIOV0_MEI9_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEIOV0_MEI10 (rh) */
#define RBA_REG_PSI5_MEIOV0_MEI10_POS                                      RBA_REG_PSI5_UL(10)
#define RBA_REG_PSI5_MEIOV0_MEI10_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEIOV0_MEI11 (rh) */
#define RBA_REG_PSI5_MEIOV0_MEI11_POS                                      RBA_REG_PSI5_UL(11)
#define RBA_REG_PSI5_MEIOV0_MEI11_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEIOV0_MEI12 (rh) */
#define RBA_REG_PSI5_MEIOV0_MEI12_POS                                      RBA_REG_PSI5_UL(12)
#define RBA_REG_PSI5_MEIOV0_MEI12_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEIOV0_MEI13 (rh) */
#define RBA_REG_PSI5_MEIOV0_MEI13_POS                                      RBA_REG_PSI5_UL(13)
#define RBA_REG_PSI5_MEIOV0_MEI13_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEIOV0_MEI14 (rh) */
#define RBA_REG_PSI5_MEIOV0_MEI14_POS                                      RBA_REG_PSI5_UL(14)
#define RBA_REG_PSI5_MEIOV0_MEI14_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEIOV0_MEI15 (rh) */
#define RBA_REG_PSI5_MEIOV0_MEI15_POS                                      RBA_REG_PSI5_UL(15)
#define RBA_REG_PSI5_MEIOV0_MEI15_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEIOV0_MEI16 (rh) */
#define RBA_REG_PSI5_MEIOV0_MEI16_POS                                      RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_MEIOV0_MEI16_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEIOV0_MEI17 (rh) */
#define RBA_REG_PSI5_MEIOV0_MEI17_POS                                      RBA_REG_PSI5_UL(17)
#define RBA_REG_PSI5_MEIOV0_MEI17_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEIOV0_MEI18 (rh) */
#define RBA_REG_PSI5_MEIOV0_MEI18_POS                                      RBA_REG_PSI5_UL(18)
#define RBA_REG_PSI5_MEIOV0_MEI18_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEIOV0_MEI19 (rh) */
#define RBA_REG_PSI5_MEIOV0_MEI19_POS                                      RBA_REG_PSI5_UL(19)
#define RBA_REG_PSI5_MEIOV0_MEI19_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEIOV0_MEI20 (rh) */
#define RBA_REG_PSI5_MEIOV0_MEI20_POS                                      RBA_REG_PSI5_UL(20)
#define RBA_REG_PSI5_MEIOV0_MEI20_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEIOV0_MEI21 (rh) */
#define RBA_REG_PSI5_MEIOV0_MEI21_POS                                      RBA_REG_PSI5_UL(21)
#define RBA_REG_PSI5_MEIOV0_MEI21_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEIOV0_MEI22 (rh) */
#define RBA_REG_PSI5_MEIOV0_MEI22_POS                                      RBA_REG_PSI5_UL(22)
#define RBA_REG_PSI5_MEIOV0_MEI22_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEIOV0_MEI23 (rh) */
#define RBA_REG_PSI5_MEIOV0_MEI23_POS                                      RBA_REG_PSI5_UL(23)
#define RBA_REG_PSI5_MEIOV0_MEI23_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEIOV0_MEI24 (rh) */
#define RBA_REG_PSI5_MEIOV0_MEI24_POS                                      RBA_REG_PSI5_UL(24)
#define RBA_REG_PSI5_MEIOV0_MEI24_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEIOV0_MEI25 (rh) */
#define RBA_REG_PSI5_MEIOV0_MEI25_POS                                      RBA_REG_PSI5_UL(25)
#define RBA_REG_PSI5_MEIOV0_MEI25_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEIOV0_MEI26 (rh) */
#define RBA_REG_PSI5_MEIOV0_MEI26_POS                                      RBA_REG_PSI5_UL(26)
#define RBA_REG_PSI5_MEIOV0_MEI26_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEIOV0_MEI27 (rh) */
#define RBA_REG_PSI5_MEIOV0_MEI27_POS                                      RBA_REG_PSI5_UL(27)
#define RBA_REG_PSI5_MEIOV0_MEI27_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEIOV0_MEI28 (rh) */
#define RBA_REG_PSI5_MEIOV0_MEI28_POS                                      RBA_REG_PSI5_UL(28)
#define RBA_REG_PSI5_MEIOV0_MEI28_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEIOV0_MEI29 (rh) */
#define RBA_REG_PSI5_MEIOV0_MEI29_POS                                      RBA_REG_PSI5_UL(29)
#define RBA_REG_PSI5_MEIOV0_MEI29_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEIOV0_MEI30 (rh) */
#define RBA_REG_PSI5_MEIOV0_MEI30_POS                                      RBA_REG_PSI5_UL(30)
#define RBA_REG_PSI5_MEIOV0_MEI30_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEIOV0_MEI31 (rh) */
#define RBA_REG_PSI5_MEIOV0_MEI31_POS                                      RBA_REG_PSI5_UL(31)
#define RBA_REG_PSI5_MEIOV0_MEI31_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEIOV1_MEI0 (rh) */
#define RBA_REG_PSI5_MEIOV1_MEI0_POS                                       RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_MEIOV1_MEI0_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEIOV1_MEI1 (rh) */
#define RBA_REG_PSI5_MEIOV1_MEI1_POS                                       RBA_REG_PSI5_UL(1)
#define RBA_REG_PSI5_MEIOV1_MEI1_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEIOV1_MEI2 (rh) */
#define RBA_REG_PSI5_MEIOV1_MEI2_POS                                       RBA_REG_PSI5_UL(2)
#define RBA_REG_PSI5_MEIOV1_MEI2_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEIOV1_MEI3 (rh) */
#define RBA_REG_PSI5_MEIOV1_MEI3_POS                                       RBA_REG_PSI5_UL(3)
#define RBA_REG_PSI5_MEIOV1_MEI3_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEIOV1_MEI4 (rh) */
#define RBA_REG_PSI5_MEIOV1_MEI4_POS                                       RBA_REG_PSI5_UL(4)
#define RBA_REG_PSI5_MEIOV1_MEI4_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEIOV1_MEI5 (rh) */
#define RBA_REG_PSI5_MEIOV1_MEI5_POS                                       RBA_REG_PSI5_UL(5)
#define RBA_REG_PSI5_MEIOV1_MEI5_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEIOV1_MEI6 (rh) */
#define RBA_REG_PSI5_MEIOV1_MEI6_POS                                       RBA_REG_PSI5_UL(6)
#define RBA_REG_PSI5_MEIOV1_MEI6_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEIOV1_MEI7 (rh) */
#define RBA_REG_PSI5_MEIOV1_MEI7_POS                                       RBA_REG_PSI5_UL(7)
#define RBA_REG_PSI5_MEIOV1_MEI7_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEIOV1_MEI8 (rh) */
#define RBA_REG_PSI5_MEIOV1_MEI8_POS                                       RBA_REG_PSI5_UL(8)
#define RBA_REG_PSI5_MEIOV1_MEI8_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEIOV1_MEI9 (rh) */
#define RBA_REG_PSI5_MEIOV1_MEI9_POS                                       RBA_REG_PSI5_UL(9)
#define RBA_REG_PSI5_MEIOV1_MEI9_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEIOV1_MEI10 (rh) */
#define RBA_REG_PSI5_MEIOV1_MEI10_POS                                      RBA_REG_PSI5_UL(10)
#define RBA_REG_PSI5_MEIOV1_MEI10_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEIOV1_MEI11 (rh) */
#define RBA_REG_PSI5_MEIOV1_MEI11_POS                                      RBA_REG_PSI5_UL(11)
#define RBA_REG_PSI5_MEIOV1_MEI11_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEIOV1_MEI12 (rh) */
#define RBA_REG_PSI5_MEIOV1_MEI12_POS                                      RBA_REG_PSI5_UL(12)
#define RBA_REG_PSI5_MEIOV1_MEI12_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEIOV1_MEI13 (rh) */
#define RBA_REG_PSI5_MEIOV1_MEI13_POS                                      RBA_REG_PSI5_UL(13)
#define RBA_REG_PSI5_MEIOV1_MEI13_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEIOV1_MEI14 (rh) */
#define RBA_REG_PSI5_MEIOV1_MEI14_POS                                      RBA_REG_PSI5_UL(14)
#define RBA_REG_PSI5_MEIOV1_MEI14_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEIOV1_MEI15 (rh) */
#define RBA_REG_PSI5_MEIOV1_MEI15_POS                                      RBA_REG_PSI5_UL(15)
#define RBA_REG_PSI5_MEIOV1_MEI15_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEIOV1_MEI16 (rh) */
#define RBA_REG_PSI5_MEIOV1_MEI16_POS                                      RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_MEIOV1_MEI16_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEIOV1_MEI17 (rh) */
#define RBA_REG_PSI5_MEIOV1_MEI17_POS                                      RBA_REG_PSI5_UL(17)
#define RBA_REG_PSI5_MEIOV1_MEI17_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEIOV1_MEI18 (rh) */
#define RBA_REG_PSI5_MEIOV1_MEI18_POS                                      RBA_REG_PSI5_UL(18)
#define RBA_REG_PSI5_MEIOV1_MEI18_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEIOV1_MEI19 (rh) */
#define RBA_REG_PSI5_MEIOV1_MEI19_POS                                      RBA_REG_PSI5_UL(19)
#define RBA_REG_PSI5_MEIOV1_MEI19_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEIOV1_MEI20 (rh) */
#define RBA_REG_PSI5_MEIOV1_MEI20_POS                                      RBA_REG_PSI5_UL(20)
#define RBA_REG_PSI5_MEIOV1_MEI20_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEIOV1_MEI21 (rh) */
#define RBA_REG_PSI5_MEIOV1_MEI21_POS                                      RBA_REG_PSI5_UL(21)
#define RBA_REG_PSI5_MEIOV1_MEI21_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEIOV1_MEI22 (rh) */
#define RBA_REG_PSI5_MEIOV1_MEI22_POS                                      RBA_REG_PSI5_UL(22)
#define RBA_REG_PSI5_MEIOV1_MEI22_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEIOV1_MEI23 (rh) */
#define RBA_REG_PSI5_MEIOV1_MEI23_POS                                      RBA_REG_PSI5_UL(23)
#define RBA_REG_PSI5_MEIOV1_MEI23_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEIOV1_MEI24 (rh) */
#define RBA_REG_PSI5_MEIOV1_MEI24_POS                                      RBA_REG_PSI5_UL(24)
#define RBA_REG_PSI5_MEIOV1_MEI24_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEIOV1_MEI25 (rh) */
#define RBA_REG_PSI5_MEIOV1_MEI25_POS                                      RBA_REG_PSI5_UL(25)
#define RBA_REG_PSI5_MEIOV1_MEI25_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEIOV1_MEI26 (rh) */
#define RBA_REG_PSI5_MEIOV1_MEI26_POS                                      RBA_REG_PSI5_UL(26)
#define RBA_REG_PSI5_MEIOV1_MEI26_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEIOV1_MEI27 (rh) */
#define RBA_REG_PSI5_MEIOV1_MEI27_POS                                      RBA_REG_PSI5_UL(27)
#define RBA_REG_PSI5_MEIOV1_MEI27_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEIOV1_MEI28 (rh) */
#define RBA_REG_PSI5_MEIOV1_MEI28_POS                                      RBA_REG_PSI5_UL(28)
#define RBA_REG_PSI5_MEIOV1_MEI28_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEIOV1_MEI29 (rh) */
#define RBA_REG_PSI5_MEIOV1_MEI29_POS                                      RBA_REG_PSI5_UL(29)
#define RBA_REG_PSI5_MEIOV1_MEI29_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEIOV1_MEI30 (rh) */
#define RBA_REG_PSI5_MEIOV1_MEI30_POS                                      RBA_REG_PSI5_UL(30)
#define RBA_REG_PSI5_MEIOV1_MEI30_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEIOV1_MEI31 (rh) */
#define RBA_REG_PSI5_MEIOV1_MEI31_POS                                      RBA_REG_PSI5_UL(31)
#define RBA_REG_PSI5_MEIOV1_MEI31_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEIOV2_MEI0 (rh) */
#define RBA_REG_PSI5_MEIOV2_MEI0_POS                                       RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_MEIOV2_MEI0_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEIOV2_MEI1 (rh) */
#define RBA_REG_PSI5_MEIOV2_MEI1_POS                                       RBA_REG_PSI5_UL(1)
#define RBA_REG_PSI5_MEIOV2_MEI1_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEIOV2_MEI2 (rh) */
#define RBA_REG_PSI5_MEIOV2_MEI2_POS                                       RBA_REG_PSI5_UL(2)
#define RBA_REG_PSI5_MEIOV2_MEI2_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEIOV2_MEI3 (rh) */
#define RBA_REG_PSI5_MEIOV2_MEI3_POS                                       RBA_REG_PSI5_UL(3)
#define RBA_REG_PSI5_MEIOV2_MEI3_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEIOV2_MEI4 (rh) */
#define RBA_REG_PSI5_MEIOV2_MEI4_POS                                       RBA_REG_PSI5_UL(4)
#define RBA_REG_PSI5_MEIOV2_MEI4_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEIOV2_MEI5 (rh) */
#define RBA_REG_PSI5_MEIOV2_MEI5_POS                                       RBA_REG_PSI5_UL(5)
#define RBA_REG_PSI5_MEIOV2_MEI5_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEIOV2_MEI6 (rh) */
#define RBA_REG_PSI5_MEIOV2_MEI6_POS                                       RBA_REG_PSI5_UL(6)
#define RBA_REG_PSI5_MEIOV2_MEI6_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEIOV2_MEI7 (rh) */
#define RBA_REG_PSI5_MEIOV2_MEI7_POS                                       RBA_REG_PSI5_UL(7)
#define RBA_REG_PSI5_MEIOV2_MEI7_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEIOV2_MEI8 (rh) */
#define RBA_REG_PSI5_MEIOV2_MEI8_POS                                       RBA_REG_PSI5_UL(8)
#define RBA_REG_PSI5_MEIOV2_MEI8_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEIOV2_MEI9 (rh) */
#define RBA_REG_PSI5_MEIOV2_MEI9_POS                                       RBA_REG_PSI5_UL(9)
#define RBA_REG_PSI5_MEIOV2_MEI9_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEIOV2_MEI10 (rh) */
#define RBA_REG_PSI5_MEIOV2_MEI10_POS                                      RBA_REG_PSI5_UL(10)
#define RBA_REG_PSI5_MEIOV2_MEI10_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEIOV2_MEI11 (rh) */
#define RBA_REG_PSI5_MEIOV2_MEI11_POS                                      RBA_REG_PSI5_UL(11)
#define RBA_REG_PSI5_MEIOV2_MEI11_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEIOV2_MEI12 (rh) */
#define RBA_REG_PSI5_MEIOV2_MEI12_POS                                      RBA_REG_PSI5_UL(12)
#define RBA_REG_PSI5_MEIOV2_MEI12_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEIOV2_MEI13 (rh) */
#define RBA_REG_PSI5_MEIOV2_MEI13_POS                                      RBA_REG_PSI5_UL(13)
#define RBA_REG_PSI5_MEIOV2_MEI13_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEIOV2_MEI14 (rh) */
#define RBA_REG_PSI5_MEIOV2_MEI14_POS                                      RBA_REG_PSI5_UL(14)
#define RBA_REG_PSI5_MEIOV2_MEI14_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEIOV2_MEI15 (rh) */
#define RBA_REG_PSI5_MEIOV2_MEI15_POS                                      RBA_REG_PSI5_UL(15)
#define RBA_REG_PSI5_MEIOV2_MEI15_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEIOV2_MEI16 (rh) */
#define RBA_REG_PSI5_MEIOV2_MEI16_POS                                      RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_MEIOV2_MEI16_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEIOV2_MEI17 (rh) */
#define RBA_REG_PSI5_MEIOV2_MEI17_POS                                      RBA_REG_PSI5_UL(17)
#define RBA_REG_PSI5_MEIOV2_MEI17_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEIOV2_MEI18 (rh) */
#define RBA_REG_PSI5_MEIOV2_MEI18_POS                                      RBA_REG_PSI5_UL(18)
#define RBA_REG_PSI5_MEIOV2_MEI18_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEIOV2_MEI19 (rh) */
#define RBA_REG_PSI5_MEIOV2_MEI19_POS                                      RBA_REG_PSI5_UL(19)
#define RBA_REG_PSI5_MEIOV2_MEI19_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEIOV2_MEI20 (rh) */
#define RBA_REG_PSI5_MEIOV2_MEI20_POS                                      RBA_REG_PSI5_UL(20)
#define RBA_REG_PSI5_MEIOV2_MEI20_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEIOV2_MEI21 (rh) */
#define RBA_REG_PSI5_MEIOV2_MEI21_POS                                      RBA_REG_PSI5_UL(21)
#define RBA_REG_PSI5_MEIOV2_MEI21_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEIOV2_MEI22 (rh) */
#define RBA_REG_PSI5_MEIOV2_MEI22_POS                                      RBA_REG_PSI5_UL(22)
#define RBA_REG_PSI5_MEIOV2_MEI22_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEIOV2_MEI23 (rh) */
#define RBA_REG_PSI5_MEIOV2_MEI23_POS                                      RBA_REG_PSI5_UL(23)
#define RBA_REG_PSI5_MEIOV2_MEI23_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEIOV2_MEI24 (rh) */
#define RBA_REG_PSI5_MEIOV2_MEI24_POS                                      RBA_REG_PSI5_UL(24)
#define RBA_REG_PSI5_MEIOV2_MEI24_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEIOV2_MEI25 (rh) */
#define RBA_REG_PSI5_MEIOV2_MEI25_POS                                      RBA_REG_PSI5_UL(25)
#define RBA_REG_PSI5_MEIOV2_MEI25_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEIOV2_MEI26 (rh) */
#define RBA_REG_PSI5_MEIOV2_MEI26_POS                                      RBA_REG_PSI5_UL(26)
#define RBA_REG_PSI5_MEIOV2_MEI26_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEIOV2_MEI27 (rh) */
#define RBA_REG_PSI5_MEIOV2_MEI27_POS                                      RBA_REG_PSI5_UL(27)
#define RBA_REG_PSI5_MEIOV2_MEI27_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEIOV2_MEI28 (rh) */
#define RBA_REG_PSI5_MEIOV2_MEI28_POS                                      RBA_REG_PSI5_UL(28)
#define RBA_REG_PSI5_MEIOV2_MEI28_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEIOV2_MEI29 (rh) */
#define RBA_REG_PSI5_MEIOV2_MEI29_POS                                      RBA_REG_PSI5_UL(29)
#define RBA_REG_PSI5_MEIOV2_MEI29_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEIOV2_MEI30 (rh) */
#define RBA_REG_PSI5_MEIOV2_MEI30_POS                                      RBA_REG_PSI5_UL(30)
#define RBA_REG_PSI5_MEIOV2_MEI30_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEIOV2_MEI31 (rh) */
#define RBA_REG_PSI5_MEIOV2_MEI31_POS                                      RBA_REG_PSI5_UL(31)
#define RBA_REG_PSI5_MEIOV2_MEI31_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSISET0_RSI0 (w) */
#define RBA_REG_PSI5_RSISET0_RSI0_POS                                      RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_RSISET0_RSI0_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSISET0_RSI1 (w) */
#define RBA_REG_PSI5_RSISET0_RSI1_POS                                      RBA_REG_PSI5_UL(1)
#define RBA_REG_PSI5_RSISET0_RSI1_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSISET0_RSI2 (w) */
#define RBA_REG_PSI5_RSISET0_RSI2_POS                                      RBA_REG_PSI5_UL(2)
#define RBA_REG_PSI5_RSISET0_RSI2_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSISET0_RSI3 (w) */
#define RBA_REG_PSI5_RSISET0_RSI3_POS                                      RBA_REG_PSI5_UL(3)
#define RBA_REG_PSI5_RSISET0_RSI3_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSISET0_RSI4 (w) */
#define RBA_REG_PSI5_RSISET0_RSI4_POS                                      RBA_REG_PSI5_UL(4)
#define RBA_REG_PSI5_RSISET0_RSI4_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSISET0_RSI5 (w) */
#define RBA_REG_PSI5_RSISET0_RSI5_POS                                      RBA_REG_PSI5_UL(5)
#define RBA_REG_PSI5_RSISET0_RSI5_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSISET0_RSI6 (w) */
#define RBA_REG_PSI5_RSISET0_RSI6_POS                                      RBA_REG_PSI5_UL(6)
#define RBA_REG_PSI5_RSISET0_RSI6_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSISET0_RSI7 (w) */
#define RBA_REG_PSI5_RSISET0_RSI7_POS                                      RBA_REG_PSI5_UL(7)
#define RBA_REG_PSI5_RSISET0_RSI7_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSISET0_RSI8 (w) */
#define RBA_REG_PSI5_RSISET0_RSI8_POS                                      RBA_REG_PSI5_UL(8)
#define RBA_REG_PSI5_RSISET0_RSI8_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSISET0_RSI9 (w) */
#define RBA_REG_PSI5_RSISET0_RSI9_POS                                      RBA_REG_PSI5_UL(9)
#define RBA_REG_PSI5_RSISET0_RSI9_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSISET0_RSI10 (w) */
#define RBA_REG_PSI5_RSISET0_RSI10_POS                                     RBA_REG_PSI5_UL(10)
#define RBA_REG_PSI5_RSISET0_RSI10_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSISET0_RSI11 (w) */
#define RBA_REG_PSI5_RSISET0_RSI11_POS                                     RBA_REG_PSI5_UL(11)
#define RBA_REG_PSI5_RSISET0_RSI11_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSISET0_RSI12 (w) */
#define RBA_REG_PSI5_RSISET0_RSI12_POS                                     RBA_REG_PSI5_UL(12)
#define RBA_REG_PSI5_RSISET0_RSI12_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSISET0_RSI13 (w) */
#define RBA_REG_PSI5_RSISET0_RSI13_POS                                     RBA_REG_PSI5_UL(13)
#define RBA_REG_PSI5_RSISET0_RSI13_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSISET0_RSI14 (w) */
#define RBA_REG_PSI5_RSISET0_RSI14_POS                                     RBA_REG_PSI5_UL(14)
#define RBA_REG_PSI5_RSISET0_RSI14_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSISET0_RSI15 (w) */
#define RBA_REG_PSI5_RSISET0_RSI15_POS                                     RBA_REG_PSI5_UL(15)
#define RBA_REG_PSI5_RSISET0_RSI15_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSISET0_RSI16 (w) */
#define RBA_REG_PSI5_RSISET0_RSI16_POS                                     RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_RSISET0_RSI16_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSISET0_RSI17 (w) */
#define RBA_REG_PSI5_RSISET0_RSI17_POS                                     RBA_REG_PSI5_UL(17)
#define RBA_REG_PSI5_RSISET0_RSI17_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSISET0_RSI18 (w) */
#define RBA_REG_PSI5_RSISET0_RSI18_POS                                     RBA_REG_PSI5_UL(18)
#define RBA_REG_PSI5_RSISET0_RSI18_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSISET0_RSI19 (w) */
#define RBA_REG_PSI5_RSISET0_RSI19_POS                                     RBA_REG_PSI5_UL(19)
#define RBA_REG_PSI5_RSISET0_RSI19_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSISET0_RSI20 (w) */
#define RBA_REG_PSI5_RSISET0_RSI20_POS                                     RBA_REG_PSI5_UL(20)
#define RBA_REG_PSI5_RSISET0_RSI20_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSISET0_RSI21 (w) */
#define RBA_REG_PSI5_RSISET0_RSI21_POS                                     RBA_REG_PSI5_UL(21)
#define RBA_REG_PSI5_RSISET0_RSI21_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSISET0_RSI22 (w) */
#define RBA_REG_PSI5_RSISET0_RSI22_POS                                     RBA_REG_PSI5_UL(22)
#define RBA_REG_PSI5_RSISET0_RSI22_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSISET0_RSI23 (w) */
#define RBA_REG_PSI5_RSISET0_RSI23_POS                                     RBA_REG_PSI5_UL(23)
#define RBA_REG_PSI5_RSISET0_RSI23_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSISET0_RSI24 (w) */
#define RBA_REG_PSI5_RSISET0_RSI24_POS                                     RBA_REG_PSI5_UL(24)
#define RBA_REG_PSI5_RSISET0_RSI24_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSISET0_RSI25 (w) */
#define RBA_REG_PSI5_RSISET0_RSI25_POS                                     RBA_REG_PSI5_UL(25)
#define RBA_REG_PSI5_RSISET0_RSI25_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSISET0_RSI26 (w) */
#define RBA_REG_PSI5_RSISET0_RSI26_POS                                     RBA_REG_PSI5_UL(26)
#define RBA_REG_PSI5_RSISET0_RSI26_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSISET0_RSI27 (w) */
#define RBA_REG_PSI5_RSISET0_RSI27_POS                                     RBA_REG_PSI5_UL(27)
#define RBA_REG_PSI5_RSISET0_RSI27_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSISET0_RSI28 (w) */
#define RBA_REG_PSI5_RSISET0_RSI28_POS                                     RBA_REG_PSI5_UL(28)
#define RBA_REG_PSI5_RSISET0_RSI28_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSISET0_RSI29 (w) */
#define RBA_REG_PSI5_RSISET0_RSI29_POS                                     RBA_REG_PSI5_UL(29)
#define RBA_REG_PSI5_RSISET0_RSI29_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSISET0_RSI30 (w) */
#define RBA_REG_PSI5_RSISET0_RSI30_POS                                     RBA_REG_PSI5_UL(30)
#define RBA_REG_PSI5_RSISET0_RSI30_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSISET0_RSI31 (w) */
#define RBA_REG_PSI5_RSISET0_RSI31_POS                                     RBA_REG_PSI5_UL(31)
#define RBA_REG_PSI5_RSISET0_RSI31_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSISET1_RSI0 (w) */
#define RBA_REG_PSI5_RSISET1_RSI0_POS                                      RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_RSISET1_RSI0_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSISET1_RSI1 (w) */
#define RBA_REG_PSI5_RSISET1_RSI1_POS                                      RBA_REG_PSI5_UL(1)
#define RBA_REG_PSI5_RSISET1_RSI1_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSISET1_RSI2 (w) */
#define RBA_REG_PSI5_RSISET1_RSI2_POS                                      RBA_REG_PSI5_UL(2)
#define RBA_REG_PSI5_RSISET1_RSI2_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSISET1_RSI3 (w) */
#define RBA_REG_PSI5_RSISET1_RSI3_POS                                      RBA_REG_PSI5_UL(3)
#define RBA_REG_PSI5_RSISET1_RSI3_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSISET1_RSI4 (w) */
#define RBA_REG_PSI5_RSISET1_RSI4_POS                                      RBA_REG_PSI5_UL(4)
#define RBA_REG_PSI5_RSISET1_RSI4_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSISET1_RSI5 (w) */
#define RBA_REG_PSI5_RSISET1_RSI5_POS                                      RBA_REG_PSI5_UL(5)
#define RBA_REG_PSI5_RSISET1_RSI5_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSISET1_RSI6 (w) */
#define RBA_REG_PSI5_RSISET1_RSI6_POS                                      RBA_REG_PSI5_UL(6)
#define RBA_REG_PSI5_RSISET1_RSI6_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSISET1_RSI7 (w) */
#define RBA_REG_PSI5_RSISET1_RSI7_POS                                      RBA_REG_PSI5_UL(7)
#define RBA_REG_PSI5_RSISET1_RSI7_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSISET1_RSI8 (w) */
#define RBA_REG_PSI5_RSISET1_RSI8_POS                                      RBA_REG_PSI5_UL(8)
#define RBA_REG_PSI5_RSISET1_RSI8_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSISET1_RSI9 (w) */
#define RBA_REG_PSI5_RSISET1_RSI9_POS                                      RBA_REG_PSI5_UL(9)
#define RBA_REG_PSI5_RSISET1_RSI9_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSISET1_RSI10 (w) */
#define RBA_REG_PSI5_RSISET1_RSI10_POS                                     RBA_REG_PSI5_UL(10)
#define RBA_REG_PSI5_RSISET1_RSI10_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSISET1_RSI11 (w) */
#define RBA_REG_PSI5_RSISET1_RSI11_POS                                     RBA_REG_PSI5_UL(11)
#define RBA_REG_PSI5_RSISET1_RSI11_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSISET1_RSI12 (w) */
#define RBA_REG_PSI5_RSISET1_RSI12_POS                                     RBA_REG_PSI5_UL(12)
#define RBA_REG_PSI5_RSISET1_RSI12_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSISET1_RSI13 (w) */
#define RBA_REG_PSI5_RSISET1_RSI13_POS                                     RBA_REG_PSI5_UL(13)
#define RBA_REG_PSI5_RSISET1_RSI13_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSISET1_RSI14 (w) */
#define RBA_REG_PSI5_RSISET1_RSI14_POS                                     RBA_REG_PSI5_UL(14)
#define RBA_REG_PSI5_RSISET1_RSI14_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSISET1_RSI15 (w) */
#define RBA_REG_PSI5_RSISET1_RSI15_POS                                     RBA_REG_PSI5_UL(15)
#define RBA_REG_PSI5_RSISET1_RSI15_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSISET1_RSI16 (w) */
#define RBA_REG_PSI5_RSISET1_RSI16_POS                                     RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_RSISET1_RSI16_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSISET1_RSI17 (w) */
#define RBA_REG_PSI5_RSISET1_RSI17_POS                                     RBA_REG_PSI5_UL(17)
#define RBA_REG_PSI5_RSISET1_RSI17_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSISET1_RSI18 (w) */
#define RBA_REG_PSI5_RSISET1_RSI18_POS                                     RBA_REG_PSI5_UL(18)
#define RBA_REG_PSI5_RSISET1_RSI18_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSISET1_RSI19 (w) */
#define RBA_REG_PSI5_RSISET1_RSI19_POS                                     RBA_REG_PSI5_UL(19)
#define RBA_REG_PSI5_RSISET1_RSI19_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSISET1_RSI20 (w) */
#define RBA_REG_PSI5_RSISET1_RSI20_POS                                     RBA_REG_PSI5_UL(20)
#define RBA_REG_PSI5_RSISET1_RSI20_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSISET1_RSI21 (w) */
#define RBA_REG_PSI5_RSISET1_RSI21_POS                                     RBA_REG_PSI5_UL(21)
#define RBA_REG_PSI5_RSISET1_RSI21_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSISET1_RSI22 (w) */
#define RBA_REG_PSI5_RSISET1_RSI22_POS                                     RBA_REG_PSI5_UL(22)
#define RBA_REG_PSI5_RSISET1_RSI22_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSISET1_RSI23 (w) */
#define RBA_REG_PSI5_RSISET1_RSI23_POS                                     RBA_REG_PSI5_UL(23)
#define RBA_REG_PSI5_RSISET1_RSI23_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSISET1_RSI24 (w) */
#define RBA_REG_PSI5_RSISET1_RSI24_POS                                     RBA_REG_PSI5_UL(24)
#define RBA_REG_PSI5_RSISET1_RSI24_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSISET1_RSI25 (w) */
#define RBA_REG_PSI5_RSISET1_RSI25_POS                                     RBA_REG_PSI5_UL(25)
#define RBA_REG_PSI5_RSISET1_RSI25_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSISET1_RSI26 (w) */
#define RBA_REG_PSI5_RSISET1_RSI26_POS                                     RBA_REG_PSI5_UL(26)
#define RBA_REG_PSI5_RSISET1_RSI26_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSISET1_RSI27 (w) */
#define RBA_REG_PSI5_RSISET1_RSI27_POS                                     RBA_REG_PSI5_UL(27)
#define RBA_REG_PSI5_RSISET1_RSI27_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSISET1_RSI28 (w) */
#define RBA_REG_PSI5_RSISET1_RSI28_POS                                     RBA_REG_PSI5_UL(28)
#define RBA_REG_PSI5_RSISET1_RSI28_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSISET1_RSI29 (w) */
#define RBA_REG_PSI5_RSISET1_RSI29_POS                                     RBA_REG_PSI5_UL(29)
#define RBA_REG_PSI5_RSISET1_RSI29_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSISET1_RSI30 (w) */
#define RBA_REG_PSI5_RSISET1_RSI30_POS                                     RBA_REG_PSI5_UL(30)
#define RBA_REG_PSI5_RSISET1_RSI30_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSISET1_RSI31 (w) */
#define RBA_REG_PSI5_RSISET1_RSI31_POS                                     RBA_REG_PSI5_UL(31)
#define RBA_REG_PSI5_RSISET1_RSI31_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSISET2_RSI0 (w) */
#define RBA_REG_PSI5_RSISET2_RSI0_POS                                      RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_RSISET2_RSI0_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSISET2_RSI1 (w) */
#define RBA_REG_PSI5_RSISET2_RSI1_POS                                      RBA_REG_PSI5_UL(1)
#define RBA_REG_PSI5_RSISET2_RSI1_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSISET2_RSI2 (w) */
#define RBA_REG_PSI5_RSISET2_RSI2_POS                                      RBA_REG_PSI5_UL(2)
#define RBA_REG_PSI5_RSISET2_RSI2_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSISET2_RSI3 (w) */
#define RBA_REG_PSI5_RSISET2_RSI3_POS                                      RBA_REG_PSI5_UL(3)
#define RBA_REG_PSI5_RSISET2_RSI3_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSISET2_RSI4 (w) */
#define RBA_REG_PSI5_RSISET2_RSI4_POS                                      RBA_REG_PSI5_UL(4)
#define RBA_REG_PSI5_RSISET2_RSI4_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSISET2_RSI5 (w) */
#define RBA_REG_PSI5_RSISET2_RSI5_POS                                      RBA_REG_PSI5_UL(5)
#define RBA_REG_PSI5_RSISET2_RSI5_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSISET2_RSI6 (w) */
#define RBA_REG_PSI5_RSISET2_RSI6_POS                                      RBA_REG_PSI5_UL(6)
#define RBA_REG_PSI5_RSISET2_RSI6_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSISET2_RSI7 (w) */
#define RBA_REG_PSI5_RSISET2_RSI7_POS                                      RBA_REG_PSI5_UL(7)
#define RBA_REG_PSI5_RSISET2_RSI7_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSISET2_RSI8 (w) */
#define RBA_REG_PSI5_RSISET2_RSI8_POS                                      RBA_REG_PSI5_UL(8)
#define RBA_REG_PSI5_RSISET2_RSI8_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSISET2_RSI9 (w) */
#define RBA_REG_PSI5_RSISET2_RSI9_POS                                      RBA_REG_PSI5_UL(9)
#define RBA_REG_PSI5_RSISET2_RSI9_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSISET2_RSI10 (w) */
#define RBA_REG_PSI5_RSISET2_RSI10_POS                                     RBA_REG_PSI5_UL(10)
#define RBA_REG_PSI5_RSISET2_RSI10_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSISET2_RSI11 (w) */
#define RBA_REG_PSI5_RSISET2_RSI11_POS                                     RBA_REG_PSI5_UL(11)
#define RBA_REG_PSI5_RSISET2_RSI11_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSISET2_RSI12 (w) */
#define RBA_REG_PSI5_RSISET2_RSI12_POS                                     RBA_REG_PSI5_UL(12)
#define RBA_REG_PSI5_RSISET2_RSI12_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSISET2_RSI13 (w) */
#define RBA_REG_PSI5_RSISET2_RSI13_POS                                     RBA_REG_PSI5_UL(13)
#define RBA_REG_PSI5_RSISET2_RSI13_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSISET2_RSI14 (w) */
#define RBA_REG_PSI5_RSISET2_RSI14_POS                                     RBA_REG_PSI5_UL(14)
#define RBA_REG_PSI5_RSISET2_RSI14_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSISET2_RSI15 (w) */
#define RBA_REG_PSI5_RSISET2_RSI15_POS                                     RBA_REG_PSI5_UL(15)
#define RBA_REG_PSI5_RSISET2_RSI15_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSISET2_RSI16 (w) */
#define RBA_REG_PSI5_RSISET2_RSI16_POS                                     RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_RSISET2_RSI16_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSISET2_RSI17 (w) */
#define RBA_REG_PSI5_RSISET2_RSI17_POS                                     RBA_REG_PSI5_UL(17)
#define RBA_REG_PSI5_RSISET2_RSI17_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSISET2_RSI18 (w) */
#define RBA_REG_PSI5_RSISET2_RSI18_POS                                     RBA_REG_PSI5_UL(18)
#define RBA_REG_PSI5_RSISET2_RSI18_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSISET2_RSI19 (w) */
#define RBA_REG_PSI5_RSISET2_RSI19_POS                                     RBA_REG_PSI5_UL(19)
#define RBA_REG_PSI5_RSISET2_RSI19_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSISET2_RSI20 (w) */
#define RBA_REG_PSI5_RSISET2_RSI20_POS                                     RBA_REG_PSI5_UL(20)
#define RBA_REG_PSI5_RSISET2_RSI20_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSISET2_RSI21 (w) */
#define RBA_REG_PSI5_RSISET2_RSI21_POS                                     RBA_REG_PSI5_UL(21)
#define RBA_REG_PSI5_RSISET2_RSI21_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSISET2_RSI22 (w) */
#define RBA_REG_PSI5_RSISET2_RSI22_POS                                     RBA_REG_PSI5_UL(22)
#define RBA_REG_PSI5_RSISET2_RSI22_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSISET2_RSI23 (w) */
#define RBA_REG_PSI5_RSISET2_RSI23_POS                                     RBA_REG_PSI5_UL(23)
#define RBA_REG_PSI5_RSISET2_RSI23_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSISET2_RSI24 (w) */
#define RBA_REG_PSI5_RSISET2_RSI24_POS                                     RBA_REG_PSI5_UL(24)
#define RBA_REG_PSI5_RSISET2_RSI24_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSISET2_RSI25 (w) */
#define RBA_REG_PSI5_RSISET2_RSI25_POS                                     RBA_REG_PSI5_UL(25)
#define RBA_REG_PSI5_RSISET2_RSI25_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSISET2_RSI26 (w) */
#define RBA_REG_PSI5_RSISET2_RSI26_POS                                     RBA_REG_PSI5_UL(26)
#define RBA_REG_PSI5_RSISET2_RSI26_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSISET2_RSI27 (w) */
#define RBA_REG_PSI5_RSISET2_RSI27_POS                                     RBA_REG_PSI5_UL(27)
#define RBA_REG_PSI5_RSISET2_RSI27_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSISET2_RSI28 (w) */
#define RBA_REG_PSI5_RSISET2_RSI28_POS                                     RBA_REG_PSI5_UL(28)
#define RBA_REG_PSI5_RSISET2_RSI28_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSISET2_RSI29 (w) */
#define RBA_REG_PSI5_RSISET2_RSI29_POS                                     RBA_REG_PSI5_UL(29)
#define RBA_REG_PSI5_RSISET2_RSI29_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSISET2_RSI30 (w) */
#define RBA_REG_PSI5_RSISET2_RSI30_POS                                     RBA_REG_PSI5_UL(30)
#define RBA_REG_PSI5_RSISET2_RSI30_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSISET2_RSI31 (w) */
#define RBA_REG_PSI5_RSISET2_RSI31_POS                                     RBA_REG_PSI5_UL(31)
#define RBA_REG_PSI5_RSISET2_RSI31_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMISET0_RMI0 (w) */
#define RBA_REG_PSI5_RMISET0_RMI0_POS                                      RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_RMISET0_RMI0_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMISET0_RMI1 (w) */
#define RBA_REG_PSI5_RMISET0_RMI1_POS                                      RBA_REG_PSI5_UL(1)
#define RBA_REG_PSI5_RMISET0_RMI1_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMISET0_RMI2 (w) */
#define RBA_REG_PSI5_RMISET0_RMI2_POS                                      RBA_REG_PSI5_UL(2)
#define RBA_REG_PSI5_RMISET0_RMI2_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMISET0_RMI3 (w) */
#define RBA_REG_PSI5_RMISET0_RMI3_POS                                      RBA_REG_PSI5_UL(3)
#define RBA_REG_PSI5_RMISET0_RMI3_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMISET0_RMI4 (w) */
#define RBA_REG_PSI5_RMISET0_RMI4_POS                                      RBA_REG_PSI5_UL(4)
#define RBA_REG_PSI5_RMISET0_RMI4_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMISET0_RMI5 (w) */
#define RBA_REG_PSI5_RMISET0_RMI5_POS                                      RBA_REG_PSI5_UL(5)
#define RBA_REG_PSI5_RMISET0_RMI5_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMISET0_RMI6 (w) */
#define RBA_REG_PSI5_RMISET0_RMI6_POS                                      RBA_REG_PSI5_UL(6)
#define RBA_REG_PSI5_RMISET0_RMI6_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMISET0_RMI7 (w) */
#define RBA_REG_PSI5_RMISET0_RMI7_POS                                      RBA_REG_PSI5_UL(7)
#define RBA_REG_PSI5_RMISET0_RMI7_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMISET0_RMI8 (w) */
#define RBA_REG_PSI5_RMISET0_RMI8_POS                                      RBA_REG_PSI5_UL(8)
#define RBA_REG_PSI5_RMISET0_RMI8_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMISET0_RMI9 (w) */
#define RBA_REG_PSI5_RMISET0_RMI9_POS                                      RBA_REG_PSI5_UL(9)
#define RBA_REG_PSI5_RMISET0_RMI9_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMISET0_RMI10 (w) */
#define RBA_REG_PSI5_RMISET0_RMI10_POS                                     RBA_REG_PSI5_UL(10)
#define RBA_REG_PSI5_RMISET0_RMI10_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMISET0_RMI11 (w) */
#define RBA_REG_PSI5_RMISET0_RMI11_POS                                     RBA_REG_PSI5_UL(11)
#define RBA_REG_PSI5_RMISET0_RMI11_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMISET0_RMI12 (w) */
#define RBA_REG_PSI5_RMISET0_RMI12_POS                                     RBA_REG_PSI5_UL(12)
#define RBA_REG_PSI5_RMISET0_RMI12_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMISET0_RMI13 (w) */
#define RBA_REG_PSI5_RMISET0_RMI13_POS                                     RBA_REG_PSI5_UL(13)
#define RBA_REG_PSI5_RMISET0_RMI13_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMISET0_RMI14 (w) */
#define RBA_REG_PSI5_RMISET0_RMI14_POS                                     RBA_REG_PSI5_UL(14)
#define RBA_REG_PSI5_RMISET0_RMI14_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMISET0_RMI15 (w) */
#define RBA_REG_PSI5_RMISET0_RMI15_POS                                     RBA_REG_PSI5_UL(15)
#define RBA_REG_PSI5_RMISET0_RMI15_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMISET0_RMI16 (w) */
#define RBA_REG_PSI5_RMISET0_RMI16_POS                                     RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_RMISET0_RMI16_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMISET0_RMI17 (w) */
#define RBA_REG_PSI5_RMISET0_RMI17_POS                                     RBA_REG_PSI5_UL(17)
#define RBA_REG_PSI5_RMISET0_RMI17_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMISET0_RMI18 (w) */
#define RBA_REG_PSI5_RMISET0_RMI18_POS                                     RBA_REG_PSI5_UL(18)
#define RBA_REG_PSI5_RMISET0_RMI18_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMISET0_RMI19 (w) */
#define RBA_REG_PSI5_RMISET0_RMI19_POS                                     RBA_REG_PSI5_UL(19)
#define RBA_REG_PSI5_RMISET0_RMI19_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMISET0_RMI20 (w) */
#define RBA_REG_PSI5_RMISET0_RMI20_POS                                     RBA_REG_PSI5_UL(20)
#define RBA_REG_PSI5_RMISET0_RMI20_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMISET0_RMI21 (w) */
#define RBA_REG_PSI5_RMISET0_RMI21_POS                                     RBA_REG_PSI5_UL(21)
#define RBA_REG_PSI5_RMISET0_RMI21_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMISET0_RMI22 (w) */
#define RBA_REG_PSI5_RMISET0_RMI22_POS                                     RBA_REG_PSI5_UL(22)
#define RBA_REG_PSI5_RMISET0_RMI22_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMISET0_RMI23 (w) */
#define RBA_REG_PSI5_RMISET0_RMI23_POS                                     RBA_REG_PSI5_UL(23)
#define RBA_REG_PSI5_RMISET0_RMI23_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMISET0_RMI24 (w) */
#define RBA_REG_PSI5_RMISET0_RMI24_POS                                     RBA_REG_PSI5_UL(24)
#define RBA_REG_PSI5_RMISET0_RMI24_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMISET0_RMI25 (w) */
#define RBA_REG_PSI5_RMISET0_RMI25_POS                                     RBA_REG_PSI5_UL(25)
#define RBA_REG_PSI5_RMISET0_RMI25_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMISET0_RMI26 (w) */
#define RBA_REG_PSI5_RMISET0_RMI26_POS                                     RBA_REG_PSI5_UL(26)
#define RBA_REG_PSI5_RMISET0_RMI26_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMISET0_RMI27 (w) */
#define RBA_REG_PSI5_RMISET0_RMI27_POS                                     RBA_REG_PSI5_UL(27)
#define RBA_REG_PSI5_RMISET0_RMI27_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMISET0_RMI28 (w) */
#define RBA_REG_PSI5_RMISET0_RMI28_POS                                     RBA_REG_PSI5_UL(28)
#define RBA_REG_PSI5_RMISET0_RMI28_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMISET0_RMI29 (w) */
#define RBA_REG_PSI5_RMISET0_RMI29_POS                                     RBA_REG_PSI5_UL(29)
#define RBA_REG_PSI5_RMISET0_RMI29_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMISET0_RMI30 (w) */
#define RBA_REG_PSI5_RMISET0_RMI30_POS                                     RBA_REG_PSI5_UL(30)
#define RBA_REG_PSI5_RMISET0_RMI30_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMISET0_RMI31 (w) */
#define RBA_REG_PSI5_RMISET0_RMI31_POS                                     RBA_REG_PSI5_UL(31)
#define RBA_REG_PSI5_RMISET0_RMI31_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMISET1_RMI0 (w) */
#define RBA_REG_PSI5_RMISET1_RMI0_POS                                      RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_RMISET1_RMI0_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMISET1_RMI1 (w) */
#define RBA_REG_PSI5_RMISET1_RMI1_POS                                      RBA_REG_PSI5_UL(1)
#define RBA_REG_PSI5_RMISET1_RMI1_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMISET1_RMI2 (w) */
#define RBA_REG_PSI5_RMISET1_RMI2_POS                                      RBA_REG_PSI5_UL(2)
#define RBA_REG_PSI5_RMISET1_RMI2_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMISET1_RMI3 (w) */
#define RBA_REG_PSI5_RMISET1_RMI3_POS                                      RBA_REG_PSI5_UL(3)
#define RBA_REG_PSI5_RMISET1_RMI3_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMISET1_RMI4 (w) */
#define RBA_REG_PSI5_RMISET1_RMI4_POS                                      RBA_REG_PSI5_UL(4)
#define RBA_REG_PSI5_RMISET1_RMI4_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMISET1_RMI5 (w) */
#define RBA_REG_PSI5_RMISET1_RMI5_POS                                      RBA_REG_PSI5_UL(5)
#define RBA_REG_PSI5_RMISET1_RMI5_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMISET1_RMI6 (w) */
#define RBA_REG_PSI5_RMISET1_RMI6_POS                                      RBA_REG_PSI5_UL(6)
#define RBA_REG_PSI5_RMISET1_RMI6_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMISET1_RMI7 (w) */
#define RBA_REG_PSI5_RMISET1_RMI7_POS                                      RBA_REG_PSI5_UL(7)
#define RBA_REG_PSI5_RMISET1_RMI7_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMISET1_RMI8 (w) */
#define RBA_REG_PSI5_RMISET1_RMI8_POS                                      RBA_REG_PSI5_UL(8)
#define RBA_REG_PSI5_RMISET1_RMI8_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMISET1_RMI9 (w) */
#define RBA_REG_PSI5_RMISET1_RMI9_POS                                      RBA_REG_PSI5_UL(9)
#define RBA_REG_PSI5_RMISET1_RMI9_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMISET1_RMI10 (w) */
#define RBA_REG_PSI5_RMISET1_RMI10_POS                                     RBA_REG_PSI5_UL(10)
#define RBA_REG_PSI5_RMISET1_RMI10_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMISET1_RMI11 (w) */
#define RBA_REG_PSI5_RMISET1_RMI11_POS                                     RBA_REG_PSI5_UL(11)
#define RBA_REG_PSI5_RMISET1_RMI11_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMISET1_RMI12 (w) */
#define RBA_REG_PSI5_RMISET1_RMI12_POS                                     RBA_REG_PSI5_UL(12)
#define RBA_REG_PSI5_RMISET1_RMI12_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMISET1_RMI13 (w) */
#define RBA_REG_PSI5_RMISET1_RMI13_POS                                     RBA_REG_PSI5_UL(13)
#define RBA_REG_PSI5_RMISET1_RMI13_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMISET1_RMI14 (w) */
#define RBA_REG_PSI5_RMISET1_RMI14_POS                                     RBA_REG_PSI5_UL(14)
#define RBA_REG_PSI5_RMISET1_RMI14_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMISET1_RMI15 (w) */
#define RBA_REG_PSI5_RMISET1_RMI15_POS                                     RBA_REG_PSI5_UL(15)
#define RBA_REG_PSI5_RMISET1_RMI15_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMISET1_RMI16 (w) */
#define RBA_REG_PSI5_RMISET1_RMI16_POS                                     RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_RMISET1_RMI16_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMISET1_RMI17 (w) */
#define RBA_REG_PSI5_RMISET1_RMI17_POS                                     RBA_REG_PSI5_UL(17)
#define RBA_REG_PSI5_RMISET1_RMI17_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMISET1_RMI18 (w) */
#define RBA_REG_PSI5_RMISET1_RMI18_POS                                     RBA_REG_PSI5_UL(18)
#define RBA_REG_PSI5_RMISET1_RMI18_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMISET1_RMI19 (w) */
#define RBA_REG_PSI5_RMISET1_RMI19_POS                                     RBA_REG_PSI5_UL(19)
#define RBA_REG_PSI5_RMISET1_RMI19_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMISET1_RMI20 (w) */
#define RBA_REG_PSI5_RMISET1_RMI20_POS                                     RBA_REG_PSI5_UL(20)
#define RBA_REG_PSI5_RMISET1_RMI20_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMISET1_RMI21 (w) */
#define RBA_REG_PSI5_RMISET1_RMI21_POS                                     RBA_REG_PSI5_UL(21)
#define RBA_REG_PSI5_RMISET1_RMI21_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMISET1_RMI22 (w) */
#define RBA_REG_PSI5_RMISET1_RMI22_POS                                     RBA_REG_PSI5_UL(22)
#define RBA_REG_PSI5_RMISET1_RMI22_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMISET1_RMI23 (w) */
#define RBA_REG_PSI5_RMISET1_RMI23_POS                                     RBA_REG_PSI5_UL(23)
#define RBA_REG_PSI5_RMISET1_RMI23_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMISET1_RMI24 (w) */
#define RBA_REG_PSI5_RMISET1_RMI24_POS                                     RBA_REG_PSI5_UL(24)
#define RBA_REG_PSI5_RMISET1_RMI24_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMISET1_RMI25 (w) */
#define RBA_REG_PSI5_RMISET1_RMI25_POS                                     RBA_REG_PSI5_UL(25)
#define RBA_REG_PSI5_RMISET1_RMI25_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMISET1_RMI26 (w) */
#define RBA_REG_PSI5_RMISET1_RMI26_POS                                     RBA_REG_PSI5_UL(26)
#define RBA_REG_PSI5_RMISET1_RMI26_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMISET1_RMI27 (w) */
#define RBA_REG_PSI5_RMISET1_RMI27_POS                                     RBA_REG_PSI5_UL(27)
#define RBA_REG_PSI5_RMISET1_RMI27_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMISET1_RMI28 (w) */
#define RBA_REG_PSI5_RMISET1_RMI28_POS                                     RBA_REG_PSI5_UL(28)
#define RBA_REG_PSI5_RMISET1_RMI28_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMISET1_RMI29 (w) */
#define RBA_REG_PSI5_RMISET1_RMI29_POS                                     RBA_REG_PSI5_UL(29)
#define RBA_REG_PSI5_RMISET1_RMI29_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMISET1_RMI30 (w) */
#define RBA_REG_PSI5_RMISET1_RMI30_POS                                     RBA_REG_PSI5_UL(30)
#define RBA_REG_PSI5_RMISET1_RMI30_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMISET1_RMI31 (w) */
#define RBA_REG_PSI5_RMISET1_RMI31_POS                                     RBA_REG_PSI5_UL(31)
#define RBA_REG_PSI5_RMISET1_RMI31_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMISET2_RMI0 (w) */
#define RBA_REG_PSI5_RMISET2_RMI0_POS                                      RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_RMISET2_RMI0_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMISET2_RMI1 (w) */
#define RBA_REG_PSI5_RMISET2_RMI1_POS                                      RBA_REG_PSI5_UL(1)
#define RBA_REG_PSI5_RMISET2_RMI1_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMISET2_RMI2 (w) */
#define RBA_REG_PSI5_RMISET2_RMI2_POS                                      RBA_REG_PSI5_UL(2)
#define RBA_REG_PSI5_RMISET2_RMI2_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMISET2_RMI3 (w) */
#define RBA_REG_PSI5_RMISET2_RMI3_POS                                      RBA_REG_PSI5_UL(3)
#define RBA_REG_PSI5_RMISET2_RMI3_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMISET2_RMI4 (w) */
#define RBA_REG_PSI5_RMISET2_RMI4_POS                                      RBA_REG_PSI5_UL(4)
#define RBA_REG_PSI5_RMISET2_RMI4_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMISET2_RMI5 (w) */
#define RBA_REG_PSI5_RMISET2_RMI5_POS                                      RBA_REG_PSI5_UL(5)
#define RBA_REG_PSI5_RMISET2_RMI5_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMISET2_RMI6 (w) */
#define RBA_REG_PSI5_RMISET2_RMI6_POS                                      RBA_REG_PSI5_UL(6)
#define RBA_REG_PSI5_RMISET2_RMI6_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMISET2_RMI7 (w) */
#define RBA_REG_PSI5_RMISET2_RMI7_POS                                      RBA_REG_PSI5_UL(7)
#define RBA_REG_PSI5_RMISET2_RMI7_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMISET2_RMI8 (w) */
#define RBA_REG_PSI5_RMISET2_RMI8_POS                                      RBA_REG_PSI5_UL(8)
#define RBA_REG_PSI5_RMISET2_RMI8_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMISET2_RMI9 (w) */
#define RBA_REG_PSI5_RMISET2_RMI9_POS                                      RBA_REG_PSI5_UL(9)
#define RBA_REG_PSI5_RMISET2_RMI9_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMISET2_RMI10 (w) */
#define RBA_REG_PSI5_RMISET2_RMI10_POS                                     RBA_REG_PSI5_UL(10)
#define RBA_REG_PSI5_RMISET2_RMI10_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMISET2_RMI11 (w) */
#define RBA_REG_PSI5_RMISET2_RMI11_POS                                     RBA_REG_PSI5_UL(11)
#define RBA_REG_PSI5_RMISET2_RMI11_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMISET2_RMI12 (w) */
#define RBA_REG_PSI5_RMISET2_RMI12_POS                                     RBA_REG_PSI5_UL(12)
#define RBA_REG_PSI5_RMISET2_RMI12_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMISET2_RMI13 (w) */
#define RBA_REG_PSI5_RMISET2_RMI13_POS                                     RBA_REG_PSI5_UL(13)
#define RBA_REG_PSI5_RMISET2_RMI13_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMISET2_RMI14 (w) */
#define RBA_REG_PSI5_RMISET2_RMI14_POS                                     RBA_REG_PSI5_UL(14)
#define RBA_REG_PSI5_RMISET2_RMI14_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMISET2_RMI15 (w) */
#define RBA_REG_PSI5_RMISET2_RMI15_POS                                     RBA_REG_PSI5_UL(15)
#define RBA_REG_PSI5_RMISET2_RMI15_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMISET2_RMI16 (w) */
#define RBA_REG_PSI5_RMISET2_RMI16_POS                                     RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_RMISET2_RMI16_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMISET2_RMI17 (w) */
#define RBA_REG_PSI5_RMISET2_RMI17_POS                                     RBA_REG_PSI5_UL(17)
#define RBA_REG_PSI5_RMISET2_RMI17_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMISET2_RMI18 (w) */
#define RBA_REG_PSI5_RMISET2_RMI18_POS                                     RBA_REG_PSI5_UL(18)
#define RBA_REG_PSI5_RMISET2_RMI18_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMISET2_RMI19 (w) */
#define RBA_REG_PSI5_RMISET2_RMI19_POS                                     RBA_REG_PSI5_UL(19)
#define RBA_REG_PSI5_RMISET2_RMI19_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMISET2_RMI20 (w) */
#define RBA_REG_PSI5_RMISET2_RMI20_POS                                     RBA_REG_PSI5_UL(20)
#define RBA_REG_PSI5_RMISET2_RMI20_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMISET2_RMI21 (w) */
#define RBA_REG_PSI5_RMISET2_RMI21_POS                                     RBA_REG_PSI5_UL(21)
#define RBA_REG_PSI5_RMISET2_RMI21_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMISET2_RMI22 (w) */
#define RBA_REG_PSI5_RMISET2_RMI22_POS                                     RBA_REG_PSI5_UL(22)
#define RBA_REG_PSI5_RMISET2_RMI22_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMISET2_RMI23 (w) */
#define RBA_REG_PSI5_RMISET2_RMI23_POS                                     RBA_REG_PSI5_UL(23)
#define RBA_REG_PSI5_RMISET2_RMI23_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMISET2_RMI24 (w) */
#define RBA_REG_PSI5_RMISET2_RMI24_POS                                     RBA_REG_PSI5_UL(24)
#define RBA_REG_PSI5_RMISET2_RMI24_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMISET2_RMI25 (w) */
#define RBA_REG_PSI5_RMISET2_RMI25_POS                                     RBA_REG_PSI5_UL(25)
#define RBA_REG_PSI5_RMISET2_RMI25_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMISET2_RMI26 (w) */
#define RBA_REG_PSI5_RMISET2_RMI26_POS                                     RBA_REG_PSI5_UL(26)
#define RBA_REG_PSI5_RMISET2_RMI26_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMISET2_RMI27 (w) */
#define RBA_REG_PSI5_RMISET2_RMI27_POS                                     RBA_REG_PSI5_UL(27)
#define RBA_REG_PSI5_RMISET2_RMI27_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMISET2_RMI28 (w) */
#define RBA_REG_PSI5_RMISET2_RMI28_POS                                     RBA_REG_PSI5_UL(28)
#define RBA_REG_PSI5_RMISET2_RMI28_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMISET2_RMI29 (w) */
#define RBA_REG_PSI5_RMISET2_RMI29_POS                                     RBA_REG_PSI5_UL(29)
#define RBA_REG_PSI5_RMISET2_RMI29_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMISET2_RMI30 (w) */
#define RBA_REG_PSI5_RMISET2_RMI30_POS                                     RBA_REG_PSI5_UL(30)
#define RBA_REG_PSI5_RMISET2_RMI30_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMISET2_RMI31 (w) */
#define RBA_REG_PSI5_RMISET2_RMI31_POS                                     RBA_REG_PSI5_UL(31)
#define RBA_REG_PSI5_RMISET2_RMI31_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBISET0_NBI0 (w) */
#define RBA_REG_PSI5_NBISET0_NBI0_POS                                      RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_NBISET0_NBI0_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBISET0_NBI1 (w) */
#define RBA_REG_PSI5_NBISET0_NBI1_POS                                      RBA_REG_PSI5_UL(1)
#define RBA_REG_PSI5_NBISET0_NBI1_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBISET0_NBI2 (w) */
#define RBA_REG_PSI5_NBISET0_NBI2_POS                                      RBA_REG_PSI5_UL(2)
#define RBA_REG_PSI5_NBISET0_NBI2_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBISET0_NBI3 (w) */
#define RBA_REG_PSI5_NBISET0_NBI3_POS                                      RBA_REG_PSI5_UL(3)
#define RBA_REG_PSI5_NBISET0_NBI3_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBISET0_NBI4 (w) */
#define RBA_REG_PSI5_NBISET0_NBI4_POS                                      RBA_REG_PSI5_UL(4)
#define RBA_REG_PSI5_NBISET0_NBI4_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBISET0_NBI5 (w) */
#define RBA_REG_PSI5_NBISET0_NBI5_POS                                      RBA_REG_PSI5_UL(5)
#define RBA_REG_PSI5_NBISET0_NBI5_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBISET0_NBI6 (w) */
#define RBA_REG_PSI5_NBISET0_NBI6_POS                                      RBA_REG_PSI5_UL(6)
#define RBA_REG_PSI5_NBISET0_NBI6_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBISET0_NBI7 (w) */
#define RBA_REG_PSI5_NBISET0_NBI7_POS                                      RBA_REG_PSI5_UL(7)
#define RBA_REG_PSI5_NBISET0_NBI7_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBISET0_NBI8 (w) */
#define RBA_REG_PSI5_NBISET0_NBI8_POS                                      RBA_REG_PSI5_UL(8)
#define RBA_REG_PSI5_NBISET0_NBI8_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBISET0_NBI9 (w) */
#define RBA_REG_PSI5_NBISET0_NBI9_POS                                      RBA_REG_PSI5_UL(9)
#define RBA_REG_PSI5_NBISET0_NBI9_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBISET0_NBI10 (w) */
#define RBA_REG_PSI5_NBISET0_NBI10_POS                                     RBA_REG_PSI5_UL(10)
#define RBA_REG_PSI5_NBISET0_NBI10_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBISET0_NBI11 (w) */
#define RBA_REG_PSI5_NBISET0_NBI11_POS                                     RBA_REG_PSI5_UL(11)
#define RBA_REG_PSI5_NBISET0_NBI11_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBISET0_NBI12 (w) */
#define RBA_REG_PSI5_NBISET0_NBI12_POS                                     RBA_REG_PSI5_UL(12)
#define RBA_REG_PSI5_NBISET0_NBI12_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBISET0_NBI13 (w) */
#define RBA_REG_PSI5_NBISET0_NBI13_POS                                     RBA_REG_PSI5_UL(13)
#define RBA_REG_PSI5_NBISET0_NBI13_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBISET0_NBI14 (w) */
#define RBA_REG_PSI5_NBISET0_NBI14_POS                                     RBA_REG_PSI5_UL(14)
#define RBA_REG_PSI5_NBISET0_NBI14_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBISET0_NBI15 (w) */
#define RBA_REG_PSI5_NBISET0_NBI15_POS                                     RBA_REG_PSI5_UL(15)
#define RBA_REG_PSI5_NBISET0_NBI15_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBISET0_NBI16 (w) */
#define RBA_REG_PSI5_NBISET0_NBI16_POS                                     RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_NBISET0_NBI16_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBISET0_NBI17 (w) */
#define RBA_REG_PSI5_NBISET0_NBI17_POS                                     RBA_REG_PSI5_UL(17)
#define RBA_REG_PSI5_NBISET0_NBI17_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBISET0_NBI18 (w) */
#define RBA_REG_PSI5_NBISET0_NBI18_POS                                     RBA_REG_PSI5_UL(18)
#define RBA_REG_PSI5_NBISET0_NBI18_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBISET0_NBI19 (w) */
#define RBA_REG_PSI5_NBISET0_NBI19_POS                                     RBA_REG_PSI5_UL(19)
#define RBA_REG_PSI5_NBISET0_NBI19_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBISET0_NBI20 (w) */
#define RBA_REG_PSI5_NBISET0_NBI20_POS                                     RBA_REG_PSI5_UL(20)
#define RBA_REG_PSI5_NBISET0_NBI20_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBISET0_NBI21 (w) */
#define RBA_REG_PSI5_NBISET0_NBI21_POS                                     RBA_REG_PSI5_UL(21)
#define RBA_REG_PSI5_NBISET0_NBI21_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBISET0_NBI22 (w) */
#define RBA_REG_PSI5_NBISET0_NBI22_POS                                     RBA_REG_PSI5_UL(22)
#define RBA_REG_PSI5_NBISET0_NBI22_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBISET0_NBI23 (w) */
#define RBA_REG_PSI5_NBISET0_NBI23_POS                                     RBA_REG_PSI5_UL(23)
#define RBA_REG_PSI5_NBISET0_NBI23_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBISET0_NBI24 (w) */
#define RBA_REG_PSI5_NBISET0_NBI24_POS                                     RBA_REG_PSI5_UL(24)
#define RBA_REG_PSI5_NBISET0_NBI24_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBISET0_NBI25 (w) */
#define RBA_REG_PSI5_NBISET0_NBI25_POS                                     RBA_REG_PSI5_UL(25)
#define RBA_REG_PSI5_NBISET0_NBI25_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBISET0_NBI26 (w) */
#define RBA_REG_PSI5_NBISET0_NBI26_POS                                     RBA_REG_PSI5_UL(26)
#define RBA_REG_PSI5_NBISET0_NBI26_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBISET0_NBI27 (w) */
#define RBA_REG_PSI5_NBISET0_NBI27_POS                                     RBA_REG_PSI5_UL(27)
#define RBA_REG_PSI5_NBISET0_NBI27_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBISET0_NBI28 (w) */
#define RBA_REG_PSI5_NBISET0_NBI28_POS                                     RBA_REG_PSI5_UL(28)
#define RBA_REG_PSI5_NBISET0_NBI28_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBISET0_NBI29 (w) */
#define RBA_REG_PSI5_NBISET0_NBI29_POS                                     RBA_REG_PSI5_UL(29)
#define RBA_REG_PSI5_NBISET0_NBI29_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBISET0_NBI30 (w) */
#define RBA_REG_PSI5_NBISET0_NBI30_POS                                     RBA_REG_PSI5_UL(30)
#define RBA_REG_PSI5_NBISET0_NBI30_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBISET0_NBI31 (w) */
#define RBA_REG_PSI5_NBISET0_NBI31_POS                                     RBA_REG_PSI5_UL(31)
#define RBA_REG_PSI5_NBISET0_NBI31_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBISET1_NBI0 (w) */
#define RBA_REG_PSI5_NBISET1_NBI0_POS                                      RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_NBISET1_NBI0_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBISET1_NBI1 (w) */
#define RBA_REG_PSI5_NBISET1_NBI1_POS                                      RBA_REG_PSI5_UL(1)
#define RBA_REG_PSI5_NBISET1_NBI1_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBISET1_NBI2 (w) */
#define RBA_REG_PSI5_NBISET1_NBI2_POS                                      RBA_REG_PSI5_UL(2)
#define RBA_REG_PSI5_NBISET1_NBI2_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBISET1_NBI3 (w) */
#define RBA_REG_PSI5_NBISET1_NBI3_POS                                      RBA_REG_PSI5_UL(3)
#define RBA_REG_PSI5_NBISET1_NBI3_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBISET1_NBI4 (w) */
#define RBA_REG_PSI5_NBISET1_NBI4_POS                                      RBA_REG_PSI5_UL(4)
#define RBA_REG_PSI5_NBISET1_NBI4_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBISET1_NBI5 (w) */
#define RBA_REG_PSI5_NBISET1_NBI5_POS                                      RBA_REG_PSI5_UL(5)
#define RBA_REG_PSI5_NBISET1_NBI5_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBISET1_NBI6 (w) */
#define RBA_REG_PSI5_NBISET1_NBI6_POS                                      RBA_REG_PSI5_UL(6)
#define RBA_REG_PSI5_NBISET1_NBI6_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBISET1_NBI7 (w) */
#define RBA_REG_PSI5_NBISET1_NBI7_POS                                      RBA_REG_PSI5_UL(7)
#define RBA_REG_PSI5_NBISET1_NBI7_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBISET1_NBI8 (w) */
#define RBA_REG_PSI5_NBISET1_NBI8_POS                                      RBA_REG_PSI5_UL(8)
#define RBA_REG_PSI5_NBISET1_NBI8_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBISET1_NBI9 (w) */
#define RBA_REG_PSI5_NBISET1_NBI9_POS                                      RBA_REG_PSI5_UL(9)
#define RBA_REG_PSI5_NBISET1_NBI9_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBISET1_NBI10 (w) */
#define RBA_REG_PSI5_NBISET1_NBI10_POS                                     RBA_REG_PSI5_UL(10)
#define RBA_REG_PSI5_NBISET1_NBI10_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBISET1_NBI11 (w) */
#define RBA_REG_PSI5_NBISET1_NBI11_POS                                     RBA_REG_PSI5_UL(11)
#define RBA_REG_PSI5_NBISET1_NBI11_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBISET1_NBI12 (w) */
#define RBA_REG_PSI5_NBISET1_NBI12_POS                                     RBA_REG_PSI5_UL(12)
#define RBA_REG_PSI5_NBISET1_NBI12_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBISET1_NBI13 (w) */
#define RBA_REG_PSI5_NBISET1_NBI13_POS                                     RBA_REG_PSI5_UL(13)
#define RBA_REG_PSI5_NBISET1_NBI13_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBISET1_NBI14 (w) */
#define RBA_REG_PSI5_NBISET1_NBI14_POS                                     RBA_REG_PSI5_UL(14)
#define RBA_REG_PSI5_NBISET1_NBI14_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBISET1_NBI15 (w) */
#define RBA_REG_PSI5_NBISET1_NBI15_POS                                     RBA_REG_PSI5_UL(15)
#define RBA_REG_PSI5_NBISET1_NBI15_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBISET1_NBI16 (w) */
#define RBA_REG_PSI5_NBISET1_NBI16_POS                                     RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_NBISET1_NBI16_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBISET1_NBI17 (w) */
#define RBA_REG_PSI5_NBISET1_NBI17_POS                                     RBA_REG_PSI5_UL(17)
#define RBA_REG_PSI5_NBISET1_NBI17_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBISET1_NBI18 (w) */
#define RBA_REG_PSI5_NBISET1_NBI18_POS                                     RBA_REG_PSI5_UL(18)
#define RBA_REG_PSI5_NBISET1_NBI18_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBISET1_NBI19 (w) */
#define RBA_REG_PSI5_NBISET1_NBI19_POS                                     RBA_REG_PSI5_UL(19)
#define RBA_REG_PSI5_NBISET1_NBI19_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBISET1_NBI20 (w) */
#define RBA_REG_PSI5_NBISET1_NBI20_POS                                     RBA_REG_PSI5_UL(20)
#define RBA_REG_PSI5_NBISET1_NBI20_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBISET1_NBI21 (w) */
#define RBA_REG_PSI5_NBISET1_NBI21_POS                                     RBA_REG_PSI5_UL(21)
#define RBA_REG_PSI5_NBISET1_NBI21_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBISET1_NBI22 (w) */
#define RBA_REG_PSI5_NBISET1_NBI22_POS                                     RBA_REG_PSI5_UL(22)
#define RBA_REG_PSI5_NBISET1_NBI22_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBISET1_NBI23 (w) */
#define RBA_REG_PSI5_NBISET1_NBI23_POS                                     RBA_REG_PSI5_UL(23)
#define RBA_REG_PSI5_NBISET1_NBI23_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBISET1_NBI24 (w) */
#define RBA_REG_PSI5_NBISET1_NBI24_POS                                     RBA_REG_PSI5_UL(24)
#define RBA_REG_PSI5_NBISET1_NBI24_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBISET1_NBI25 (w) */
#define RBA_REG_PSI5_NBISET1_NBI25_POS                                     RBA_REG_PSI5_UL(25)
#define RBA_REG_PSI5_NBISET1_NBI25_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBISET1_NBI26 (w) */
#define RBA_REG_PSI5_NBISET1_NBI26_POS                                     RBA_REG_PSI5_UL(26)
#define RBA_REG_PSI5_NBISET1_NBI26_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBISET1_NBI27 (w) */
#define RBA_REG_PSI5_NBISET1_NBI27_POS                                     RBA_REG_PSI5_UL(27)
#define RBA_REG_PSI5_NBISET1_NBI27_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBISET1_NBI28 (w) */
#define RBA_REG_PSI5_NBISET1_NBI28_POS                                     RBA_REG_PSI5_UL(28)
#define RBA_REG_PSI5_NBISET1_NBI28_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBISET1_NBI29 (w) */
#define RBA_REG_PSI5_NBISET1_NBI29_POS                                     RBA_REG_PSI5_UL(29)
#define RBA_REG_PSI5_NBISET1_NBI29_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBISET1_NBI30 (w) */
#define RBA_REG_PSI5_NBISET1_NBI30_POS                                     RBA_REG_PSI5_UL(30)
#define RBA_REG_PSI5_NBISET1_NBI30_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBISET1_NBI31 (w) */
#define RBA_REG_PSI5_NBISET1_NBI31_POS                                     RBA_REG_PSI5_UL(31)
#define RBA_REG_PSI5_NBISET1_NBI31_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBISET2_NBI0 (w) */
#define RBA_REG_PSI5_NBISET2_NBI0_POS                                      RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_NBISET2_NBI0_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBISET2_NBI1 (w) */
#define RBA_REG_PSI5_NBISET2_NBI1_POS                                      RBA_REG_PSI5_UL(1)
#define RBA_REG_PSI5_NBISET2_NBI1_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBISET2_NBI2 (w) */
#define RBA_REG_PSI5_NBISET2_NBI2_POS                                      RBA_REG_PSI5_UL(2)
#define RBA_REG_PSI5_NBISET2_NBI2_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBISET2_NBI3 (w) */
#define RBA_REG_PSI5_NBISET2_NBI3_POS                                      RBA_REG_PSI5_UL(3)
#define RBA_REG_PSI5_NBISET2_NBI3_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBISET2_NBI4 (w) */
#define RBA_REG_PSI5_NBISET2_NBI4_POS                                      RBA_REG_PSI5_UL(4)
#define RBA_REG_PSI5_NBISET2_NBI4_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBISET2_NBI5 (w) */
#define RBA_REG_PSI5_NBISET2_NBI5_POS                                      RBA_REG_PSI5_UL(5)
#define RBA_REG_PSI5_NBISET2_NBI5_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBISET2_NBI6 (w) */
#define RBA_REG_PSI5_NBISET2_NBI6_POS                                      RBA_REG_PSI5_UL(6)
#define RBA_REG_PSI5_NBISET2_NBI6_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBISET2_NBI7 (w) */
#define RBA_REG_PSI5_NBISET2_NBI7_POS                                      RBA_REG_PSI5_UL(7)
#define RBA_REG_PSI5_NBISET2_NBI7_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBISET2_NBI8 (w) */
#define RBA_REG_PSI5_NBISET2_NBI8_POS                                      RBA_REG_PSI5_UL(8)
#define RBA_REG_PSI5_NBISET2_NBI8_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBISET2_NBI9 (w) */
#define RBA_REG_PSI5_NBISET2_NBI9_POS                                      RBA_REG_PSI5_UL(9)
#define RBA_REG_PSI5_NBISET2_NBI9_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBISET2_NBI10 (w) */
#define RBA_REG_PSI5_NBISET2_NBI10_POS                                     RBA_REG_PSI5_UL(10)
#define RBA_REG_PSI5_NBISET2_NBI10_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBISET2_NBI11 (w) */
#define RBA_REG_PSI5_NBISET2_NBI11_POS                                     RBA_REG_PSI5_UL(11)
#define RBA_REG_PSI5_NBISET2_NBI11_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBISET2_NBI12 (w) */
#define RBA_REG_PSI5_NBISET2_NBI12_POS                                     RBA_REG_PSI5_UL(12)
#define RBA_REG_PSI5_NBISET2_NBI12_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBISET2_NBI13 (w) */
#define RBA_REG_PSI5_NBISET2_NBI13_POS                                     RBA_REG_PSI5_UL(13)
#define RBA_REG_PSI5_NBISET2_NBI13_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBISET2_NBI14 (w) */
#define RBA_REG_PSI5_NBISET2_NBI14_POS                                     RBA_REG_PSI5_UL(14)
#define RBA_REG_PSI5_NBISET2_NBI14_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBISET2_NBI15 (w) */
#define RBA_REG_PSI5_NBISET2_NBI15_POS                                     RBA_REG_PSI5_UL(15)
#define RBA_REG_PSI5_NBISET2_NBI15_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBISET2_NBI16 (w) */
#define RBA_REG_PSI5_NBISET2_NBI16_POS                                     RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_NBISET2_NBI16_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBISET2_NBI17 (w) */
#define RBA_REG_PSI5_NBISET2_NBI17_POS                                     RBA_REG_PSI5_UL(17)
#define RBA_REG_PSI5_NBISET2_NBI17_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBISET2_NBI18 (w) */
#define RBA_REG_PSI5_NBISET2_NBI18_POS                                     RBA_REG_PSI5_UL(18)
#define RBA_REG_PSI5_NBISET2_NBI18_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBISET2_NBI19 (w) */
#define RBA_REG_PSI5_NBISET2_NBI19_POS                                     RBA_REG_PSI5_UL(19)
#define RBA_REG_PSI5_NBISET2_NBI19_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBISET2_NBI20 (w) */
#define RBA_REG_PSI5_NBISET2_NBI20_POS                                     RBA_REG_PSI5_UL(20)
#define RBA_REG_PSI5_NBISET2_NBI20_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBISET2_NBI21 (w) */
#define RBA_REG_PSI5_NBISET2_NBI21_POS                                     RBA_REG_PSI5_UL(21)
#define RBA_REG_PSI5_NBISET2_NBI21_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBISET2_NBI22 (w) */
#define RBA_REG_PSI5_NBISET2_NBI22_POS                                     RBA_REG_PSI5_UL(22)
#define RBA_REG_PSI5_NBISET2_NBI22_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBISET2_NBI23 (w) */
#define RBA_REG_PSI5_NBISET2_NBI23_POS                                     RBA_REG_PSI5_UL(23)
#define RBA_REG_PSI5_NBISET2_NBI23_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBISET2_NBI24 (w) */
#define RBA_REG_PSI5_NBISET2_NBI24_POS                                     RBA_REG_PSI5_UL(24)
#define RBA_REG_PSI5_NBISET2_NBI24_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBISET2_NBI25 (w) */
#define RBA_REG_PSI5_NBISET2_NBI25_POS                                     RBA_REG_PSI5_UL(25)
#define RBA_REG_PSI5_NBISET2_NBI25_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBISET2_NBI26 (w) */
#define RBA_REG_PSI5_NBISET2_NBI26_POS                                     RBA_REG_PSI5_UL(26)
#define RBA_REG_PSI5_NBISET2_NBI26_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBISET2_NBI27 (w) */
#define RBA_REG_PSI5_NBISET2_NBI27_POS                                     RBA_REG_PSI5_UL(27)
#define RBA_REG_PSI5_NBISET2_NBI27_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBISET2_NBI28 (w) */
#define RBA_REG_PSI5_NBISET2_NBI28_POS                                     RBA_REG_PSI5_UL(28)
#define RBA_REG_PSI5_NBISET2_NBI28_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBISET2_NBI29 (w) */
#define RBA_REG_PSI5_NBISET2_NBI29_POS                                     RBA_REG_PSI5_UL(29)
#define RBA_REG_PSI5_NBISET2_NBI29_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBISET2_NBI30 (w) */
#define RBA_REG_PSI5_NBISET2_NBI30_POS                                     RBA_REG_PSI5_UL(30)
#define RBA_REG_PSI5_NBISET2_NBI30_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBISET2_NBI31 (w) */
#define RBA_REG_PSI5_NBISET2_NBI31_POS                                     RBA_REG_PSI5_UL(31)
#define RBA_REG_PSI5_NBISET2_NBI31_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEISET0_TEI0 (w) */
#define RBA_REG_PSI5_TEISET0_TEI0_POS                                      RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_TEISET0_TEI0_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEISET0_TEI1 (w) */
#define RBA_REG_PSI5_TEISET0_TEI1_POS                                      RBA_REG_PSI5_UL(1)
#define RBA_REG_PSI5_TEISET0_TEI1_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEISET0_TEI2 (w) */
#define RBA_REG_PSI5_TEISET0_TEI2_POS                                      RBA_REG_PSI5_UL(2)
#define RBA_REG_PSI5_TEISET0_TEI2_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEISET0_TEI3 (w) */
#define RBA_REG_PSI5_TEISET0_TEI3_POS                                      RBA_REG_PSI5_UL(3)
#define RBA_REG_PSI5_TEISET0_TEI3_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEISET0_TEI4 (w) */
#define RBA_REG_PSI5_TEISET0_TEI4_POS                                      RBA_REG_PSI5_UL(4)
#define RBA_REG_PSI5_TEISET0_TEI4_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEISET0_TEI5 (w) */
#define RBA_REG_PSI5_TEISET0_TEI5_POS                                      RBA_REG_PSI5_UL(5)
#define RBA_REG_PSI5_TEISET0_TEI5_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEISET0_TEI6 (w) */
#define RBA_REG_PSI5_TEISET0_TEI6_POS                                      RBA_REG_PSI5_UL(6)
#define RBA_REG_PSI5_TEISET0_TEI6_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEISET0_TEI7 (w) */
#define RBA_REG_PSI5_TEISET0_TEI7_POS                                      RBA_REG_PSI5_UL(7)
#define RBA_REG_PSI5_TEISET0_TEI7_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEISET0_TEI8 (w) */
#define RBA_REG_PSI5_TEISET0_TEI8_POS                                      RBA_REG_PSI5_UL(8)
#define RBA_REG_PSI5_TEISET0_TEI8_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEISET0_TEI9 (w) */
#define RBA_REG_PSI5_TEISET0_TEI9_POS                                      RBA_REG_PSI5_UL(9)
#define RBA_REG_PSI5_TEISET0_TEI9_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEISET0_TEI10 (w) */
#define RBA_REG_PSI5_TEISET0_TEI10_POS                                     RBA_REG_PSI5_UL(10)
#define RBA_REG_PSI5_TEISET0_TEI10_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEISET0_TEI11 (w) */
#define RBA_REG_PSI5_TEISET0_TEI11_POS                                     RBA_REG_PSI5_UL(11)
#define RBA_REG_PSI5_TEISET0_TEI11_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEISET0_TEI12 (w) */
#define RBA_REG_PSI5_TEISET0_TEI12_POS                                     RBA_REG_PSI5_UL(12)
#define RBA_REG_PSI5_TEISET0_TEI12_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEISET0_TEI13 (w) */
#define RBA_REG_PSI5_TEISET0_TEI13_POS                                     RBA_REG_PSI5_UL(13)
#define RBA_REG_PSI5_TEISET0_TEI13_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEISET0_TEI14 (w) */
#define RBA_REG_PSI5_TEISET0_TEI14_POS                                     RBA_REG_PSI5_UL(14)
#define RBA_REG_PSI5_TEISET0_TEI14_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEISET0_TEI15 (w) */
#define RBA_REG_PSI5_TEISET0_TEI15_POS                                     RBA_REG_PSI5_UL(15)
#define RBA_REG_PSI5_TEISET0_TEI15_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEISET0_TEI16 (w) */
#define RBA_REG_PSI5_TEISET0_TEI16_POS                                     RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_TEISET0_TEI16_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEISET0_TEI17 (w) */
#define RBA_REG_PSI5_TEISET0_TEI17_POS                                     RBA_REG_PSI5_UL(17)
#define RBA_REG_PSI5_TEISET0_TEI17_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEISET0_TEI18 (w) */
#define RBA_REG_PSI5_TEISET0_TEI18_POS                                     RBA_REG_PSI5_UL(18)
#define RBA_REG_PSI5_TEISET0_TEI18_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEISET0_TEI19 (w) */
#define RBA_REG_PSI5_TEISET0_TEI19_POS                                     RBA_REG_PSI5_UL(19)
#define RBA_REG_PSI5_TEISET0_TEI19_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEISET0_TEI20 (w) */
#define RBA_REG_PSI5_TEISET0_TEI20_POS                                     RBA_REG_PSI5_UL(20)
#define RBA_REG_PSI5_TEISET0_TEI20_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEISET0_TEI21 (w) */
#define RBA_REG_PSI5_TEISET0_TEI21_POS                                     RBA_REG_PSI5_UL(21)
#define RBA_REG_PSI5_TEISET0_TEI21_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEISET0_TEI22 (w) */
#define RBA_REG_PSI5_TEISET0_TEI22_POS                                     RBA_REG_PSI5_UL(22)
#define RBA_REG_PSI5_TEISET0_TEI22_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEISET0_TEI23 (w) */
#define RBA_REG_PSI5_TEISET0_TEI23_POS                                     RBA_REG_PSI5_UL(23)
#define RBA_REG_PSI5_TEISET0_TEI23_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEISET0_TEI24 (w) */
#define RBA_REG_PSI5_TEISET0_TEI24_POS                                     RBA_REG_PSI5_UL(24)
#define RBA_REG_PSI5_TEISET0_TEI24_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEISET0_TEI25 (w) */
#define RBA_REG_PSI5_TEISET0_TEI25_POS                                     RBA_REG_PSI5_UL(25)
#define RBA_REG_PSI5_TEISET0_TEI25_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEISET0_TEI26 (w) */
#define RBA_REG_PSI5_TEISET0_TEI26_POS                                     RBA_REG_PSI5_UL(26)
#define RBA_REG_PSI5_TEISET0_TEI26_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEISET0_TEI27 (w) */
#define RBA_REG_PSI5_TEISET0_TEI27_POS                                     RBA_REG_PSI5_UL(27)
#define RBA_REG_PSI5_TEISET0_TEI27_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEISET0_TEI28 (w) */
#define RBA_REG_PSI5_TEISET0_TEI28_POS                                     RBA_REG_PSI5_UL(28)
#define RBA_REG_PSI5_TEISET0_TEI28_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEISET0_TEI29 (w) */
#define RBA_REG_PSI5_TEISET0_TEI29_POS                                     RBA_REG_PSI5_UL(29)
#define RBA_REG_PSI5_TEISET0_TEI29_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEISET0_TEI30 (w) */
#define RBA_REG_PSI5_TEISET0_TEI30_POS                                     RBA_REG_PSI5_UL(30)
#define RBA_REG_PSI5_TEISET0_TEI30_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEISET0_TEI31 (w) */
#define RBA_REG_PSI5_TEISET0_TEI31_POS                                     RBA_REG_PSI5_UL(31)
#define RBA_REG_PSI5_TEISET0_TEI31_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEISET1_TEI0 (w) */
#define RBA_REG_PSI5_TEISET1_TEI0_POS                                      RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_TEISET1_TEI0_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEISET1_TEI1 (w) */
#define RBA_REG_PSI5_TEISET1_TEI1_POS                                      RBA_REG_PSI5_UL(1)
#define RBA_REG_PSI5_TEISET1_TEI1_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEISET1_TEI2 (w) */
#define RBA_REG_PSI5_TEISET1_TEI2_POS                                      RBA_REG_PSI5_UL(2)
#define RBA_REG_PSI5_TEISET1_TEI2_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEISET1_TEI3 (w) */
#define RBA_REG_PSI5_TEISET1_TEI3_POS                                      RBA_REG_PSI5_UL(3)
#define RBA_REG_PSI5_TEISET1_TEI3_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEISET1_TEI4 (w) */
#define RBA_REG_PSI5_TEISET1_TEI4_POS                                      RBA_REG_PSI5_UL(4)
#define RBA_REG_PSI5_TEISET1_TEI4_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEISET1_TEI5 (w) */
#define RBA_REG_PSI5_TEISET1_TEI5_POS                                      RBA_REG_PSI5_UL(5)
#define RBA_REG_PSI5_TEISET1_TEI5_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEISET1_TEI6 (w) */
#define RBA_REG_PSI5_TEISET1_TEI6_POS                                      RBA_REG_PSI5_UL(6)
#define RBA_REG_PSI5_TEISET1_TEI6_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEISET1_TEI7 (w) */
#define RBA_REG_PSI5_TEISET1_TEI7_POS                                      RBA_REG_PSI5_UL(7)
#define RBA_REG_PSI5_TEISET1_TEI7_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEISET1_TEI8 (w) */
#define RBA_REG_PSI5_TEISET1_TEI8_POS                                      RBA_REG_PSI5_UL(8)
#define RBA_REG_PSI5_TEISET1_TEI8_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEISET1_TEI9 (w) */
#define RBA_REG_PSI5_TEISET1_TEI9_POS                                      RBA_REG_PSI5_UL(9)
#define RBA_REG_PSI5_TEISET1_TEI9_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEISET1_TEI10 (w) */
#define RBA_REG_PSI5_TEISET1_TEI10_POS                                     RBA_REG_PSI5_UL(10)
#define RBA_REG_PSI5_TEISET1_TEI10_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEISET1_TEI11 (w) */
#define RBA_REG_PSI5_TEISET1_TEI11_POS                                     RBA_REG_PSI5_UL(11)
#define RBA_REG_PSI5_TEISET1_TEI11_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEISET1_TEI12 (w) */
#define RBA_REG_PSI5_TEISET1_TEI12_POS                                     RBA_REG_PSI5_UL(12)
#define RBA_REG_PSI5_TEISET1_TEI12_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEISET1_TEI13 (w) */
#define RBA_REG_PSI5_TEISET1_TEI13_POS                                     RBA_REG_PSI5_UL(13)
#define RBA_REG_PSI5_TEISET1_TEI13_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEISET1_TEI14 (w) */
#define RBA_REG_PSI5_TEISET1_TEI14_POS                                     RBA_REG_PSI5_UL(14)
#define RBA_REG_PSI5_TEISET1_TEI14_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEISET1_TEI15 (w) */
#define RBA_REG_PSI5_TEISET1_TEI15_POS                                     RBA_REG_PSI5_UL(15)
#define RBA_REG_PSI5_TEISET1_TEI15_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEISET1_TEI16 (w) */
#define RBA_REG_PSI5_TEISET1_TEI16_POS                                     RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_TEISET1_TEI16_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEISET1_TEI17 (w) */
#define RBA_REG_PSI5_TEISET1_TEI17_POS                                     RBA_REG_PSI5_UL(17)
#define RBA_REG_PSI5_TEISET1_TEI17_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEISET1_TEI18 (w) */
#define RBA_REG_PSI5_TEISET1_TEI18_POS                                     RBA_REG_PSI5_UL(18)
#define RBA_REG_PSI5_TEISET1_TEI18_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEISET1_TEI19 (w) */
#define RBA_REG_PSI5_TEISET1_TEI19_POS                                     RBA_REG_PSI5_UL(19)
#define RBA_REG_PSI5_TEISET1_TEI19_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEISET1_TEI20 (w) */
#define RBA_REG_PSI5_TEISET1_TEI20_POS                                     RBA_REG_PSI5_UL(20)
#define RBA_REG_PSI5_TEISET1_TEI20_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEISET1_TEI21 (w) */
#define RBA_REG_PSI5_TEISET1_TEI21_POS                                     RBA_REG_PSI5_UL(21)
#define RBA_REG_PSI5_TEISET1_TEI21_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEISET1_TEI22 (w) */
#define RBA_REG_PSI5_TEISET1_TEI22_POS                                     RBA_REG_PSI5_UL(22)
#define RBA_REG_PSI5_TEISET1_TEI22_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEISET1_TEI23 (w) */
#define RBA_REG_PSI5_TEISET1_TEI23_POS                                     RBA_REG_PSI5_UL(23)
#define RBA_REG_PSI5_TEISET1_TEI23_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEISET1_TEI24 (w) */
#define RBA_REG_PSI5_TEISET1_TEI24_POS                                     RBA_REG_PSI5_UL(24)
#define RBA_REG_PSI5_TEISET1_TEI24_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEISET1_TEI25 (w) */
#define RBA_REG_PSI5_TEISET1_TEI25_POS                                     RBA_REG_PSI5_UL(25)
#define RBA_REG_PSI5_TEISET1_TEI25_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEISET1_TEI26 (w) */
#define RBA_REG_PSI5_TEISET1_TEI26_POS                                     RBA_REG_PSI5_UL(26)
#define RBA_REG_PSI5_TEISET1_TEI26_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEISET1_TEI27 (w) */
#define RBA_REG_PSI5_TEISET1_TEI27_POS                                     RBA_REG_PSI5_UL(27)
#define RBA_REG_PSI5_TEISET1_TEI27_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEISET1_TEI28 (w) */
#define RBA_REG_PSI5_TEISET1_TEI28_POS                                     RBA_REG_PSI5_UL(28)
#define RBA_REG_PSI5_TEISET1_TEI28_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEISET1_TEI29 (w) */
#define RBA_REG_PSI5_TEISET1_TEI29_POS                                     RBA_REG_PSI5_UL(29)
#define RBA_REG_PSI5_TEISET1_TEI29_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEISET1_TEI30 (w) */
#define RBA_REG_PSI5_TEISET1_TEI30_POS                                     RBA_REG_PSI5_UL(30)
#define RBA_REG_PSI5_TEISET1_TEI30_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEISET1_TEI31 (w) */
#define RBA_REG_PSI5_TEISET1_TEI31_POS                                     RBA_REG_PSI5_UL(31)
#define RBA_REG_PSI5_TEISET1_TEI31_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEISET2_TEI0 (w) */
#define RBA_REG_PSI5_TEISET2_TEI0_POS                                      RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_TEISET2_TEI0_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEISET2_TEI1 (w) */
#define RBA_REG_PSI5_TEISET2_TEI1_POS                                      RBA_REG_PSI5_UL(1)
#define RBA_REG_PSI5_TEISET2_TEI1_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEISET2_TEI2 (w) */
#define RBA_REG_PSI5_TEISET2_TEI2_POS                                      RBA_REG_PSI5_UL(2)
#define RBA_REG_PSI5_TEISET2_TEI2_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEISET2_TEI3 (w) */
#define RBA_REG_PSI5_TEISET2_TEI3_POS                                      RBA_REG_PSI5_UL(3)
#define RBA_REG_PSI5_TEISET2_TEI3_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEISET2_TEI4 (w) */
#define RBA_REG_PSI5_TEISET2_TEI4_POS                                      RBA_REG_PSI5_UL(4)
#define RBA_REG_PSI5_TEISET2_TEI4_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEISET2_TEI5 (w) */
#define RBA_REG_PSI5_TEISET2_TEI5_POS                                      RBA_REG_PSI5_UL(5)
#define RBA_REG_PSI5_TEISET2_TEI5_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEISET2_TEI6 (w) */
#define RBA_REG_PSI5_TEISET2_TEI6_POS                                      RBA_REG_PSI5_UL(6)
#define RBA_REG_PSI5_TEISET2_TEI6_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEISET2_TEI7 (w) */
#define RBA_REG_PSI5_TEISET2_TEI7_POS                                      RBA_REG_PSI5_UL(7)
#define RBA_REG_PSI5_TEISET2_TEI7_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEISET2_TEI8 (w) */
#define RBA_REG_PSI5_TEISET2_TEI8_POS                                      RBA_REG_PSI5_UL(8)
#define RBA_REG_PSI5_TEISET2_TEI8_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEISET2_TEI9 (w) */
#define RBA_REG_PSI5_TEISET2_TEI9_POS                                      RBA_REG_PSI5_UL(9)
#define RBA_REG_PSI5_TEISET2_TEI9_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEISET2_TEI10 (w) */
#define RBA_REG_PSI5_TEISET2_TEI10_POS                                     RBA_REG_PSI5_UL(10)
#define RBA_REG_PSI5_TEISET2_TEI10_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEISET2_TEI11 (w) */
#define RBA_REG_PSI5_TEISET2_TEI11_POS                                     RBA_REG_PSI5_UL(11)
#define RBA_REG_PSI5_TEISET2_TEI11_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEISET2_TEI12 (w) */
#define RBA_REG_PSI5_TEISET2_TEI12_POS                                     RBA_REG_PSI5_UL(12)
#define RBA_REG_PSI5_TEISET2_TEI12_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEISET2_TEI13 (w) */
#define RBA_REG_PSI5_TEISET2_TEI13_POS                                     RBA_REG_PSI5_UL(13)
#define RBA_REG_PSI5_TEISET2_TEI13_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEISET2_TEI14 (w) */
#define RBA_REG_PSI5_TEISET2_TEI14_POS                                     RBA_REG_PSI5_UL(14)
#define RBA_REG_PSI5_TEISET2_TEI14_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEISET2_TEI15 (w) */
#define RBA_REG_PSI5_TEISET2_TEI15_POS                                     RBA_REG_PSI5_UL(15)
#define RBA_REG_PSI5_TEISET2_TEI15_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEISET2_TEI16 (w) */
#define RBA_REG_PSI5_TEISET2_TEI16_POS                                     RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_TEISET2_TEI16_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEISET2_TEI17 (w) */
#define RBA_REG_PSI5_TEISET2_TEI17_POS                                     RBA_REG_PSI5_UL(17)
#define RBA_REG_PSI5_TEISET2_TEI17_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEISET2_TEI18 (w) */
#define RBA_REG_PSI5_TEISET2_TEI18_POS                                     RBA_REG_PSI5_UL(18)
#define RBA_REG_PSI5_TEISET2_TEI18_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEISET2_TEI19 (w) */
#define RBA_REG_PSI5_TEISET2_TEI19_POS                                     RBA_REG_PSI5_UL(19)
#define RBA_REG_PSI5_TEISET2_TEI19_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEISET2_TEI20 (w) */
#define RBA_REG_PSI5_TEISET2_TEI20_POS                                     RBA_REG_PSI5_UL(20)
#define RBA_REG_PSI5_TEISET2_TEI20_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEISET2_TEI21 (w) */
#define RBA_REG_PSI5_TEISET2_TEI21_POS                                     RBA_REG_PSI5_UL(21)
#define RBA_REG_PSI5_TEISET2_TEI21_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEISET2_TEI22 (w) */
#define RBA_REG_PSI5_TEISET2_TEI22_POS                                     RBA_REG_PSI5_UL(22)
#define RBA_REG_PSI5_TEISET2_TEI22_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEISET2_TEI23 (w) */
#define RBA_REG_PSI5_TEISET2_TEI23_POS                                     RBA_REG_PSI5_UL(23)
#define RBA_REG_PSI5_TEISET2_TEI23_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEISET2_TEI24 (w) */
#define RBA_REG_PSI5_TEISET2_TEI24_POS                                     RBA_REG_PSI5_UL(24)
#define RBA_REG_PSI5_TEISET2_TEI24_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEISET2_TEI25 (w) */
#define RBA_REG_PSI5_TEISET2_TEI25_POS                                     RBA_REG_PSI5_UL(25)
#define RBA_REG_PSI5_TEISET2_TEI25_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEISET2_TEI26 (w) */
#define RBA_REG_PSI5_TEISET2_TEI26_POS                                     RBA_REG_PSI5_UL(26)
#define RBA_REG_PSI5_TEISET2_TEI26_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEISET2_TEI27 (w) */
#define RBA_REG_PSI5_TEISET2_TEI27_POS                                     RBA_REG_PSI5_UL(27)
#define RBA_REG_PSI5_TEISET2_TEI27_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEISET2_TEI28 (w) */
#define RBA_REG_PSI5_TEISET2_TEI28_POS                                     RBA_REG_PSI5_UL(28)
#define RBA_REG_PSI5_TEISET2_TEI28_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEISET2_TEI29 (w) */
#define RBA_REG_PSI5_TEISET2_TEI29_POS                                     RBA_REG_PSI5_UL(29)
#define RBA_REG_PSI5_TEISET2_TEI29_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEISET2_TEI30 (w) */
#define RBA_REG_PSI5_TEISET2_TEI30_POS                                     RBA_REG_PSI5_UL(30)
#define RBA_REG_PSI5_TEISET2_TEI30_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEISET2_TEI31 (w) */
#define RBA_REG_PSI5_TEISET2_TEI31_POS                                     RBA_REG_PSI5_UL(31)
#define RBA_REG_PSI5_TEISET2_TEI31_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCISET0_CRCI0 (w) */
#define RBA_REG_PSI5_CRCISET0_CRCI0_POS                                    RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_CRCISET0_CRCI0_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCISET0_CRCI1 (w) */
#define RBA_REG_PSI5_CRCISET0_CRCI1_POS                                    RBA_REG_PSI5_UL(1)
#define RBA_REG_PSI5_CRCISET0_CRCI1_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCISET0_CRCI2 (w) */
#define RBA_REG_PSI5_CRCISET0_CRCI2_POS                                    RBA_REG_PSI5_UL(2)
#define RBA_REG_PSI5_CRCISET0_CRCI2_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCISET0_CRCI3 (w) */
#define RBA_REG_PSI5_CRCISET0_CRCI3_POS                                    RBA_REG_PSI5_UL(3)
#define RBA_REG_PSI5_CRCISET0_CRCI3_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCISET0_CRCI4 (w) */
#define RBA_REG_PSI5_CRCISET0_CRCI4_POS                                    RBA_REG_PSI5_UL(4)
#define RBA_REG_PSI5_CRCISET0_CRCI4_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCISET0_CRCI5 (w) */
#define RBA_REG_PSI5_CRCISET0_CRCI5_POS                                    RBA_REG_PSI5_UL(5)
#define RBA_REG_PSI5_CRCISET0_CRCI5_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCISET0_CRCI6 (w) */
#define RBA_REG_PSI5_CRCISET0_CRCI6_POS                                    RBA_REG_PSI5_UL(6)
#define RBA_REG_PSI5_CRCISET0_CRCI6_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCISET0_CRCI7 (w) */
#define RBA_REG_PSI5_CRCISET0_CRCI7_POS                                    RBA_REG_PSI5_UL(7)
#define RBA_REG_PSI5_CRCISET0_CRCI7_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCISET0_CRCI8 (w) */
#define RBA_REG_PSI5_CRCISET0_CRCI8_POS                                    RBA_REG_PSI5_UL(8)
#define RBA_REG_PSI5_CRCISET0_CRCI8_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCISET0_CRCI9 (w) */
#define RBA_REG_PSI5_CRCISET0_CRCI9_POS                                    RBA_REG_PSI5_UL(9)
#define RBA_REG_PSI5_CRCISET0_CRCI9_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCISET0_CRCI10 (w) */
#define RBA_REG_PSI5_CRCISET0_CRCI10_POS                                   RBA_REG_PSI5_UL(10)
#define RBA_REG_PSI5_CRCISET0_CRCI10_LEN                                   RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCISET0_CRCI11 (w) */
#define RBA_REG_PSI5_CRCISET0_CRCI11_POS                                   RBA_REG_PSI5_UL(11)
#define RBA_REG_PSI5_CRCISET0_CRCI11_LEN                                   RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCISET0_CRCI12 (w) */
#define RBA_REG_PSI5_CRCISET0_CRCI12_POS                                   RBA_REG_PSI5_UL(12)
#define RBA_REG_PSI5_CRCISET0_CRCI12_LEN                                   RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCISET0_CRCI13 (w) */
#define RBA_REG_PSI5_CRCISET0_CRCI13_POS                                   RBA_REG_PSI5_UL(13)
#define RBA_REG_PSI5_CRCISET0_CRCI13_LEN                                   RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCISET0_CRCI14 (w) */
#define RBA_REG_PSI5_CRCISET0_CRCI14_POS                                   RBA_REG_PSI5_UL(14)
#define RBA_REG_PSI5_CRCISET0_CRCI14_LEN                                   RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCISET0_CRCI15 (w) */
#define RBA_REG_PSI5_CRCISET0_CRCI15_POS                                   RBA_REG_PSI5_UL(15)
#define RBA_REG_PSI5_CRCISET0_CRCI15_LEN                                   RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCISET0_CRCI16 (w) */
#define RBA_REG_PSI5_CRCISET0_CRCI16_POS                                   RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_CRCISET0_CRCI16_LEN                                   RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCISET0_CRCI17 (w) */
#define RBA_REG_PSI5_CRCISET0_CRCI17_POS                                   RBA_REG_PSI5_UL(17)
#define RBA_REG_PSI5_CRCISET0_CRCI17_LEN                                   RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCISET0_CRCI18 (w) */
#define RBA_REG_PSI5_CRCISET0_CRCI18_POS                                   RBA_REG_PSI5_UL(18)
#define RBA_REG_PSI5_CRCISET0_CRCI18_LEN                                   RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCISET0_CRCI19 (w) */
#define RBA_REG_PSI5_CRCISET0_CRCI19_POS                                   RBA_REG_PSI5_UL(19)
#define RBA_REG_PSI5_CRCISET0_CRCI19_LEN                                   RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCISET0_CRCI20 (w) */
#define RBA_REG_PSI5_CRCISET0_CRCI20_POS                                   RBA_REG_PSI5_UL(20)
#define RBA_REG_PSI5_CRCISET0_CRCI20_LEN                                   RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCISET0_CRCI21 (w) */
#define RBA_REG_PSI5_CRCISET0_CRCI21_POS                                   RBA_REG_PSI5_UL(21)
#define RBA_REG_PSI5_CRCISET0_CRCI21_LEN                                   RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCISET0_CRCI22 (w) */
#define RBA_REG_PSI5_CRCISET0_CRCI22_POS                                   RBA_REG_PSI5_UL(22)
#define RBA_REG_PSI5_CRCISET0_CRCI22_LEN                                   RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCISET0_CRCI23 (w) */
#define RBA_REG_PSI5_CRCISET0_CRCI23_POS                                   RBA_REG_PSI5_UL(23)
#define RBA_REG_PSI5_CRCISET0_CRCI23_LEN                                   RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCISET0_CRCI24 (w) */
#define RBA_REG_PSI5_CRCISET0_CRCI24_POS                                   RBA_REG_PSI5_UL(24)
#define RBA_REG_PSI5_CRCISET0_CRCI24_LEN                                   RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCISET0_CRCI25 (w) */
#define RBA_REG_PSI5_CRCISET0_CRCI25_POS                                   RBA_REG_PSI5_UL(25)
#define RBA_REG_PSI5_CRCISET0_CRCI25_LEN                                   RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCISET0_CRCI26 (w) */
#define RBA_REG_PSI5_CRCISET0_CRCI26_POS                                   RBA_REG_PSI5_UL(26)
#define RBA_REG_PSI5_CRCISET0_CRCI26_LEN                                   RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCISET0_CRCI27 (w) */
#define RBA_REG_PSI5_CRCISET0_CRCI27_POS                                   RBA_REG_PSI5_UL(27)
#define RBA_REG_PSI5_CRCISET0_CRCI27_LEN                                   RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCISET0_CRCI28 (w) */
#define RBA_REG_PSI5_CRCISET0_CRCI28_POS                                   RBA_REG_PSI5_UL(28)
#define RBA_REG_PSI5_CRCISET0_CRCI28_LEN                                   RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCISET0_CRCI29 (w) */
#define RBA_REG_PSI5_CRCISET0_CRCI29_POS                                   RBA_REG_PSI5_UL(29)
#define RBA_REG_PSI5_CRCISET0_CRCI29_LEN                                   RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCISET0_CRCI30 (w) */
#define RBA_REG_PSI5_CRCISET0_CRCI30_POS                                   RBA_REG_PSI5_UL(30)
#define RBA_REG_PSI5_CRCISET0_CRCI30_LEN                                   RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCISET0_CRCI31 (w) */
#define RBA_REG_PSI5_CRCISET0_CRCI31_POS                                   RBA_REG_PSI5_UL(31)
#define RBA_REG_PSI5_CRCISET0_CRCI31_LEN                                   RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCISET1_CRCI0 (w) */
#define RBA_REG_PSI5_CRCISET1_CRCI0_POS                                    RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_CRCISET1_CRCI0_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCISET1_CRCI1 (w) */
#define RBA_REG_PSI5_CRCISET1_CRCI1_POS                                    RBA_REG_PSI5_UL(1)
#define RBA_REG_PSI5_CRCISET1_CRCI1_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCISET1_CRCI2 (w) */
#define RBA_REG_PSI5_CRCISET1_CRCI2_POS                                    RBA_REG_PSI5_UL(2)
#define RBA_REG_PSI5_CRCISET1_CRCI2_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCISET1_CRCI3 (w) */
#define RBA_REG_PSI5_CRCISET1_CRCI3_POS                                    RBA_REG_PSI5_UL(3)
#define RBA_REG_PSI5_CRCISET1_CRCI3_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCISET1_CRCI4 (w) */
#define RBA_REG_PSI5_CRCISET1_CRCI4_POS                                    RBA_REG_PSI5_UL(4)
#define RBA_REG_PSI5_CRCISET1_CRCI4_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCISET1_CRCI5 (w) */
#define RBA_REG_PSI5_CRCISET1_CRCI5_POS                                    RBA_REG_PSI5_UL(5)
#define RBA_REG_PSI5_CRCISET1_CRCI5_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCISET1_CRCI6 (w) */
#define RBA_REG_PSI5_CRCISET1_CRCI6_POS                                    RBA_REG_PSI5_UL(6)
#define RBA_REG_PSI5_CRCISET1_CRCI6_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCISET1_CRCI7 (w) */
#define RBA_REG_PSI5_CRCISET1_CRCI7_POS                                    RBA_REG_PSI5_UL(7)
#define RBA_REG_PSI5_CRCISET1_CRCI7_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCISET1_CRCI8 (w) */
#define RBA_REG_PSI5_CRCISET1_CRCI8_POS                                    RBA_REG_PSI5_UL(8)
#define RBA_REG_PSI5_CRCISET1_CRCI8_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCISET1_CRCI9 (w) */
#define RBA_REG_PSI5_CRCISET1_CRCI9_POS                                    RBA_REG_PSI5_UL(9)
#define RBA_REG_PSI5_CRCISET1_CRCI9_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCISET1_CRCI10 (w) */
#define RBA_REG_PSI5_CRCISET1_CRCI10_POS                                   RBA_REG_PSI5_UL(10)
#define RBA_REG_PSI5_CRCISET1_CRCI10_LEN                                   RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCISET1_CRCI11 (w) */
#define RBA_REG_PSI5_CRCISET1_CRCI11_POS                                   RBA_REG_PSI5_UL(11)
#define RBA_REG_PSI5_CRCISET1_CRCI11_LEN                                   RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCISET1_CRCI12 (w) */
#define RBA_REG_PSI5_CRCISET1_CRCI12_POS                                   RBA_REG_PSI5_UL(12)
#define RBA_REG_PSI5_CRCISET1_CRCI12_LEN                                   RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCISET1_CRCI13 (w) */
#define RBA_REG_PSI5_CRCISET1_CRCI13_POS                                   RBA_REG_PSI5_UL(13)
#define RBA_REG_PSI5_CRCISET1_CRCI13_LEN                                   RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCISET1_CRCI14 (w) */
#define RBA_REG_PSI5_CRCISET1_CRCI14_POS                                   RBA_REG_PSI5_UL(14)
#define RBA_REG_PSI5_CRCISET1_CRCI14_LEN                                   RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCISET1_CRCI15 (w) */
#define RBA_REG_PSI5_CRCISET1_CRCI15_POS                                   RBA_REG_PSI5_UL(15)
#define RBA_REG_PSI5_CRCISET1_CRCI15_LEN                                   RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCISET1_CRCI16 (w) */
#define RBA_REG_PSI5_CRCISET1_CRCI16_POS                                   RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_CRCISET1_CRCI16_LEN                                   RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCISET1_CRCI17 (w) */
#define RBA_REG_PSI5_CRCISET1_CRCI17_POS                                   RBA_REG_PSI5_UL(17)
#define RBA_REG_PSI5_CRCISET1_CRCI17_LEN                                   RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCISET1_CRCI18 (w) */
#define RBA_REG_PSI5_CRCISET1_CRCI18_POS                                   RBA_REG_PSI5_UL(18)
#define RBA_REG_PSI5_CRCISET1_CRCI18_LEN                                   RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCISET1_CRCI19 (w) */
#define RBA_REG_PSI5_CRCISET1_CRCI19_POS                                   RBA_REG_PSI5_UL(19)
#define RBA_REG_PSI5_CRCISET1_CRCI19_LEN                                   RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCISET1_CRCI20 (w) */
#define RBA_REG_PSI5_CRCISET1_CRCI20_POS                                   RBA_REG_PSI5_UL(20)
#define RBA_REG_PSI5_CRCISET1_CRCI20_LEN                                   RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCISET1_CRCI21 (w) */
#define RBA_REG_PSI5_CRCISET1_CRCI21_POS                                   RBA_REG_PSI5_UL(21)
#define RBA_REG_PSI5_CRCISET1_CRCI21_LEN                                   RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCISET1_CRCI22 (w) */
#define RBA_REG_PSI5_CRCISET1_CRCI22_POS                                   RBA_REG_PSI5_UL(22)
#define RBA_REG_PSI5_CRCISET1_CRCI22_LEN                                   RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCISET1_CRCI23 (w) */
#define RBA_REG_PSI5_CRCISET1_CRCI23_POS                                   RBA_REG_PSI5_UL(23)
#define RBA_REG_PSI5_CRCISET1_CRCI23_LEN                                   RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCISET1_CRCI24 (w) */
#define RBA_REG_PSI5_CRCISET1_CRCI24_POS                                   RBA_REG_PSI5_UL(24)
#define RBA_REG_PSI5_CRCISET1_CRCI24_LEN                                   RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCISET1_CRCI25 (w) */
#define RBA_REG_PSI5_CRCISET1_CRCI25_POS                                   RBA_REG_PSI5_UL(25)
#define RBA_REG_PSI5_CRCISET1_CRCI25_LEN                                   RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCISET1_CRCI26 (w) */
#define RBA_REG_PSI5_CRCISET1_CRCI26_POS                                   RBA_REG_PSI5_UL(26)
#define RBA_REG_PSI5_CRCISET1_CRCI26_LEN                                   RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCISET1_CRCI27 (w) */
#define RBA_REG_PSI5_CRCISET1_CRCI27_POS                                   RBA_REG_PSI5_UL(27)
#define RBA_REG_PSI5_CRCISET1_CRCI27_LEN                                   RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCISET1_CRCI28 (w) */
#define RBA_REG_PSI5_CRCISET1_CRCI28_POS                                   RBA_REG_PSI5_UL(28)
#define RBA_REG_PSI5_CRCISET1_CRCI28_LEN                                   RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCISET1_CRCI29 (w) */
#define RBA_REG_PSI5_CRCISET1_CRCI29_POS                                   RBA_REG_PSI5_UL(29)
#define RBA_REG_PSI5_CRCISET1_CRCI29_LEN                                   RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCISET1_CRCI30 (w) */
#define RBA_REG_PSI5_CRCISET1_CRCI30_POS                                   RBA_REG_PSI5_UL(30)
#define RBA_REG_PSI5_CRCISET1_CRCI30_LEN                                   RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCISET1_CRCI31 (w) */
#define RBA_REG_PSI5_CRCISET1_CRCI31_POS                                   RBA_REG_PSI5_UL(31)
#define RBA_REG_PSI5_CRCISET1_CRCI31_LEN                                   RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCISET2_CRCI0 (w) */
#define RBA_REG_PSI5_CRCISET2_CRCI0_POS                                    RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_CRCISET2_CRCI0_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCISET2_CRCI1 (w) */
#define RBA_REG_PSI5_CRCISET2_CRCI1_POS                                    RBA_REG_PSI5_UL(1)
#define RBA_REG_PSI5_CRCISET2_CRCI1_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCISET2_CRCI2 (w) */
#define RBA_REG_PSI5_CRCISET2_CRCI2_POS                                    RBA_REG_PSI5_UL(2)
#define RBA_REG_PSI5_CRCISET2_CRCI2_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCISET2_CRCI3 (w) */
#define RBA_REG_PSI5_CRCISET2_CRCI3_POS                                    RBA_REG_PSI5_UL(3)
#define RBA_REG_PSI5_CRCISET2_CRCI3_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCISET2_CRCI4 (w) */
#define RBA_REG_PSI5_CRCISET2_CRCI4_POS                                    RBA_REG_PSI5_UL(4)
#define RBA_REG_PSI5_CRCISET2_CRCI4_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCISET2_CRCI5 (w) */
#define RBA_REG_PSI5_CRCISET2_CRCI5_POS                                    RBA_REG_PSI5_UL(5)
#define RBA_REG_PSI5_CRCISET2_CRCI5_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCISET2_CRCI6 (w) */
#define RBA_REG_PSI5_CRCISET2_CRCI6_POS                                    RBA_REG_PSI5_UL(6)
#define RBA_REG_PSI5_CRCISET2_CRCI6_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCISET2_CRCI7 (w) */
#define RBA_REG_PSI5_CRCISET2_CRCI7_POS                                    RBA_REG_PSI5_UL(7)
#define RBA_REG_PSI5_CRCISET2_CRCI7_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCISET2_CRCI8 (w) */
#define RBA_REG_PSI5_CRCISET2_CRCI8_POS                                    RBA_REG_PSI5_UL(8)
#define RBA_REG_PSI5_CRCISET2_CRCI8_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCISET2_CRCI9 (w) */
#define RBA_REG_PSI5_CRCISET2_CRCI9_POS                                    RBA_REG_PSI5_UL(9)
#define RBA_REG_PSI5_CRCISET2_CRCI9_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCISET2_CRCI10 (w) */
#define RBA_REG_PSI5_CRCISET2_CRCI10_POS                                   RBA_REG_PSI5_UL(10)
#define RBA_REG_PSI5_CRCISET2_CRCI10_LEN                                   RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCISET2_CRCI11 (w) */
#define RBA_REG_PSI5_CRCISET2_CRCI11_POS                                   RBA_REG_PSI5_UL(11)
#define RBA_REG_PSI5_CRCISET2_CRCI11_LEN                                   RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCISET2_CRCI12 (w) */
#define RBA_REG_PSI5_CRCISET2_CRCI12_POS                                   RBA_REG_PSI5_UL(12)
#define RBA_REG_PSI5_CRCISET2_CRCI12_LEN                                   RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCISET2_CRCI13 (w) */
#define RBA_REG_PSI5_CRCISET2_CRCI13_POS                                   RBA_REG_PSI5_UL(13)
#define RBA_REG_PSI5_CRCISET2_CRCI13_LEN                                   RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCISET2_CRCI14 (w) */
#define RBA_REG_PSI5_CRCISET2_CRCI14_POS                                   RBA_REG_PSI5_UL(14)
#define RBA_REG_PSI5_CRCISET2_CRCI14_LEN                                   RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCISET2_CRCI15 (w) */
#define RBA_REG_PSI5_CRCISET2_CRCI15_POS                                   RBA_REG_PSI5_UL(15)
#define RBA_REG_PSI5_CRCISET2_CRCI15_LEN                                   RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCISET2_CRCI16 (w) */
#define RBA_REG_PSI5_CRCISET2_CRCI16_POS                                   RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_CRCISET2_CRCI16_LEN                                   RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCISET2_CRCI17 (w) */
#define RBA_REG_PSI5_CRCISET2_CRCI17_POS                                   RBA_REG_PSI5_UL(17)
#define RBA_REG_PSI5_CRCISET2_CRCI17_LEN                                   RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCISET2_CRCI18 (w) */
#define RBA_REG_PSI5_CRCISET2_CRCI18_POS                                   RBA_REG_PSI5_UL(18)
#define RBA_REG_PSI5_CRCISET2_CRCI18_LEN                                   RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCISET2_CRCI19 (w) */
#define RBA_REG_PSI5_CRCISET2_CRCI19_POS                                   RBA_REG_PSI5_UL(19)
#define RBA_REG_PSI5_CRCISET2_CRCI19_LEN                                   RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCISET2_CRCI20 (w) */
#define RBA_REG_PSI5_CRCISET2_CRCI20_POS                                   RBA_REG_PSI5_UL(20)
#define RBA_REG_PSI5_CRCISET2_CRCI20_LEN                                   RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCISET2_CRCI21 (w) */
#define RBA_REG_PSI5_CRCISET2_CRCI21_POS                                   RBA_REG_PSI5_UL(21)
#define RBA_REG_PSI5_CRCISET2_CRCI21_LEN                                   RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCISET2_CRCI22 (w) */
#define RBA_REG_PSI5_CRCISET2_CRCI22_POS                                   RBA_REG_PSI5_UL(22)
#define RBA_REG_PSI5_CRCISET2_CRCI22_LEN                                   RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCISET2_CRCI23 (w) */
#define RBA_REG_PSI5_CRCISET2_CRCI23_POS                                   RBA_REG_PSI5_UL(23)
#define RBA_REG_PSI5_CRCISET2_CRCI23_LEN                                   RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCISET2_CRCI24 (w) */
#define RBA_REG_PSI5_CRCISET2_CRCI24_POS                                   RBA_REG_PSI5_UL(24)
#define RBA_REG_PSI5_CRCISET2_CRCI24_LEN                                   RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCISET2_CRCI25 (w) */
#define RBA_REG_PSI5_CRCISET2_CRCI25_POS                                   RBA_REG_PSI5_UL(25)
#define RBA_REG_PSI5_CRCISET2_CRCI25_LEN                                   RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCISET2_CRCI26 (w) */
#define RBA_REG_PSI5_CRCISET2_CRCI26_POS                                   RBA_REG_PSI5_UL(26)
#define RBA_REG_PSI5_CRCISET2_CRCI26_LEN                                   RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCISET2_CRCI27 (w) */
#define RBA_REG_PSI5_CRCISET2_CRCI27_POS                                   RBA_REG_PSI5_UL(27)
#define RBA_REG_PSI5_CRCISET2_CRCI27_LEN                                   RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCISET2_CRCI28 (w) */
#define RBA_REG_PSI5_CRCISET2_CRCI28_POS                                   RBA_REG_PSI5_UL(28)
#define RBA_REG_PSI5_CRCISET2_CRCI28_LEN                                   RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCISET2_CRCI29 (w) */
#define RBA_REG_PSI5_CRCISET2_CRCI29_POS                                   RBA_REG_PSI5_UL(29)
#define RBA_REG_PSI5_CRCISET2_CRCI29_LEN                                   RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCISET2_CRCI30 (w) */
#define RBA_REG_PSI5_CRCISET2_CRCI30_POS                                   RBA_REG_PSI5_UL(30)
#define RBA_REG_PSI5_CRCISET2_CRCI30_LEN                                   RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCISET2_CRCI31 (w) */
#define RBA_REG_PSI5_CRCISET2_CRCI31_POS                                   RBA_REG_PSI5_UL(31)
#define RBA_REG_PSI5_CRCISET2_CRCI31_LEN                                   RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDISET0_RDI0 (w) */
#define RBA_REG_PSI5_RDISET0_RDI0_POS                                      RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_RDISET0_RDI0_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDISET0_RDI1 (w) */
#define RBA_REG_PSI5_RDISET0_RDI1_POS                                      RBA_REG_PSI5_UL(1)
#define RBA_REG_PSI5_RDISET0_RDI1_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDISET0_RDI2 (w) */
#define RBA_REG_PSI5_RDISET0_RDI2_POS                                      RBA_REG_PSI5_UL(2)
#define RBA_REG_PSI5_RDISET0_RDI2_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDISET0_RDI3 (w) */
#define RBA_REG_PSI5_RDISET0_RDI3_POS                                      RBA_REG_PSI5_UL(3)
#define RBA_REG_PSI5_RDISET0_RDI3_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDISET0_RDI4 (w) */
#define RBA_REG_PSI5_RDISET0_RDI4_POS                                      RBA_REG_PSI5_UL(4)
#define RBA_REG_PSI5_RDISET0_RDI4_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDISET0_RDI5 (w) */
#define RBA_REG_PSI5_RDISET0_RDI5_POS                                      RBA_REG_PSI5_UL(5)
#define RBA_REG_PSI5_RDISET0_RDI5_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDISET0_RDI6 (w) */
#define RBA_REG_PSI5_RDISET0_RDI6_POS                                      RBA_REG_PSI5_UL(6)
#define RBA_REG_PSI5_RDISET0_RDI6_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDISET0_RDI7 (w) */
#define RBA_REG_PSI5_RDISET0_RDI7_POS                                      RBA_REG_PSI5_UL(7)
#define RBA_REG_PSI5_RDISET0_RDI7_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDISET0_RDI8 (w) */
#define RBA_REG_PSI5_RDISET0_RDI8_POS                                      RBA_REG_PSI5_UL(8)
#define RBA_REG_PSI5_RDISET0_RDI8_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDISET0_RDI9 (w) */
#define RBA_REG_PSI5_RDISET0_RDI9_POS                                      RBA_REG_PSI5_UL(9)
#define RBA_REG_PSI5_RDISET0_RDI9_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDISET0_RDI10 (w) */
#define RBA_REG_PSI5_RDISET0_RDI10_POS                                     RBA_REG_PSI5_UL(10)
#define RBA_REG_PSI5_RDISET0_RDI10_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDISET0_RDI11 (w) */
#define RBA_REG_PSI5_RDISET0_RDI11_POS                                     RBA_REG_PSI5_UL(11)
#define RBA_REG_PSI5_RDISET0_RDI11_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDISET0_RDI12 (w) */
#define RBA_REG_PSI5_RDISET0_RDI12_POS                                     RBA_REG_PSI5_UL(12)
#define RBA_REG_PSI5_RDISET0_RDI12_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDISET0_RDI13 (w) */
#define RBA_REG_PSI5_RDISET0_RDI13_POS                                     RBA_REG_PSI5_UL(13)
#define RBA_REG_PSI5_RDISET0_RDI13_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDISET0_RDI14 (w) */
#define RBA_REG_PSI5_RDISET0_RDI14_POS                                     RBA_REG_PSI5_UL(14)
#define RBA_REG_PSI5_RDISET0_RDI14_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDISET0_RDI15 (w) */
#define RBA_REG_PSI5_RDISET0_RDI15_POS                                     RBA_REG_PSI5_UL(15)
#define RBA_REG_PSI5_RDISET0_RDI15_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDISET0_RDI16 (w) */
#define RBA_REG_PSI5_RDISET0_RDI16_POS                                     RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_RDISET0_RDI16_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDISET0_RDI17 (w) */
#define RBA_REG_PSI5_RDISET0_RDI17_POS                                     RBA_REG_PSI5_UL(17)
#define RBA_REG_PSI5_RDISET0_RDI17_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDISET0_RDI18 (w) */
#define RBA_REG_PSI5_RDISET0_RDI18_POS                                     RBA_REG_PSI5_UL(18)
#define RBA_REG_PSI5_RDISET0_RDI18_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDISET0_RDI19 (w) */
#define RBA_REG_PSI5_RDISET0_RDI19_POS                                     RBA_REG_PSI5_UL(19)
#define RBA_REG_PSI5_RDISET0_RDI19_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDISET0_RDI20 (w) */
#define RBA_REG_PSI5_RDISET0_RDI20_POS                                     RBA_REG_PSI5_UL(20)
#define RBA_REG_PSI5_RDISET0_RDI20_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDISET0_RDI21 (w) */
#define RBA_REG_PSI5_RDISET0_RDI21_POS                                     RBA_REG_PSI5_UL(21)
#define RBA_REG_PSI5_RDISET0_RDI21_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDISET0_RDI22 (w) */
#define RBA_REG_PSI5_RDISET0_RDI22_POS                                     RBA_REG_PSI5_UL(22)
#define RBA_REG_PSI5_RDISET0_RDI22_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDISET0_RDI23 (w) */
#define RBA_REG_PSI5_RDISET0_RDI23_POS                                     RBA_REG_PSI5_UL(23)
#define RBA_REG_PSI5_RDISET0_RDI23_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDISET0_RDI24 (w) */
#define RBA_REG_PSI5_RDISET0_RDI24_POS                                     RBA_REG_PSI5_UL(24)
#define RBA_REG_PSI5_RDISET0_RDI24_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDISET0_RDI25 (w) */
#define RBA_REG_PSI5_RDISET0_RDI25_POS                                     RBA_REG_PSI5_UL(25)
#define RBA_REG_PSI5_RDISET0_RDI25_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDISET0_RDI26 (w) */
#define RBA_REG_PSI5_RDISET0_RDI26_POS                                     RBA_REG_PSI5_UL(26)
#define RBA_REG_PSI5_RDISET0_RDI26_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDISET0_RDI27 (w) */
#define RBA_REG_PSI5_RDISET0_RDI27_POS                                     RBA_REG_PSI5_UL(27)
#define RBA_REG_PSI5_RDISET0_RDI27_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDISET0_RDI28 (w) */
#define RBA_REG_PSI5_RDISET0_RDI28_POS                                     RBA_REG_PSI5_UL(28)
#define RBA_REG_PSI5_RDISET0_RDI28_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDISET0_RDI29 (w) */
#define RBA_REG_PSI5_RDISET0_RDI29_POS                                     RBA_REG_PSI5_UL(29)
#define RBA_REG_PSI5_RDISET0_RDI29_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDISET0_RDI30 (w) */
#define RBA_REG_PSI5_RDISET0_RDI30_POS                                     RBA_REG_PSI5_UL(30)
#define RBA_REG_PSI5_RDISET0_RDI30_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDISET0_RDI31 (w) */
#define RBA_REG_PSI5_RDISET0_RDI31_POS                                     RBA_REG_PSI5_UL(31)
#define RBA_REG_PSI5_RDISET0_RDI31_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDISET1_RDI0 (w) */
#define RBA_REG_PSI5_RDISET1_RDI0_POS                                      RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_RDISET1_RDI0_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDISET1_RDI1 (w) */
#define RBA_REG_PSI5_RDISET1_RDI1_POS                                      RBA_REG_PSI5_UL(1)
#define RBA_REG_PSI5_RDISET1_RDI1_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDISET1_RDI2 (w) */
#define RBA_REG_PSI5_RDISET1_RDI2_POS                                      RBA_REG_PSI5_UL(2)
#define RBA_REG_PSI5_RDISET1_RDI2_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDISET1_RDI3 (w) */
#define RBA_REG_PSI5_RDISET1_RDI3_POS                                      RBA_REG_PSI5_UL(3)
#define RBA_REG_PSI5_RDISET1_RDI3_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDISET1_RDI4 (w) */
#define RBA_REG_PSI5_RDISET1_RDI4_POS                                      RBA_REG_PSI5_UL(4)
#define RBA_REG_PSI5_RDISET1_RDI4_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDISET1_RDI5 (w) */
#define RBA_REG_PSI5_RDISET1_RDI5_POS                                      RBA_REG_PSI5_UL(5)
#define RBA_REG_PSI5_RDISET1_RDI5_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDISET1_RDI6 (w) */
#define RBA_REG_PSI5_RDISET1_RDI6_POS                                      RBA_REG_PSI5_UL(6)
#define RBA_REG_PSI5_RDISET1_RDI6_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDISET1_RDI7 (w) */
#define RBA_REG_PSI5_RDISET1_RDI7_POS                                      RBA_REG_PSI5_UL(7)
#define RBA_REG_PSI5_RDISET1_RDI7_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDISET1_RDI8 (w) */
#define RBA_REG_PSI5_RDISET1_RDI8_POS                                      RBA_REG_PSI5_UL(8)
#define RBA_REG_PSI5_RDISET1_RDI8_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDISET1_RDI9 (w) */
#define RBA_REG_PSI5_RDISET1_RDI9_POS                                      RBA_REG_PSI5_UL(9)
#define RBA_REG_PSI5_RDISET1_RDI9_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDISET1_RDI10 (w) */
#define RBA_REG_PSI5_RDISET1_RDI10_POS                                     RBA_REG_PSI5_UL(10)
#define RBA_REG_PSI5_RDISET1_RDI10_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDISET1_RDI11 (w) */
#define RBA_REG_PSI5_RDISET1_RDI11_POS                                     RBA_REG_PSI5_UL(11)
#define RBA_REG_PSI5_RDISET1_RDI11_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDISET1_RDI12 (w) */
#define RBA_REG_PSI5_RDISET1_RDI12_POS                                     RBA_REG_PSI5_UL(12)
#define RBA_REG_PSI5_RDISET1_RDI12_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDISET1_RDI13 (w) */
#define RBA_REG_PSI5_RDISET1_RDI13_POS                                     RBA_REG_PSI5_UL(13)
#define RBA_REG_PSI5_RDISET1_RDI13_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDISET1_RDI14 (w) */
#define RBA_REG_PSI5_RDISET1_RDI14_POS                                     RBA_REG_PSI5_UL(14)
#define RBA_REG_PSI5_RDISET1_RDI14_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDISET1_RDI15 (w) */
#define RBA_REG_PSI5_RDISET1_RDI15_POS                                     RBA_REG_PSI5_UL(15)
#define RBA_REG_PSI5_RDISET1_RDI15_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDISET1_RDI16 (w) */
#define RBA_REG_PSI5_RDISET1_RDI16_POS                                     RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_RDISET1_RDI16_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDISET1_RDI17 (w) */
#define RBA_REG_PSI5_RDISET1_RDI17_POS                                     RBA_REG_PSI5_UL(17)
#define RBA_REG_PSI5_RDISET1_RDI17_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDISET1_RDI18 (w) */
#define RBA_REG_PSI5_RDISET1_RDI18_POS                                     RBA_REG_PSI5_UL(18)
#define RBA_REG_PSI5_RDISET1_RDI18_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDISET1_RDI19 (w) */
#define RBA_REG_PSI5_RDISET1_RDI19_POS                                     RBA_REG_PSI5_UL(19)
#define RBA_REG_PSI5_RDISET1_RDI19_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDISET1_RDI20 (w) */
#define RBA_REG_PSI5_RDISET1_RDI20_POS                                     RBA_REG_PSI5_UL(20)
#define RBA_REG_PSI5_RDISET1_RDI20_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDISET1_RDI21 (w) */
#define RBA_REG_PSI5_RDISET1_RDI21_POS                                     RBA_REG_PSI5_UL(21)
#define RBA_REG_PSI5_RDISET1_RDI21_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDISET1_RDI22 (w) */
#define RBA_REG_PSI5_RDISET1_RDI22_POS                                     RBA_REG_PSI5_UL(22)
#define RBA_REG_PSI5_RDISET1_RDI22_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDISET1_RDI23 (w) */
#define RBA_REG_PSI5_RDISET1_RDI23_POS                                     RBA_REG_PSI5_UL(23)
#define RBA_REG_PSI5_RDISET1_RDI23_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDISET1_RDI24 (w) */
#define RBA_REG_PSI5_RDISET1_RDI24_POS                                     RBA_REG_PSI5_UL(24)
#define RBA_REG_PSI5_RDISET1_RDI24_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDISET1_RDI25 (w) */
#define RBA_REG_PSI5_RDISET1_RDI25_POS                                     RBA_REG_PSI5_UL(25)
#define RBA_REG_PSI5_RDISET1_RDI25_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDISET1_RDI26 (w) */
#define RBA_REG_PSI5_RDISET1_RDI26_POS                                     RBA_REG_PSI5_UL(26)
#define RBA_REG_PSI5_RDISET1_RDI26_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDISET1_RDI27 (w) */
#define RBA_REG_PSI5_RDISET1_RDI27_POS                                     RBA_REG_PSI5_UL(27)
#define RBA_REG_PSI5_RDISET1_RDI27_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDISET1_RDI28 (w) */
#define RBA_REG_PSI5_RDISET1_RDI28_POS                                     RBA_REG_PSI5_UL(28)
#define RBA_REG_PSI5_RDISET1_RDI28_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDISET1_RDI29 (w) */
#define RBA_REG_PSI5_RDISET1_RDI29_POS                                     RBA_REG_PSI5_UL(29)
#define RBA_REG_PSI5_RDISET1_RDI29_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDISET1_RDI30 (w) */
#define RBA_REG_PSI5_RDISET1_RDI30_POS                                     RBA_REG_PSI5_UL(30)
#define RBA_REG_PSI5_RDISET1_RDI30_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDISET1_RDI31 (w) */
#define RBA_REG_PSI5_RDISET1_RDI31_POS                                     RBA_REG_PSI5_UL(31)
#define RBA_REG_PSI5_RDISET1_RDI31_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDISET2_RDI0 (w) */
#define RBA_REG_PSI5_RDISET2_RDI0_POS                                      RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_RDISET2_RDI0_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDISET2_RDI1 (w) */
#define RBA_REG_PSI5_RDISET2_RDI1_POS                                      RBA_REG_PSI5_UL(1)
#define RBA_REG_PSI5_RDISET2_RDI1_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDISET2_RDI2 (w) */
#define RBA_REG_PSI5_RDISET2_RDI2_POS                                      RBA_REG_PSI5_UL(2)
#define RBA_REG_PSI5_RDISET2_RDI2_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDISET2_RDI3 (w) */
#define RBA_REG_PSI5_RDISET2_RDI3_POS                                      RBA_REG_PSI5_UL(3)
#define RBA_REG_PSI5_RDISET2_RDI3_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDISET2_RDI4 (w) */
#define RBA_REG_PSI5_RDISET2_RDI4_POS                                      RBA_REG_PSI5_UL(4)
#define RBA_REG_PSI5_RDISET2_RDI4_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDISET2_RDI5 (w) */
#define RBA_REG_PSI5_RDISET2_RDI5_POS                                      RBA_REG_PSI5_UL(5)
#define RBA_REG_PSI5_RDISET2_RDI5_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDISET2_RDI6 (w) */
#define RBA_REG_PSI5_RDISET2_RDI6_POS                                      RBA_REG_PSI5_UL(6)
#define RBA_REG_PSI5_RDISET2_RDI6_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDISET2_RDI7 (w) */
#define RBA_REG_PSI5_RDISET2_RDI7_POS                                      RBA_REG_PSI5_UL(7)
#define RBA_REG_PSI5_RDISET2_RDI7_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDISET2_RDI8 (w) */
#define RBA_REG_PSI5_RDISET2_RDI8_POS                                      RBA_REG_PSI5_UL(8)
#define RBA_REG_PSI5_RDISET2_RDI8_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDISET2_RDI9 (w) */
#define RBA_REG_PSI5_RDISET2_RDI9_POS                                      RBA_REG_PSI5_UL(9)
#define RBA_REG_PSI5_RDISET2_RDI9_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDISET2_RDI10 (w) */
#define RBA_REG_PSI5_RDISET2_RDI10_POS                                     RBA_REG_PSI5_UL(10)
#define RBA_REG_PSI5_RDISET2_RDI10_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDISET2_RDI11 (w) */
#define RBA_REG_PSI5_RDISET2_RDI11_POS                                     RBA_REG_PSI5_UL(11)
#define RBA_REG_PSI5_RDISET2_RDI11_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDISET2_RDI12 (w) */
#define RBA_REG_PSI5_RDISET2_RDI12_POS                                     RBA_REG_PSI5_UL(12)
#define RBA_REG_PSI5_RDISET2_RDI12_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDISET2_RDI13 (w) */
#define RBA_REG_PSI5_RDISET2_RDI13_POS                                     RBA_REG_PSI5_UL(13)
#define RBA_REG_PSI5_RDISET2_RDI13_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDISET2_RDI14 (w) */
#define RBA_REG_PSI5_RDISET2_RDI14_POS                                     RBA_REG_PSI5_UL(14)
#define RBA_REG_PSI5_RDISET2_RDI14_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDISET2_RDI15 (w) */
#define RBA_REG_PSI5_RDISET2_RDI15_POS                                     RBA_REG_PSI5_UL(15)
#define RBA_REG_PSI5_RDISET2_RDI15_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDISET2_RDI16 (w) */
#define RBA_REG_PSI5_RDISET2_RDI16_POS                                     RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_RDISET2_RDI16_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDISET2_RDI17 (w) */
#define RBA_REG_PSI5_RDISET2_RDI17_POS                                     RBA_REG_PSI5_UL(17)
#define RBA_REG_PSI5_RDISET2_RDI17_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDISET2_RDI18 (w) */
#define RBA_REG_PSI5_RDISET2_RDI18_POS                                     RBA_REG_PSI5_UL(18)
#define RBA_REG_PSI5_RDISET2_RDI18_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDISET2_RDI19 (w) */
#define RBA_REG_PSI5_RDISET2_RDI19_POS                                     RBA_REG_PSI5_UL(19)
#define RBA_REG_PSI5_RDISET2_RDI19_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDISET2_RDI20 (w) */
#define RBA_REG_PSI5_RDISET2_RDI20_POS                                     RBA_REG_PSI5_UL(20)
#define RBA_REG_PSI5_RDISET2_RDI20_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDISET2_RDI21 (w) */
#define RBA_REG_PSI5_RDISET2_RDI21_POS                                     RBA_REG_PSI5_UL(21)
#define RBA_REG_PSI5_RDISET2_RDI21_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDISET2_RDI22 (w) */
#define RBA_REG_PSI5_RDISET2_RDI22_POS                                     RBA_REG_PSI5_UL(22)
#define RBA_REG_PSI5_RDISET2_RDI22_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDISET2_RDI23 (w) */
#define RBA_REG_PSI5_RDISET2_RDI23_POS                                     RBA_REG_PSI5_UL(23)
#define RBA_REG_PSI5_RDISET2_RDI23_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDISET2_RDI24 (w) */
#define RBA_REG_PSI5_RDISET2_RDI24_POS                                     RBA_REG_PSI5_UL(24)
#define RBA_REG_PSI5_RDISET2_RDI24_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDISET2_RDI25 (w) */
#define RBA_REG_PSI5_RDISET2_RDI25_POS                                     RBA_REG_PSI5_UL(25)
#define RBA_REG_PSI5_RDISET2_RDI25_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDISET2_RDI26 (w) */
#define RBA_REG_PSI5_RDISET2_RDI26_POS                                     RBA_REG_PSI5_UL(26)
#define RBA_REG_PSI5_RDISET2_RDI26_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDISET2_RDI27 (w) */
#define RBA_REG_PSI5_RDISET2_RDI27_POS                                     RBA_REG_PSI5_UL(27)
#define RBA_REG_PSI5_RDISET2_RDI27_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDISET2_RDI28 (w) */
#define RBA_REG_PSI5_RDISET2_RDI28_POS                                     RBA_REG_PSI5_UL(28)
#define RBA_REG_PSI5_RDISET2_RDI28_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDISET2_RDI29 (w) */
#define RBA_REG_PSI5_RDISET2_RDI29_POS                                     RBA_REG_PSI5_UL(29)
#define RBA_REG_PSI5_RDISET2_RDI29_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDISET2_RDI30 (w) */
#define RBA_REG_PSI5_RDISET2_RDI30_POS                                     RBA_REG_PSI5_UL(30)
#define RBA_REG_PSI5_RDISET2_RDI30_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDISET2_RDI31 (w) */
#define RBA_REG_PSI5_RDISET2_RDI31_POS                                     RBA_REG_PSI5_UL(31)
#define RBA_REG_PSI5_RDISET2_RDI31_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFISET0_NFI0 (w) */
#define RBA_REG_PSI5_NFISET0_NFI0_POS                                      RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_NFISET0_NFI0_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFISET0_NFI1 (w) */
#define RBA_REG_PSI5_NFISET0_NFI1_POS                                      RBA_REG_PSI5_UL(1)
#define RBA_REG_PSI5_NFISET0_NFI1_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFISET0_NFI2 (w) */
#define RBA_REG_PSI5_NFISET0_NFI2_POS                                      RBA_REG_PSI5_UL(2)
#define RBA_REG_PSI5_NFISET0_NFI2_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFISET0_NFI3 (w) */
#define RBA_REG_PSI5_NFISET0_NFI3_POS                                      RBA_REG_PSI5_UL(3)
#define RBA_REG_PSI5_NFISET0_NFI3_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFISET0_NFI4 (w) */
#define RBA_REG_PSI5_NFISET0_NFI4_POS                                      RBA_REG_PSI5_UL(4)
#define RBA_REG_PSI5_NFISET0_NFI4_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFISET0_NFI5 (w) */
#define RBA_REG_PSI5_NFISET0_NFI5_POS                                      RBA_REG_PSI5_UL(5)
#define RBA_REG_PSI5_NFISET0_NFI5_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFISET0_NFI6 (w) */
#define RBA_REG_PSI5_NFISET0_NFI6_POS                                      RBA_REG_PSI5_UL(6)
#define RBA_REG_PSI5_NFISET0_NFI6_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFISET0_NFI7 (w) */
#define RBA_REG_PSI5_NFISET0_NFI7_POS                                      RBA_REG_PSI5_UL(7)
#define RBA_REG_PSI5_NFISET0_NFI7_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFISET0_NFI8 (w) */
#define RBA_REG_PSI5_NFISET0_NFI8_POS                                      RBA_REG_PSI5_UL(8)
#define RBA_REG_PSI5_NFISET0_NFI8_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFISET0_NFI9 (w) */
#define RBA_REG_PSI5_NFISET0_NFI9_POS                                      RBA_REG_PSI5_UL(9)
#define RBA_REG_PSI5_NFISET0_NFI9_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFISET0_NFI10 (w) */
#define RBA_REG_PSI5_NFISET0_NFI10_POS                                     RBA_REG_PSI5_UL(10)
#define RBA_REG_PSI5_NFISET0_NFI10_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFISET0_NFI11 (w) */
#define RBA_REG_PSI5_NFISET0_NFI11_POS                                     RBA_REG_PSI5_UL(11)
#define RBA_REG_PSI5_NFISET0_NFI11_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFISET0_NFI12 (w) */
#define RBA_REG_PSI5_NFISET0_NFI12_POS                                     RBA_REG_PSI5_UL(12)
#define RBA_REG_PSI5_NFISET0_NFI12_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFISET0_NFI13 (w) */
#define RBA_REG_PSI5_NFISET0_NFI13_POS                                     RBA_REG_PSI5_UL(13)
#define RBA_REG_PSI5_NFISET0_NFI13_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFISET0_NFI14 (w) */
#define RBA_REG_PSI5_NFISET0_NFI14_POS                                     RBA_REG_PSI5_UL(14)
#define RBA_REG_PSI5_NFISET0_NFI14_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFISET0_NFI15 (w) */
#define RBA_REG_PSI5_NFISET0_NFI15_POS                                     RBA_REG_PSI5_UL(15)
#define RBA_REG_PSI5_NFISET0_NFI15_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFISET0_NFI16 (w) */
#define RBA_REG_PSI5_NFISET0_NFI16_POS                                     RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_NFISET0_NFI16_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFISET0_NFI17 (w) */
#define RBA_REG_PSI5_NFISET0_NFI17_POS                                     RBA_REG_PSI5_UL(17)
#define RBA_REG_PSI5_NFISET0_NFI17_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFISET0_NFI18 (w) */
#define RBA_REG_PSI5_NFISET0_NFI18_POS                                     RBA_REG_PSI5_UL(18)
#define RBA_REG_PSI5_NFISET0_NFI18_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFISET0_NFI19 (w) */
#define RBA_REG_PSI5_NFISET0_NFI19_POS                                     RBA_REG_PSI5_UL(19)
#define RBA_REG_PSI5_NFISET0_NFI19_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFISET0_NFI20 (w) */
#define RBA_REG_PSI5_NFISET0_NFI20_POS                                     RBA_REG_PSI5_UL(20)
#define RBA_REG_PSI5_NFISET0_NFI20_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFISET0_NFI21 (w) */
#define RBA_REG_PSI5_NFISET0_NFI21_POS                                     RBA_REG_PSI5_UL(21)
#define RBA_REG_PSI5_NFISET0_NFI21_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFISET0_NFI22 (w) */
#define RBA_REG_PSI5_NFISET0_NFI22_POS                                     RBA_REG_PSI5_UL(22)
#define RBA_REG_PSI5_NFISET0_NFI22_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFISET0_NFI23 (w) */
#define RBA_REG_PSI5_NFISET0_NFI23_POS                                     RBA_REG_PSI5_UL(23)
#define RBA_REG_PSI5_NFISET0_NFI23_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFISET0_NFI24 (w) */
#define RBA_REG_PSI5_NFISET0_NFI24_POS                                     RBA_REG_PSI5_UL(24)
#define RBA_REG_PSI5_NFISET0_NFI24_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFISET0_NFI25 (w) */
#define RBA_REG_PSI5_NFISET0_NFI25_POS                                     RBA_REG_PSI5_UL(25)
#define RBA_REG_PSI5_NFISET0_NFI25_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFISET0_NFI26 (w) */
#define RBA_REG_PSI5_NFISET0_NFI26_POS                                     RBA_REG_PSI5_UL(26)
#define RBA_REG_PSI5_NFISET0_NFI26_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFISET0_NFI27 (w) */
#define RBA_REG_PSI5_NFISET0_NFI27_POS                                     RBA_REG_PSI5_UL(27)
#define RBA_REG_PSI5_NFISET0_NFI27_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFISET0_NFI28 (w) */
#define RBA_REG_PSI5_NFISET0_NFI28_POS                                     RBA_REG_PSI5_UL(28)
#define RBA_REG_PSI5_NFISET0_NFI28_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFISET0_NFI29 (w) */
#define RBA_REG_PSI5_NFISET0_NFI29_POS                                     RBA_REG_PSI5_UL(29)
#define RBA_REG_PSI5_NFISET0_NFI29_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFISET0_NFI30 (w) */
#define RBA_REG_PSI5_NFISET0_NFI30_POS                                     RBA_REG_PSI5_UL(30)
#define RBA_REG_PSI5_NFISET0_NFI30_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFISET0_NFI31 (w) */
#define RBA_REG_PSI5_NFISET0_NFI31_POS                                     RBA_REG_PSI5_UL(31)
#define RBA_REG_PSI5_NFISET0_NFI31_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFISET1_NFI0 (w) */
#define RBA_REG_PSI5_NFISET1_NFI0_POS                                      RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_NFISET1_NFI0_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFISET1_NFI1 (w) */
#define RBA_REG_PSI5_NFISET1_NFI1_POS                                      RBA_REG_PSI5_UL(1)
#define RBA_REG_PSI5_NFISET1_NFI1_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFISET1_NFI2 (w) */
#define RBA_REG_PSI5_NFISET1_NFI2_POS                                      RBA_REG_PSI5_UL(2)
#define RBA_REG_PSI5_NFISET1_NFI2_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFISET1_NFI3 (w) */
#define RBA_REG_PSI5_NFISET1_NFI3_POS                                      RBA_REG_PSI5_UL(3)
#define RBA_REG_PSI5_NFISET1_NFI3_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFISET1_NFI4 (w) */
#define RBA_REG_PSI5_NFISET1_NFI4_POS                                      RBA_REG_PSI5_UL(4)
#define RBA_REG_PSI5_NFISET1_NFI4_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFISET1_NFI5 (w) */
#define RBA_REG_PSI5_NFISET1_NFI5_POS                                      RBA_REG_PSI5_UL(5)
#define RBA_REG_PSI5_NFISET1_NFI5_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFISET1_NFI6 (w) */
#define RBA_REG_PSI5_NFISET1_NFI6_POS                                      RBA_REG_PSI5_UL(6)
#define RBA_REG_PSI5_NFISET1_NFI6_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFISET1_NFI7 (w) */
#define RBA_REG_PSI5_NFISET1_NFI7_POS                                      RBA_REG_PSI5_UL(7)
#define RBA_REG_PSI5_NFISET1_NFI7_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFISET1_NFI8 (w) */
#define RBA_REG_PSI5_NFISET1_NFI8_POS                                      RBA_REG_PSI5_UL(8)
#define RBA_REG_PSI5_NFISET1_NFI8_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFISET1_NFI9 (w) */
#define RBA_REG_PSI5_NFISET1_NFI9_POS                                      RBA_REG_PSI5_UL(9)
#define RBA_REG_PSI5_NFISET1_NFI9_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFISET1_NFI10 (w) */
#define RBA_REG_PSI5_NFISET1_NFI10_POS                                     RBA_REG_PSI5_UL(10)
#define RBA_REG_PSI5_NFISET1_NFI10_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFISET1_NFI11 (w) */
#define RBA_REG_PSI5_NFISET1_NFI11_POS                                     RBA_REG_PSI5_UL(11)
#define RBA_REG_PSI5_NFISET1_NFI11_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFISET1_NFI12 (w) */
#define RBA_REG_PSI5_NFISET1_NFI12_POS                                     RBA_REG_PSI5_UL(12)
#define RBA_REG_PSI5_NFISET1_NFI12_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFISET1_NFI13 (w) */
#define RBA_REG_PSI5_NFISET1_NFI13_POS                                     RBA_REG_PSI5_UL(13)
#define RBA_REG_PSI5_NFISET1_NFI13_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFISET1_NFI14 (w) */
#define RBA_REG_PSI5_NFISET1_NFI14_POS                                     RBA_REG_PSI5_UL(14)
#define RBA_REG_PSI5_NFISET1_NFI14_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFISET1_NFI15 (w) */
#define RBA_REG_PSI5_NFISET1_NFI15_POS                                     RBA_REG_PSI5_UL(15)
#define RBA_REG_PSI5_NFISET1_NFI15_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFISET1_NFI16 (w) */
#define RBA_REG_PSI5_NFISET1_NFI16_POS                                     RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_NFISET1_NFI16_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFISET1_NFI17 (w) */
#define RBA_REG_PSI5_NFISET1_NFI17_POS                                     RBA_REG_PSI5_UL(17)
#define RBA_REG_PSI5_NFISET1_NFI17_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFISET1_NFI18 (w) */
#define RBA_REG_PSI5_NFISET1_NFI18_POS                                     RBA_REG_PSI5_UL(18)
#define RBA_REG_PSI5_NFISET1_NFI18_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFISET1_NFI19 (w) */
#define RBA_REG_PSI5_NFISET1_NFI19_POS                                     RBA_REG_PSI5_UL(19)
#define RBA_REG_PSI5_NFISET1_NFI19_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFISET1_NFI20 (w) */
#define RBA_REG_PSI5_NFISET1_NFI20_POS                                     RBA_REG_PSI5_UL(20)
#define RBA_REG_PSI5_NFISET1_NFI20_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFISET1_NFI21 (w) */
#define RBA_REG_PSI5_NFISET1_NFI21_POS                                     RBA_REG_PSI5_UL(21)
#define RBA_REG_PSI5_NFISET1_NFI21_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFISET1_NFI22 (w) */
#define RBA_REG_PSI5_NFISET1_NFI22_POS                                     RBA_REG_PSI5_UL(22)
#define RBA_REG_PSI5_NFISET1_NFI22_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFISET1_NFI23 (w) */
#define RBA_REG_PSI5_NFISET1_NFI23_POS                                     RBA_REG_PSI5_UL(23)
#define RBA_REG_PSI5_NFISET1_NFI23_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFISET1_NFI24 (w) */
#define RBA_REG_PSI5_NFISET1_NFI24_POS                                     RBA_REG_PSI5_UL(24)
#define RBA_REG_PSI5_NFISET1_NFI24_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFISET1_NFI25 (w) */
#define RBA_REG_PSI5_NFISET1_NFI25_POS                                     RBA_REG_PSI5_UL(25)
#define RBA_REG_PSI5_NFISET1_NFI25_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFISET1_NFI26 (w) */
#define RBA_REG_PSI5_NFISET1_NFI26_POS                                     RBA_REG_PSI5_UL(26)
#define RBA_REG_PSI5_NFISET1_NFI26_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFISET1_NFI27 (w) */
#define RBA_REG_PSI5_NFISET1_NFI27_POS                                     RBA_REG_PSI5_UL(27)
#define RBA_REG_PSI5_NFISET1_NFI27_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFISET1_NFI28 (w) */
#define RBA_REG_PSI5_NFISET1_NFI28_POS                                     RBA_REG_PSI5_UL(28)
#define RBA_REG_PSI5_NFISET1_NFI28_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFISET1_NFI29 (w) */
#define RBA_REG_PSI5_NFISET1_NFI29_POS                                     RBA_REG_PSI5_UL(29)
#define RBA_REG_PSI5_NFISET1_NFI29_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFISET1_NFI30 (w) */
#define RBA_REG_PSI5_NFISET1_NFI30_POS                                     RBA_REG_PSI5_UL(30)
#define RBA_REG_PSI5_NFISET1_NFI30_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFISET1_NFI31 (w) */
#define RBA_REG_PSI5_NFISET1_NFI31_POS                                     RBA_REG_PSI5_UL(31)
#define RBA_REG_PSI5_NFISET1_NFI31_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFISET2_NFI0 (w) */
#define RBA_REG_PSI5_NFISET2_NFI0_POS                                      RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_NFISET2_NFI0_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFISET2_NFI1 (w) */
#define RBA_REG_PSI5_NFISET2_NFI1_POS                                      RBA_REG_PSI5_UL(1)
#define RBA_REG_PSI5_NFISET2_NFI1_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFISET2_NFI2 (w) */
#define RBA_REG_PSI5_NFISET2_NFI2_POS                                      RBA_REG_PSI5_UL(2)
#define RBA_REG_PSI5_NFISET2_NFI2_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFISET2_NFI3 (w) */
#define RBA_REG_PSI5_NFISET2_NFI3_POS                                      RBA_REG_PSI5_UL(3)
#define RBA_REG_PSI5_NFISET2_NFI3_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFISET2_NFI4 (w) */
#define RBA_REG_PSI5_NFISET2_NFI4_POS                                      RBA_REG_PSI5_UL(4)
#define RBA_REG_PSI5_NFISET2_NFI4_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFISET2_NFI5 (w) */
#define RBA_REG_PSI5_NFISET2_NFI5_POS                                      RBA_REG_PSI5_UL(5)
#define RBA_REG_PSI5_NFISET2_NFI5_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFISET2_NFI6 (w) */
#define RBA_REG_PSI5_NFISET2_NFI6_POS                                      RBA_REG_PSI5_UL(6)
#define RBA_REG_PSI5_NFISET2_NFI6_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFISET2_NFI7 (w) */
#define RBA_REG_PSI5_NFISET2_NFI7_POS                                      RBA_REG_PSI5_UL(7)
#define RBA_REG_PSI5_NFISET2_NFI7_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFISET2_NFI8 (w) */
#define RBA_REG_PSI5_NFISET2_NFI8_POS                                      RBA_REG_PSI5_UL(8)
#define RBA_REG_PSI5_NFISET2_NFI8_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFISET2_NFI9 (w) */
#define RBA_REG_PSI5_NFISET2_NFI9_POS                                      RBA_REG_PSI5_UL(9)
#define RBA_REG_PSI5_NFISET2_NFI9_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFISET2_NFI10 (w) */
#define RBA_REG_PSI5_NFISET2_NFI10_POS                                     RBA_REG_PSI5_UL(10)
#define RBA_REG_PSI5_NFISET2_NFI10_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFISET2_NFI11 (w) */
#define RBA_REG_PSI5_NFISET2_NFI11_POS                                     RBA_REG_PSI5_UL(11)
#define RBA_REG_PSI5_NFISET2_NFI11_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFISET2_NFI12 (w) */
#define RBA_REG_PSI5_NFISET2_NFI12_POS                                     RBA_REG_PSI5_UL(12)
#define RBA_REG_PSI5_NFISET2_NFI12_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFISET2_NFI13 (w) */
#define RBA_REG_PSI5_NFISET2_NFI13_POS                                     RBA_REG_PSI5_UL(13)
#define RBA_REG_PSI5_NFISET2_NFI13_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFISET2_NFI14 (w) */
#define RBA_REG_PSI5_NFISET2_NFI14_POS                                     RBA_REG_PSI5_UL(14)
#define RBA_REG_PSI5_NFISET2_NFI14_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFISET2_NFI15 (w) */
#define RBA_REG_PSI5_NFISET2_NFI15_POS                                     RBA_REG_PSI5_UL(15)
#define RBA_REG_PSI5_NFISET2_NFI15_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFISET2_NFI16 (w) */
#define RBA_REG_PSI5_NFISET2_NFI16_POS                                     RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_NFISET2_NFI16_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFISET2_NFI17 (w) */
#define RBA_REG_PSI5_NFISET2_NFI17_POS                                     RBA_REG_PSI5_UL(17)
#define RBA_REG_PSI5_NFISET2_NFI17_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFISET2_NFI18 (w) */
#define RBA_REG_PSI5_NFISET2_NFI18_POS                                     RBA_REG_PSI5_UL(18)
#define RBA_REG_PSI5_NFISET2_NFI18_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFISET2_NFI19 (w) */
#define RBA_REG_PSI5_NFISET2_NFI19_POS                                     RBA_REG_PSI5_UL(19)
#define RBA_REG_PSI5_NFISET2_NFI19_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFISET2_NFI20 (w) */
#define RBA_REG_PSI5_NFISET2_NFI20_POS                                     RBA_REG_PSI5_UL(20)
#define RBA_REG_PSI5_NFISET2_NFI20_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFISET2_NFI21 (w) */
#define RBA_REG_PSI5_NFISET2_NFI21_POS                                     RBA_REG_PSI5_UL(21)
#define RBA_REG_PSI5_NFISET2_NFI21_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFISET2_NFI22 (w) */
#define RBA_REG_PSI5_NFISET2_NFI22_POS                                     RBA_REG_PSI5_UL(22)
#define RBA_REG_PSI5_NFISET2_NFI22_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFISET2_NFI23 (w) */
#define RBA_REG_PSI5_NFISET2_NFI23_POS                                     RBA_REG_PSI5_UL(23)
#define RBA_REG_PSI5_NFISET2_NFI23_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFISET2_NFI24 (w) */
#define RBA_REG_PSI5_NFISET2_NFI24_POS                                     RBA_REG_PSI5_UL(24)
#define RBA_REG_PSI5_NFISET2_NFI24_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFISET2_NFI25 (w) */
#define RBA_REG_PSI5_NFISET2_NFI25_POS                                     RBA_REG_PSI5_UL(25)
#define RBA_REG_PSI5_NFISET2_NFI25_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFISET2_NFI26 (w) */
#define RBA_REG_PSI5_NFISET2_NFI26_POS                                     RBA_REG_PSI5_UL(26)
#define RBA_REG_PSI5_NFISET2_NFI26_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFISET2_NFI27 (w) */
#define RBA_REG_PSI5_NFISET2_NFI27_POS                                     RBA_REG_PSI5_UL(27)
#define RBA_REG_PSI5_NFISET2_NFI27_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFISET2_NFI28 (w) */
#define RBA_REG_PSI5_NFISET2_NFI28_POS                                     RBA_REG_PSI5_UL(28)
#define RBA_REG_PSI5_NFISET2_NFI28_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFISET2_NFI29 (w) */
#define RBA_REG_PSI5_NFISET2_NFI29_POS                                     RBA_REG_PSI5_UL(29)
#define RBA_REG_PSI5_NFISET2_NFI29_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFISET2_NFI30 (w) */
#define RBA_REG_PSI5_NFISET2_NFI30_POS                                     RBA_REG_PSI5_UL(30)
#define RBA_REG_PSI5_NFISET2_NFI30_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFISET2_NFI31 (w) */
#define RBA_REG_PSI5_NFISET2_NFI31_POS                                     RBA_REG_PSI5_UL(31)
#define RBA_REG_PSI5_NFISET2_NFI31_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEISET0_MEI0 (w) */
#define RBA_REG_PSI5_MEISET0_MEI0_POS                                      RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_MEISET0_MEI0_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEISET0_MEI1 (w) */
#define RBA_REG_PSI5_MEISET0_MEI1_POS                                      RBA_REG_PSI5_UL(1)
#define RBA_REG_PSI5_MEISET0_MEI1_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEISET0_MEI2 (w) */
#define RBA_REG_PSI5_MEISET0_MEI2_POS                                      RBA_REG_PSI5_UL(2)
#define RBA_REG_PSI5_MEISET0_MEI2_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEISET0_MEI3 (w) */
#define RBA_REG_PSI5_MEISET0_MEI3_POS                                      RBA_REG_PSI5_UL(3)
#define RBA_REG_PSI5_MEISET0_MEI3_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEISET0_MEI4 (w) */
#define RBA_REG_PSI5_MEISET0_MEI4_POS                                      RBA_REG_PSI5_UL(4)
#define RBA_REG_PSI5_MEISET0_MEI4_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEISET0_MEI5 (w) */
#define RBA_REG_PSI5_MEISET0_MEI5_POS                                      RBA_REG_PSI5_UL(5)
#define RBA_REG_PSI5_MEISET0_MEI5_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEISET0_MEI6 (w) */
#define RBA_REG_PSI5_MEISET0_MEI6_POS                                      RBA_REG_PSI5_UL(6)
#define RBA_REG_PSI5_MEISET0_MEI6_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEISET0_MEI7 (w) */
#define RBA_REG_PSI5_MEISET0_MEI7_POS                                      RBA_REG_PSI5_UL(7)
#define RBA_REG_PSI5_MEISET0_MEI7_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEISET0_MEI8 (w) */
#define RBA_REG_PSI5_MEISET0_MEI8_POS                                      RBA_REG_PSI5_UL(8)
#define RBA_REG_PSI5_MEISET0_MEI8_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEISET0_MEI9 (w) */
#define RBA_REG_PSI5_MEISET0_MEI9_POS                                      RBA_REG_PSI5_UL(9)
#define RBA_REG_PSI5_MEISET0_MEI9_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEISET0_MEI10 (w) */
#define RBA_REG_PSI5_MEISET0_MEI10_POS                                     RBA_REG_PSI5_UL(10)
#define RBA_REG_PSI5_MEISET0_MEI10_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEISET0_MEI11 (w) */
#define RBA_REG_PSI5_MEISET0_MEI11_POS                                     RBA_REG_PSI5_UL(11)
#define RBA_REG_PSI5_MEISET0_MEI11_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEISET0_MEI12 (w) */
#define RBA_REG_PSI5_MEISET0_MEI12_POS                                     RBA_REG_PSI5_UL(12)
#define RBA_REG_PSI5_MEISET0_MEI12_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEISET0_MEI13 (w) */
#define RBA_REG_PSI5_MEISET0_MEI13_POS                                     RBA_REG_PSI5_UL(13)
#define RBA_REG_PSI5_MEISET0_MEI13_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEISET0_MEI14 (w) */
#define RBA_REG_PSI5_MEISET0_MEI14_POS                                     RBA_REG_PSI5_UL(14)
#define RBA_REG_PSI5_MEISET0_MEI14_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEISET0_MEI15 (w) */
#define RBA_REG_PSI5_MEISET0_MEI15_POS                                     RBA_REG_PSI5_UL(15)
#define RBA_REG_PSI5_MEISET0_MEI15_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEISET0_MEI16 (w) */
#define RBA_REG_PSI5_MEISET0_MEI16_POS                                     RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_MEISET0_MEI16_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEISET0_MEI17 (w) */
#define RBA_REG_PSI5_MEISET0_MEI17_POS                                     RBA_REG_PSI5_UL(17)
#define RBA_REG_PSI5_MEISET0_MEI17_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEISET0_MEI18 (w) */
#define RBA_REG_PSI5_MEISET0_MEI18_POS                                     RBA_REG_PSI5_UL(18)
#define RBA_REG_PSI5_MEISET0_MEI18_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEISET0_MEI19 (w) */
#define RBA_REG_PSI5_MEISET0_MEI19_POS                                     RBA_REG_PSI5_UL(19)
#define RBA_REG_PSI5_MEISET0_MEI19_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEISET0_MEI20 (w) */
#define RBA_REG_PSI5_MEISET0_MEI20_POS                                     RBA_REG_PSI5_UL(20)
#define RBA_REG_PSI5_MEISET0_MEI20_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEISET0_MEI21 (w) */
#define RBA_REG_PSI5_MEISET0_MEI21_POS                                     RBA_REG_PSI5_UL(21)
#define RBA_REG_PSI5_MEISET0_MEI21_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEISET0_MEI22 (w) */
#define RBA_REG_PSI5_MEISET0_MEI22_POS                                     RBA_REG_PSI5_UL(22)
#define RBA_REG_PSI5_MEISET0_MEI22_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEISET0_MEI23 (w) */
#define RBA_REG_PSI5_MEISET0_MEI23_POS                                     RBA_REG_PSI5_UL(23)
#define RBA_REG_PSI5_MEISET0_MEI23_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEISET0_MEI24 (w) */
#define RBA_REG_PSI5_MEISET0_MEI24_POS                                     RBA_REG_PSI5_UL(24)
#define RBA_REG_PSI5_MEISET0_MEI24_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEISET0_MEI25 (w) */
#define RBA_REG_PSI5_MEISET0_MEI25_POS                                     RBA_REG_PSI5_UL(25)
#define RBA_REG_PSI5_MEISET0_MEI25_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEISET0_MEI26 (w) */
#define RBA_REG_PSI5_MEISET0_MEI26_POS                                     RBA_REG_PSI5_UL(26)
#define RBA_REG_PSI5_MEISET0_MEI26_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEISET0_MEI27 (w) */
#define RBA_REG_PSI5_MEISET0_MEI27_POS                                     RBA_REG_PSI5_UL(27)
#define RBA_REG_PSI5_MEISET0_MEI27_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEISET0_MEI28 (w) */
#define RBA_REG_PSI5_MEISET0_MEI28_POS                                     RBA_REG_PSI5_UL(28)
#define RBA_REG_PSI5_MEISET0_MEI28_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEISET0_MEI29 (w) */
#define RBA_REG_PSI5_MEISET0_MEI29_POS                                     RBA_REG_PSI5_UL(29)
#define RBA_REG_PSI5_MEISET0_MEI29_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEISET0_MEI30 (w) */
#define RBA_REG_PSI5_MEISET0_MEI30_POS                                     RBA_REG_PSI5_UL(30)
#define RBA_REG_PSI5_MEISET0_MEI30_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEISET0_MEI31 (w) */
#define RBA_REG_PSI5_MEISET0_MEI31_POS                                     RBA_REG_PSI5_UL(31)
#define RBA_REG_PSI5_MEISET0_MEI31_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEISET1_MEI0 (w) */
#define RBA_REG_PSI5_MEISET1_MEI0_POS                                      RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_MEISET1_MEI0_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEISET1_MEI1 (w) */
#define RBA_REG_PSI5_MEISET1_MEI1_POS                                      RBA_REG_PSI5_UL(1)
#define RBA_REG_PSI5_MEISET1_MEI1_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEISET1_MEI2 (w) */
#define RBA_REG_PSI5_MEISET1_MEI2_POS                                      RBA_REG_PSI5_UL(2)
#define RBA_REG_PSI5_MEISET1_MEI2_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEISET1_MEI3 (w) */
#define RBA_REG_PSI5_MEISET1_MEI3_POS                                      RBA_REG_PSI5_UL(3)
#define RBA_REG_PSI5_MEISET1_MEI3_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEISET1_MEI4 (w) */
#define RBA_REG_PSI5_MEISET1_MEI4_POS                                      RBA_REG_PSI5_UL(4)
#define RBA_REG_PSI5_MEISET1_MEI4_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEISET1_MEI5 (w) */
#define RBA_REG_PSI5_MEISET1_MEI5_POS                                      RBA_REG_PSI5_UL(5)
#define RBA_REG_PSI5_MEISET1_MEI5_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEISET1_MEI6 (w) */
#define RBA_REG_PSI5_MEISET1_MEI6_POS                                      RBA_REG_PSI5_UL(6)
#define RBA_REG_PSI5_MEISET1_MEI6_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEISET1_MEI7 (w) */
#define RBA_REG_PSI5_MEISET1_MEI7_POS                                      RBA_REG_PSI5_UL(7)
#define RBA_REG_PSI5_MEISET1_MEI7_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEISET1_MEI8 (w) */
#define RBA_REG_PSI5_MEISET1_MEI8_POS                                      RBA_REG_PSI5_UL(8)
#define RBA_REG_PSI5_MEISET1_MEI8_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEISET1_MEI9 (w) */
#define RBA_REG_PSI5_MEISET1_MEI9_POS                                      RBA_REG_PSI5_UL(9)
#define RBA_REG_PSI5_MEISET1_MEI9_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEISET1_MEI10 (w) */
#define RBA_REG_PSI5_MEISET1_MEI10_POS                                     RBA_REG_PSI5_UL(10)
#define RBA_REG_PSI5_MEISET1_MEI10_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEISET1_MEI11 (w) */
#define RBA_REG_PSI5_MEISET1_MEI11_POS                                     RBA_REG_PSI5_UL(11)
#define RBA_REG_PSI5_MEISET1_MEI11_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEISET1_MEI12 (w) */
#define RBA_REG_PSI5_MEISET1_MEI12_POS                                     RBA_REG_PSI5_UL(12)
#define RBA_REG_PSI5_MEISET1_MEI12_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEISET1_MEI13 (w) */
#define RBA_REG_PSI5_MEISET1_MEI13_POS                                     RBA_REG_PSI5_UL(13)
#define RBA_REG_PSI5_MEISET1_MEI13_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEISET1_MEI14 (w) */
#define RBA_REG_PSI5_MEISET1_MEI14_POS                                     RBA_REG_PSI5_UL(14)
#define RBA_REG_PSI5_MEISET1_MEI14_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEISET1_MEI15 (w) */
#define RBA_REG_PSI5_MEISET1_MEI15_POS                                     RBA_REG_PSI5_UL(15)
#define RBA_REG_PSI5_MEISET1_MEI15_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEISET1_MEI16 (w) */
#define RBA_REG_PSI5_MEISET1_MEI16_POS                                     RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_MEISET1_MEI16_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEISET1_MEI17 (w) */
#define RBA_REG_PSI5_MEISET1_MEI17_POS                                     RBA_REG_PSI5_UL(17)
#define RBA_REG_PSI5_MEISET1_MEI17_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEISET1_MEI18 (w) */
#define RBA_REG_PSI5_MEISET1_MEI18_POS                                     RBA_REG_PSI5_UL(18)
#define RBA_REG_PSI5_MEISET1_MEI18_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEISET1_MEI19 (w) */
#define RBA_REG_PSI5_MEISET1_MEI19_POS                                     RBA_REG_PSI5_UL(19)
#define RBA_REG_PSI5_MEISET1_MEI19_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEISET1_MEI20 (w) */
#define RBA_REG_PSI5_MEISET1_MEI20_POS                                     RBA_REG_PSI5_UL(20)
#define RBA_REG_PSI5_MEISET1_MEI20_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEISET1_MEI21 (w) */
#define RBA_REG_PSI5_MEISET1_MEI21_POS                                     RBA_REG_PSI5_UL(21)
#define RBA_REG_PSI5_MEISET1_MEI21_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEISET1_MEI22 (w) */
#define RBA_REG_PSI5_MEISET1_MEI22_POS                                     RBA_REG_PSI5_UL(22)
#define RBA_REG_PSI5_MEISET1_MEI22_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEISET1_MEI23 (w) */
#define RBA_REG_PSI5_MEISET1_MEI23_POS                                     RBA_REG_PSI5_UL(23)
#define RBA_REG_PSI5_MEISET1_MEI23_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEISET1_MEI24 (w) */
#define RBA_REG_PSI5_MEISET1_MEI24_POS                                     RBA_REG_PSI5_UL(24)
#define RBA_REG_PSI5_MEISET1_MEI24_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEISET1_MEI25 (w) */
#define RBA_REG_PSI5_MEISET1_MEI25_POS                                     RBA_REG_PSI5_UL(25)
#define RBA_REG_PSI5_MEISET1_MEI25_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEISET1_MEI26 (w) */
#define RBA_REG_PSI5_MEISET1_MEI26_POS                                     RBA_REG_PSI5_UL(26)
#define RBA_REG_PSI5_MEISET1_MEI26_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEISET1_MEI27 (w) */
#define RBA_REG_PSI5_MEISET1_MEI27_POS                                     RBA_REG_PSI5_UL(27)
#define RBA_REG_PSI5_MEISET1_MEI27_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEISET1_MEI28 (w) */
#define RBA_REG_PSI5_MEISET1_MEI28_POS                                     RBA_REG_PSI5_UL(28)
#define RBA_REG_PSI5_MEISET1_MEI28_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEISET1_MEI29 (w) */
#define RBA_REG_PSI5_MEISET1_MEI29_POS                                     RBA_REG_PSI5_UL(29)
#define RBA_REG_PSI5_MEISET1_MEI29_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEISET1_MEI30 (w) */
#define RBA_REG_PSI5_MEISET1_MEI30_POS                                     RBA_REG_PSI5_UL(30)
#define RBA_REG_PSI5_MEISET1_MEI30_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEISET1_MEI31 (w) */
#define RBA_REG_PSI5_MEISET1_MEI31_POS                                     RBA_REG_PSI5_UL(31)
#define RBA_REG_PSI5_MEISET1_MEI31_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEISET2_MEI0 (w) */
#define RBA_REG_PSI5_MEISET2_MEI0_POS                                      RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_MEISET2_MEI0_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEISET2_MEI1 (w) */
#define RBA_REG_PSI5_MEISET2_MEI1_POS                                      RBA_REG_PSI5_UL(1)
#define RBA_REG_PSI5_MEISET2_MEI1_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEISET2_MEI2 (w) */
#define RBA_REG_PSI5_MEISET2_MEI2_POS                                      RBA_REG_PSI5_UL(2)
#define RBA_REG_PSI5_MEISET2_MEI2_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEISET2_MEI3 (w) */
#define RBA_REG_PSI5_MEISET2_MEI3_POS                                      RBA_REG_PSI5_UL(3)
#define RBA_REG_PSI5_MEISET2_MEI3_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEISET2_MEI4 (w) */
#define RBA_REG_PSI5_MEISET2_MEI4_POS                                      RBA_REG_PSI5_UL(4)
#define RBA_REG_PSI5_MEISET2_MEI4_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEISET2_MEI5 (w) */
#define RBA_REG_PSI5_MEISET2_MEI5_POS                                      RBA_REG_PSI5_UL(5)
#define RBA_REG_PSI5_MEISET2_MEI5_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEISET2_MEI6 (w) */
#define RBA_REG_PSI5_MEISET2_MEI6_POS                                      RBA_REG_PSI5_UL(6)
#define RBA_REG_PSI5_MEISET2_MEI6_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEISET2_MEI7 (w) */
#define RBA_REG_PSI5_MEISET2_MEI7_POS                                      RBA_REG_PSI5_UL(7)
#define RBA_REG_PSI5_MEISET2_MEI7_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEISET2_MEI8 (w) */
#define RBA_REG_PSI5_MEISET2_MEI8_POS                                      RBA_REG_PSI5_UL(8)
#define RBA_REG_PSI5_MEISET2_MEI8_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEISET2_MEI9 (w) */
#define RBA_REG_PSI5_MEISET2_MEI9_POS                                      RBA_REG_PSI5_UL(9)
#define RBA_REG_PSI5_MEISET2_MEI9_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEISET2_MEI10 (w) */
#define RBA_REG_PSI5_MEISET2_MEI10_POS                                     RBA_REG_PSI5_UL(10)
#define RBA_REG_PSI5_MEISET2_MEI10_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEISET2_MEI11 (w) */
#define RBA_REG_PSI5_MEISET2_MEI11_POS                                     RBA_REG_PSI5_UL(11)
#define RBA_REG_PSI5_MEISET2_MEI11_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEISET2_MEI12 (w) */
#define RBA_REG_PSI5_MEISET2_MEI12_POS                                     RBA_REG_PSI5_UL(12)
#define RBA_REG_PSI5_MEISET2_MEI12_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEISET2_MEI13 (w) */
#define RBA_REG_PSI5_MEISET2_MEI13_POS                                     RBA_REG_PSI5_UL(13)
#define RBA_REG_PSI5_MEISET2_MEI13_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEISET2_MEI14 (w) */
#define RBA_REG_PSI5_MEISET2_MEI14_POS                                     RBA_REG_PSI5_UL(14)
#define RBA_REG_PSI5_MEISET2_MEI14_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEISET2_MEI15 (w) */
#define RBA_REG_PSI5_MEISET2_MEI15_POS                                     RBA_REG_PSI5_UL(15)
#define RBA_REG_PSI5_MEISET2_MEI15_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEISET2_MEI16 (w) */
#define RBA_REG_PSI5_MEISET2_MEI16_POS                                     RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_MEISET2_MEI16_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEISET2_MEI17 (w) */
#define RBA_REG_PSI5_MEISET2_MEI17_POS                                     RBA_REG_PSI5_UL(17)
#define RBA_REG_PSI5_MEISET2_MEI17_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEISET2_MEI18 (w) */
#define RBA_REG_PSI5_MEISET2_MEI18_POS                                     RBA_REG_PSI5_UL(18)
#define RBA_REG_PSI5_MEISET2_MEI18_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEISET2_MEI19 (w) */
#define RBA_REG_PSI5_MEISET2_MEI19_POS                                     RBA_REG_PSI5_UL(19)
#define RBA_REG_PSI5_MEISET2_MEI19_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEISET2_MEI20 (w) */
#define RBA_REG_PSI5_MEISET2_MEI20_POS                                     RBA_REG_PSI5_UL(20)
#define RBA_REG_PSI5_MEISET2_MEI20_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEISET2_MEI21 (w) */
#define RBA_REG_PSI5_MEISET2_MEI21_POS                                     RBA_REG_PSI5_UL(21)
#define RBA_REG_PSI5_MEISET2_MEI21_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEISET2_MEI22 (w) */
#define RBA_REG_PSI5_MEISET2_MEI22_POS                                     RBA_REG_PSI5_UL(22)
#define RBA_REG_PSI5_MEISET2_MEI22_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEISET2_MEI23 (w) */
#define RBA_REG_PSI5_MEISET2_MEI23_POS                                     RBA_REG_PSI5_UL(23)
#define RBA_REG_PSI5_MEISET2_MEI23_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEISET2_MEI24 (w) */
#define RBA_REG_PSI5_MEISET2_MEI24_POS                                     RBA_REG_PSI5_UL(24)
#define RBA_REG_PSI5_MEISET2_MEI24_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEISET2_MEI25 (w) */
#define RBA_REG_PSI5_MEISET2_MEI25_POS                                     RBA_REG_PSI5_UL(25)
#define RBA_REG_PSI5_MEISET2_MEI25_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEISET2_MEI26 (w) */
#define RBA_REG_PSI5_MEISET2_MEI26_POS                                     RBA_REG_PSI5_UL(26)
#define RBA_REG_PSI5_MEISET2_MEI26_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEISET2_MEI27 (w) */
#define RBA_REG_PSI5_MEISET2_MEI27_POS                                     RBA_REG_PSI5_UL(27)
#define RBA_REG_PSI5_MEISET2_MEI27_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEISET2_MEI28 (w) */
#define RBA_REG_PSI5_MEISET2_MEI28_POS                                     RBA_REG_PSI5_UL(28)
#define RBA_REG_PSI5_MEISET2_MEI28_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEISET2_MEI29 (w) */
#define RBA_REG_PSI5_MEISET2_MEI29_POS                                     RBA_REG_PSI5_UL(29)
#define RBA_REG_PSI5_MEISET2_MEI29_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEISET2_MEI30 (w) */
#define RBA_REG_PSI5_MEISET2_MEI30_POS                                     RBA_REG_PSI5_UL(30)
#define RBA_REG_PSI5_MEISET2_MEI30_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEISET2_MEI31 (w) */
#define RBA_REG_PSI5_MEISET2_MEI31_POS                                     RBA_REG_PSI5_UL(31)
#define RBA_REG_PSI5_MEISET2_MEI31_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSICLR0_RSI0 (w) */
#define RBA_REG_PSI5_RSICLR0_RSI0_POS                                      RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_RSICLR0_RSI0_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSICLR0_RSI1 (w) */
#define RBA_REG_PSI5_RSICLR0_RSI1_POS                                      RBA_REG_PSI5_UL(1)
#define RBA_REG_PSI5_RSICLR0_RSI1_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSICLR0_RSI2 (w) */
#define RBA_REG_PSI5_RSICLR0_RSI2_POS                                      RBA_REG_PSI5_UL(2)
#define RBA_REG_PSI5_RSICLR0_RSI2_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSICLR0_RSI3 (w) */
#define RBA_REG_PSI5_RSICLR0_RSI3_POS                                      RBA_REG_PSI5_UL(3)
#define RBA_REG_PSI5_RSICLR0_RSI3_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSICLR0_RSI4 (w) */
#define RBA_REG_PSI5_RSICLR0_RSI4_POS                                      RBA_REG_PSI5_UL(4)
#define RBA_REG_PSI5_RSICLR0_RSI4_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSICLR0_RSI5 (w) */
#define RBA_REG_PSI5_RSICLR0_RSI5_POS                                      RBA_REG_PSI5_UL(5)
#define RBA_REG_PSI5_RSICLR0_RSI5_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSICLR0_RSI6 (w) */
#define RBA_REG_PSI5_RSICLR0_RSI6_POS                                      RBA_REG_PSI5_UL(6)
#define RBA_REG_PSI5_RSICLR0_RSI6_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSICLR0_RSI7 (w) */
#define RBA_REG_PSI5_RSICLR0_RSI7_POS                                      RBA_REG_PSI5_UL(7)
#define RBA_REG_PSI5_RSICLR0_RSI7_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSICLR0_RSI8 (w) */
#define RBA_REG_PSI5_RSICLR0_RSI8_POS                                      RBA_REG_PSI5_UL(8)
#define RBA_REG_PSI5_RSICLR0_RSI8_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSICLR0_RSI9 (w) */
#define RBA_REG_PSI5_RSICLR0_RSI9_POS                                      RBA_REG_PSI5_UL(9)
#define RBA_REG_PSI5_RSICLR0_RSI9_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSICLR0_RSI10 (w) */
#define RBA_REG_PSI5_RSICLR0_RSI10_POS                                     RBA_REG_PSI5_UL(10)
#define RBA_REG_PSI5_RSICLR0_RSI10_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSICLR0_RSI11 (w) */
#define RBA_REG_PSI5_RSICLR0_RSI11_POS                                     RBA_REG_PSI5_UL(11)
#define RBA_REG_PSI5_RSICLR0_RSI11_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSICLR0_RSI12 (w) */
#define RBA_REG_PSI5_RSICLR0_RSI12_POS                                     RBA_REG_PSI5_UL(12)
#define RBA_REG_PSI5_RSICLR0_RSI12_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSICLR0_RSI13 (w) */
#define RBA_REG_PSI5_RSICLR0_RSI13_POS                                     RBA_REG_PSI5_UL(13)
#define RBA_REG_PSI5_RSICLR0_RSI13_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSICLR0_RSI14 (w) */
#define RBA_REG_PSI5_RSICLR0_RSI14_POS                                     RBA_REG_PSI5_UL(14)
#define RBA_REG_PSI5_RSICLR0_RSI14_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSICLR0_RSI15 (w) */
#define RBA_REG_PSI5_RSICLR0_RSI15_POS                                     RBA_REG_PSI5_UL(15)
#define RBA_REG_PSI5_RSICLR0_RSI15_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSICLR0_RSI16 (w) */
#define RBA_REG_PSI5_RSICLR0_RSI16_POS                                     RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_RSICLR0_RSI16_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSICLR0_RSI17 (w) */
#define RBA_REG_PSI5_RSICLR0_RSI17_POS                                     RBA_REG_PSI5_UL(17)
#define RBA_REG_PSI5_RSICLR0_RSI17_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSICLR0_RSI18 (w) */
#define RBA_REG_PSI5_RSICLR0_RSI18_POS                                     RBA_REG_PSI5_UL(18)
#define RBA_REG_PSI5_RSICLR0_RSI18_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSICLR0_RSI19 (w) */
#define RBA_REG_PSI5_RSICLR0_RSI19_POS                                     RBA_REG_PSI5_UL(19)
#define RBA_REG_PSI5_RSICLR0_RSI19_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSICLR0_RSI20 (w) */
#define RBA_REG_PSI5_RSICLR0_RSI20_POS                                     RBA_REG_PSI5_UL(20)
#define RBA_REG_PSI5_RSICLR0_RSI20_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSICLR0_RSI21 (w) */
#define RBA_REG_PSI5_RSICLR0_RSI21_POS                                     RBA_REG_PSI5_UL(21)
#define RBA_REG_PSI5_RSICLR0_RSI21_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSICLR0_RSI22 (w) */
#define RBA_REG_PSI5_RSICLR0_RSI22_POS                                     RBA_REG_PSI5_UL(22)
#define RBA_REG_PSI5_RSICLR0_RSI22_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSICLR0_RSI23 (w) */
#define RBA_REG_PSI5_RSICLR0_RSI23_POS                                     RBA_REG_PSI5_UL(23)
#define RBA_REG_PSI5_RSICLR0_RSI23_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSICLR0_RSI24 (w) */
#define RBA_REG_PSI5_RSICLR0_RSI24_POS                                     RBA_REG_PSI5_UL(24)
#define RBA_REG_PSI5_RSICLR0_RSI24_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSICLR0_RSI25 (w) */
#define RBA_REG_PSI5_RSICLR0_RSI25_POS                                     RBA_REG_PSI5_UL(25)
#define RBA_REG_PSI5_RSICLR0_RSI25_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSICLR0_RSI26 (w) */
#define RBA_REG_PSI5_RSICLR0_RSI26_POS                                     RBA_REG_PSI5_UL(26)
#define RBA_REG_PSI5_RSICLR0_RSI26_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSICLR0_RSI27 (w) */
#define RBA_REG_PSI5_RSICLR0_RSI27_POS                                     RBA_REG_PSI5_UL(27)
#define RBA_REG_PSI5_RSICLR0_RSI27_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSICLR0_RSI28 (w) */
#define RBA_REG_PSI5_RSICLR0_RSI28_POS                                     RBA_REG_PSI5_UL(28)
#define RBA_REG_PSI5_RSICLR0_RSI28_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSICLR0_RSI29 (w) */
#define RBA_REG_PSI5_RSICLR0_RSI29_POS                                     RBA_REG_PSI5_UL(29)
#define RBA_REG_PSI5_RSICLR0_RSI29_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSICLR0_RSI30 (w) */
#define RBA_REG_PSI5_RSICLR0_RSI30_POS                                     RBA_REG_PSI5_UL(30)
#define RBA_REG_PSI5_RSICLR0_RSI30_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSICLR0_RSI31 (w) */
#define RBA_REG_PSI5_RSICLR0_RSI31_POS                                     RBA_REG_PSI5_UL(31)
#define RBA_REG_PSI5_RSICLR0_RSI31_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSICLR1_RSI0 (w) */
#define RBA_REG_PSI5_RSICLR1_RSI0_POS                                      RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_RSICLR1_RSI0_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSICLR1_RSI1 (w) */
#define RBA_REG_PSI5_RSICLR1_RSI1_POS                                      RBA_REG_PSI5_UL(1)
#define RBA_REG_PSI5_RSICLR1_RSI1_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSICLR1_RSI2 (w) */
#define RBA_REG_PSI5_RSICLR1_RSI2_POS                                      RBA_REG_PSI5_UL(2)
#define RBA_REG_PSI5_RSICLR1_RSI2_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSICLR1_RSI3 (w) */
#define RBA_REG_PSI5_RSICLR1_RSI3_POS                                      RBA_REG_PSI5_UL(3)
#define RBA_REG_PSI5_RSICLR1_RSI3_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSICLR1_RSI4 (w) */
#define RBA_REG_PSI5_RSICLR1_RSI4_POS                                      RBA_REG_PSI5_UL(4)
#define RBA_REG_PSI5_RSICLR1_RSI4_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSICLR1_RSI5 (w) */
#define RBA_REG_PSI5_RSICLR1_RSI5_POS                                      RBA_REG_PSI5_UL(5)
#define RBA_REG_PSI5_RSICLR1_RSI5_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSICLR1_RSI6 (w) */
#define RBA_REG_PSI5_RSICLR1_RSI6_POS                                      RBA_REG_PSI5_UL(6)
#define RBA_REG_PSI5_RSICLR1_RSI6_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSICLR1_RSI7 (w) */
#define RBA_REG_PSI5_RSICLR1_RSI7_POS                                      RBA_REG_PSI5_UL(7)
#define RBA_REG_PSI5_RSICLR1_RSI7_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSICLR1_RSI8 (w) */
#define RBA_REG_PSI5_RSICLR1_RSI8_POS                                      RBA_REG_PSI5_UL(8)
#define RBA_REG_PSI5_RSICLR1_RSI8_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSICLR1_RSI9 (w) */
#define RBA_REG_PSI5_RSICLR1_RSI9_POS                                      RBA_REG_PSI5_UL(9)
#define RBA_REG_PSI5_RSICLR1_RSI9_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSICLR1_RSI10 (w) */
#define RBA_REG_PSI5_RSICLR1_RSI10_POS                                     RBA_REG_PSI5_UL(10)
#define RBA_REG_PSI5_RSICLR1_RSI10_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSICLR1_RSI11 (w) */
#define RBA_REG_PSI5_RSICLR1_RSI11_POS                                     RBA_REG_PSI5_UL(11)
#define RBA_REG_PSI5_RSICLR1_RSI11_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSICLR1_RSI12 (w) */
#define RBA_REG_PSI5_RSICLR1_RSI12_POS                                     RBA_REG_PSI5_UL(12)
#define RBA_REG_PSI5_RSICLR1_RSI12_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSICLR1_RSI13 (w) */
#define RBA_REG_PSI5_RSICLR1_RSI13_POS                                     RBA_REG_PSI5_UL(13)
#define RBA_REG_PSI5_RSICLR1_RSI13_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSICLR1_RSI14 (w) */
#define RBA_REG_PSI5_RSICLR1_RSI14_POS                                     RBA_REG_PSI5_UL(14)
#define RBA_REG_PSI5_RSICLR1_RSI14_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSICLR1_RSI15 (w) */
#define RBA_REG_PSI5_RSICLR1_RSI15_POS                                     RBA_REG_PSI5_UL(15)
#define RBA_REG_PSI5_RSICLR1_RSI15_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSICLR1_RSI16 (w) */
#define RBA_REG_PSI5_RSICLR1_RSI16_POS                                     RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_RSICLR1_RSI16_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSICLR1_RSI17 (w) */
#define RBA_REG_PSI5_RSICLR1_RSI17_POS                                     RBA_REG_PSI5_UL(17)
#define RBA_REG_PSI5_RSICLR1_RSI17_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSICLR1_RSI18 (w) */
#define RBA_REG_PSI5_RSICLR1_RSI18_POS                                     RBA_REG_PSI5_UL(18)
#define RBA_REG_PSI5_RSICLR1_RSI18_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSICLR1_RSI19 (w) */
#define RBA_REG_PSI5_RSICLR1_RSI19_POS                                     RBA_REG_PSI5_UL(19)
#define RBA_REG_PSI5_RSICLR1_RSI19_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSICLR1_RSI20 (w) */
#define RBA_REG_PSI5_RSICLR1_RSI20_POS                                     RBA_REG_PSI5_UL(20)
#define RBA_REG_PSI5_RSICLR1_RSI20_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSICLR1_RSI21 (w) */
#define RBA_REG_PSI5_RSICLR1_RSI21_POS                                     RBA_REG_PSI5_UL(21)
#define RBA_REG_PSI5_RSICLR1_RSI21_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSICLR1_RSI22 (w) */
#define RBA_REG_PSI5_RSICLR1_RSI22_POS                                     RBA_REG_PSI5_UL(22)
#define RBA_REG_PSI5_RSICLR1_RSI22_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSICLR1_RSI23 (w) */
#define RBA_REG_PSI5_RSICLR1_RSI23_POS                                     RBA_REG_PSI5_UL(23)
#define RBA_REG_PSI5_RSICLR1_RSI23_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSICLR1_RSI24 (w) */
#define RBA_REG_PSI5_RSICLR1_RSI24_POS                                     RBA_REG_PSI5_UL(24)
#define RBA_REG_PSI5_RSICLR1_RSI24_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSICLR1_RSI25 (w) */
#define RBA_REG_PSI5_RSICLR1_RSI25_POS                                     RBA_REG_PSI5_UL(25)
#define RBA_REG_PSI5_RSICLR1_RSI25_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSICLR1_RSI26 (w) */
#define RBA_REG_PSI5_RSICLR1_RSI26_POS                                     RBA_REG_PSI5_UL(26)
#define RBA_REG_PSI5_RSICLR1_RSI26_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSICLR1_RSI27 (w) */
#define RBA_REG_PSI5_RSICLR1_RSI27_POS                                     RBA_REG_PSI5_UL(27)
#define RBA_REG_PSI5_RSICLR1_RSI27_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSICLR1_RSI28 (w) */
#define RBA_REG_PSI5_RSICLR1_RSI28_POS                                     RBA_REG_PSI5_UL(28)
#define RBA_REG_PSI5_RSICLR1_RSI28_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSICLR1_RSI29 (w) */
#define RBA_REG_PSI5_RSICLR1_RSI29_POS                                     RBA_REG_PSI5_UL(29)
#define RBA_REG_PSI5_RSICLR1_RSI29_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSICLR1_RSI30 (w) */
#define RBA_REG_PSI5_RSICLR1_RSI30_POS                                     RBA_REG_PSI5_UL(30)
#define RBA_REG_PSI5_RSICLR1_RSI30_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSICLR1_RSI31 (w) */
#define RBA_REG_PSI5_RSICLR1_RSI31_POS                                     RBA_REG_PSI5_UL(31)
#define RBA_REG_PSI5_RSICLR1_RSI31_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSICLR2_RSI0 (w) */
#define RBA_REG_PSI5_RSICLR2_RSI0_POS                                      RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_RSICLR2_RSI0_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSICLR2_RSI1 (w) */
#define RBA_REG_PSI5_RSICLR2_RSI1_POS                                      RBA_REG_PSI5_UL(1)
#define RBA_REG_PSI5_RSICLR2_RSI1_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSICLR2_RSI2 (w) */
#define RBA_REG_PSI5_RSICLR2_RSI2_POS                                      RBA_REG_PSI5_UL(2)
#define RBA_REG_PSI5_RSICLR2_RSI2_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSICLR2_RSI3 (w) */
#define RBA_REG_PSI5_RSICLR2_RSI3_POS                                      RBA_REG_PSI5_UL(3)
#define RBA_REG_PSI5_RSICLR2_RSI3_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSICLR2_RSI4 (w) */
#define RBA_REG_PSI5_RSICLR2_RSI4_POS                                      RBA_REG_PSI5_UL(4)
#define RBA_REG_PSI5_RSICLR2_RSI4_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSICLR2_RSI5 (w) */
#define RBA_REG_PSI5_RSICLR2_RSI5_POS                                      RBA_REG_PSI5_UL(5)
#define RBA_REG_PSI5_RSICLR2_RSI5_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSICLR2_RSI6 (w) */
#define RBA_REG_PSI5_RSICLR2_RSI6_POS                                      RBA_REG_PSI5_UL(6)
#define RBA_REG_PSI5_RSICLR2_RSI6_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSICLR2_RSI7 (w) */
#define RBA_REG_PSI5_RSICLR2_RSI7_POS                                      RBA_REG_PSI5_UL(7)
#define RBA_REG_PSI5_RSICLR2_RSI7_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSICLR2_RSI8 (w) */
#define RBA_REG_PSI5_RSICLR2_RSI8_POS                                      RBA_REG_PSI5_UL(8)
#define RBA_REG_PSI5_RSICLR2_RSI8_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSICLR2_RSI9 (w) */
#define RBA_REG_PSI5_RSICLR2_RSI9_POS                                      RBA_REG_PSI5_UL(9)
#define RBA_REG_PSI5_RSICLR2_RSI9_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSICLR2_RSI10 (w) */
#define RBA_REG_PSI5_RSICLR2_RSI10_POS                                     RBA_REG_PSI5_UL(10)
#define RBA_REG_PSI5_RSICLR2_RSI10_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSICLR2_RSI11 (w) */
#define RBA_REG_PSI5_RSICLR2_RSI11_POS                                     RBA_REG_PSI5_UL(11)
#define RBA_REG_PSI5_RSICLR2_RSI11_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSICLR2_RSI12 (w) */
#define RBA_REG_PSI5_RSICLR2_RSI12_POS                                     RBA_REG_PSI5_UL(12)
#define RBA_REG_PSI5_RSICLR2_RSI12_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSICLR2_RSI13 (w) */
#define RBA_REG_PSI5_RSICLR2_RSI13_POS                                     RBA_REG_PSI5_UL(13)
#define RBA_REG_PSI5_RSICLR2_RSI13_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSICLR2_RSI14 (w) */
#define RBA_REG_PSI5_RSICLR2_RSI14_POS                                     RBA_REG_PSI5_UL(14)
#define RBA_REG_PSI5_RSICLR2_RSI14_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSICLR2_RSI15 (w) */
#define RBA_REG_PSI5_RSICLR2_RSI15_POS                                     RBA_REG_PSI5_UL(15)
#define RBA_REG_PSI5_RSICLR2_RSI15_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSICLR2_RSI16 (w) */
#define RBA_REG_PSI5_RSICLR2_RSI16_POS                                     RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_RSICLR2_RSI16_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSICLR2_RSI17 (w) */
#define RBA_REG_PSI5_RSICLR2_RSI17_POS                                     RBA_REG_PSI5_UL(17)
#define RBA_REG_PSI5_RSICLR2_RSI17_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSICLR2_RSI18 (w) */
#define RBA_REG_PSI5_RSICLR2_RSI18_POS                                     RBA_REG_PSI5_UL(18)
#define RBA_REG_PSI5_RSICLR2_RSI18_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSICLR2_RSI19 (w) */
#define RBA_REG_PSI5_RSICLR2_RSI19_POS                                     RBA_REG_PSI5_UL(19)
#define RBA_REG_PSI5_RSICLR2_RSI19_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSICLR2_RSI20 (w) */
#define RBA_REG_PSI5_RSICLR2_RSI20_POS                                     RBA_REG_PSI5_UL(20)
#define RBA_REG_PSI5_RSICLR2_RSI20_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSICLR2_RSI21 (w) */
#define RBA_REG_PSI5_RSICLR2_RSI21_POS                                     RBA_REG_PSI5_UL(21)
#define RBA_REG_PSI5_RSICLR2_RSI21_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSICLR2_RSI22 (w) */
#define RBA_REG_PSI5_RSICLR2_RSI22_POS                                     RBA_REG_PSI5_UL(22)
#define RBA_REG_PSI5_RSICLR2_RSI22_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSICLR2_RSI23 (w) */
#define RBA_REG_PSI5_RSICLR2_RSI23_POS                                     RBA_REG_PSI5_UL(23)
#define RBA_REG_PSI5_RSICLR2_RSI23_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSICLR2_RSI24 (w) */
#define RBA_REG_PSI5_RSICLR2_RSI24_POS                                     RBA_REG_PSI5_UL(24)
#define RBA_REG_PSI5_RSICLR2_RSI24_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSICLR2_RSI25 (w) */
#define RBA_REG_PSI5_RSICLR2_RSI25_POS                                     RBA_REG_PSI5_UL(25)
#define RBA_REG_PSI5_RSICLR2_RSI25_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSICLR2_RSI26 (w) */
#define RBA_REG_PSI5_RSICLR2_RSI26_POS                                     RBA_REG_PSI5_UL(26)
#define RBA_REG_PSI5_RSICLR2_RSI26_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSICLR2_RSI27 (w) */
#define RBA_REG_PSI5_RSICLR2_RSI27_POS                                     RBA_REG_PSI5_UL(27)
#define RBA_REG_PSI5_RSICLR2_RSI27_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSICLR2_RSI28 (w) */
#define RBA_REG_PSI5_RSICLR2_RSI28_POS                                     RBA_REG_PSI5_UL(28)
#define RBA_REG_PSI5_RSICLR2_RSI28_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSICLR2_RSI29 (w) */
#define RBA_REG_PSI5_RSICLR2_RSI29_POS                                     RBA_REG_PSI5_UL(29)
#define RBA_REG_PSI5_RSICLR2_RSI29_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSICLR2_RSI30 (w) */
#define RBA_REG_PSI5_RSICLR2_RSI30_POS                                     RBA_REG_PSI5_UL(30)
#define RBA_REG_PSI5_RSICLR2_RSI30_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RSICLR2_RSI31 (w) */
#define RBA_REG_PSI5_RSICLR2_RSI31_POS                                     RBA_REG_PSI5_UL(31)
#define RBA_REG_PSI5_RSICLR2_RSI31_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMICLR0_RMI0 (w) */
#define RBA_REG_PSI5_RMICLR0_RMI0_POS                                      RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_RMICLR0_RMI0_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMICLR0_RMI1 (w) */
#define RBA_REG_PSI5_RMICLR0_RMI1_POS                                      RBA_REG_PSI5_UL(1)
#define RBA_REG_PSI5_RMICLR0_RMI1_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMICLR0_RMI2 (w) */
#define RBA_REG_PSI5_RMICLR0_RMI2_POS                                      RBA_REG_PSI5_UL(2)
#define RBA_REG_PSI5_RMICLR0_RMI2_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMICLR0_RMI3 (w) */
#define RBA_REG_PSI5_RMICLR0_RMI3_POS                                      RBA_REG_PSI5_UL(3)
#define RBA_REG_PSI5_RMICLR0_RMI3_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMICLR0_RMI4 (w) */
#define RBA_REG_PSI5_RMICLR0_RMI4_POS                                      RBA_REG_PSI5_UL(4)
#define RBA_REG_PSI5_RMICLR0_RMI4_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMICLR0_RMI5 (w) */
#define RBA_REG_PSI5_RMICLR0_RMI5_POS                                      RBA_REG_PSI5_UL(5)
#define RBA_REG_PSI5_RMICLR0_RMI5_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMICLR0_RMI6 (w) */
#define RBA_REG_PSI5_RMICLR0_RMI6_POS                                      RBA_REG_PSI5_UL(6)
#define RBA_REG_PSI5_RMICLR0_RMI6_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMICLR0_RMI7 (w) */
#define RBA_REG_PSI5_RMICLR0_RMI7_POS                                      RBA_REG_PSI5_UL(7)
#define RBA_REG_PSI5_RMICLR0_RMI7_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMICLR0_RMI8 (w) */
#define RBA_REG_PSI5_RMICLR0_RMI8_POS                                      RBA_REG_PSI5_UL(8)
#define RBA_REG_PSI5_RMICLR0_RMI8_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMICLR0_RMI9 (w) */
#define RBA_REG_PSI5_RMICLR0_RMI9_POS                                      RBA_REG_PSI5_UL(9)
#define RBA_REG_PSI5_RMICLR0_RMI9_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMICLR0_RMI10 (w) */
#define RBA_REG_PSI5_RMICLR0_RMI10_POS                                     RBA_REG_PSI5_UL(10)
#define RBA_REG_PSI5_RMICLR0_RMI10_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMICLR0_RMI11 (w) */
#define RBA_REG_PSI5_RMICLR0_RMI11_POS                                     RBA_REG_PSI5_UL(11)
#define RBA_REG_PSI5_RMICLR0_RMI11_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMICLR0_RMI12 (w) */
#define RBA_REG_PSI5_RMICLR0_RMI12_POS                                     RBA_REG_PSI5_UL(12)
#define RBA_REG_PSI5_RMICLR0_RMI12_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMICLR0_RMI13 (w) */
#define RBA_REG_PSI5_RMICLR0_RMI13_POS                                     RBA_REG_PSI5_UL(13)
#define RBA_REG_PSI5_RMICLR0_RMI13_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMICLR0_RMI14 (w) */
#define RBA_REG_PSI5_RMICLR0_RMI14_POS                                     RBA_REG_PSI5_UL(14)
#define RBA_REG_PSI5_RMICLR0_RMI14_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMICLR0_RMI15 (w) */
#define RBA_REG_PSI5_RMICLR0_RMI15_POS                                     RBA_REG_PSI5_UL(15)
#define RBA_REG_PSI5_RMICLR0_RMI15_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMICLR0_RMI16 (w) */
#define RBA_REG_PSI5_RMICLR0_RMI16_POS                                     RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_RMICLR0_RMI16_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMICLR0_RMI17 (w) */
#define RBA_REG_PSI5_RMICLR0_RMI17_POS                                     RBA_REG_PSI5_UL(17)
#define RBA_REG_PSI5_RMICLR0_RMI17_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMICLR0_RMI18 (w) */
#define RBA_REG_PSI5_RMICLR0_RMI18_POS                                     RBA_REG_PSI5_UL(18)
#define RBA_REG_PSI5_RMICLR0_RMI18_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMICLR0_RMI19 (w) */
#define RBA_REG_PSI5_RMICLR0_RMI19_POS                                     RBA_REG_PSI5_UL(19)
#define RBA_REG_PSI5_RMICLR0_RMI19_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMICLR0_RMI20 (w) */
#define RBA_REG_PSI5_RMICLR0_RMI20_POS                                     RBA_REG_PSI5_UL(20)
#define RBA_REG_PSI5_RMICLR0_RMI20_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMICLR0_RMI21 (w) */
#define RBA_REG_PSI5_RMICLR0_RMI21_POS                                     RBA_REG_PSI5_UL(21)
#define RBA_REG_PSI5_RMICLR0_RMI21_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMICLR0_RMI22 (w) */
#define RBA_REG_PSI5_RMICLR0_RMI22_POS                                     RBA_REG_PSI5_UL(22)
#define RBA_REG_PSI5_RMICLR0_RMI22_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMICLR0_RMI23 (w) */
#define RBA_REG_PSI5_RMICLR0_RMI23_POS                                     RBA_REG_PSI5_UL(23)
#define RBA_REG_PSI5_RMICLR0_RMI23_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMICLR0_RMI24 (w) */
#define RBA_REG_PSI5_RMICLR0_RMI24_POS                                     RBA_REG_PSI5_UL(24)
#define RBA_REG_PSI5_RMICLR0_RMI24_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMICLR0_RMI25 (w) */
#define RBA_REG_PSI5_RMICLR0_RMI25_POS                                     RBA_REG_PSI5_UL(25)
#define RBA_REG_PSI5_RMICLR0_RMI25_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMICLR0_RMI26 (w) */
#define RBA_REG_PSI5_RMICLR0_RMI26_POS                                     RBA_REG_PSI5_UL(26)
#define RBA_REG_PSI5_RMICLR0_RMI26_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMICLR0_RMI27 (w) */
#define RBA_REG_PSI5_RMICLR0_RMI27_POS                                     RBA_REG_PSI5_UL(27)
#define RBA_REG_PSI5_RMICLR0_RMI27_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMICLR0_RMI28 (w) */
#define RBA_REG_PSI5_RMICLR0_RMI28_POS                                     RBA_REG_PSI5_UL(28)
#define RBA_REG_PSI5_RMICLR0_RMI28_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMICLR0_RMI29 (w) */
#define RBA_REG_PSI5_RMICLR0_RMI29_POS                                     RBA_REG_PSI5_UL(29)
#define RBA_REG_PSI5_RMICLR0_RMI29_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMICLR0_RMI30 (w) */
#define RBA_REG_PSI5_RMICLR0_RMI30_POS                                     RBA_REG_PSI5_UL(30)
#define RBA_REG_PSI5_RMICLR0_RMI30_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMICLR0_RMI31 (w) */
#define RBA_REG_PSI5_RMICLR0_RMI31_POS                                     RBA_REG_PSI5_UL(31)
#define RBA_REG_PSI5_RMICLR0_RMI31_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMICLR1_RMI0 (w) */
#define RBA_REG_PSI5_RMICLR1_RMI0_POS                                      RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_RMICLR1_RMI0_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMICLR1_RMI1 (w) */
#define RBA_REG_PSI5_RMICLR1_RMI1_POS                                      RBA_REG_PSI5_UL(1)
#define RBA_REG_PSI5_RMICLR1_RMI1_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMICLR1_RMI2 (w) */
#define RBA_REG_PSI5_RMICLR1_RMI2_POS                                      RBA_REG_PSI5_UL(2)
#define RBA_REG_PSI5_RMICLR1_RMI2_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMICLR1_RMI3 (w) */
#define RBA_REG_PSI5_RMICLR1_RMI3_POS                                      RBA_REG_PSI5_UL(3)
#define RBA_REG_PSI5_RMICLR1_RMI3_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMICLR1_RMI4 (w) */
#define RBA_REG_PSI5_RMICLR1_RMI4_POS                                      RBA_REG_PSI5_UL(4)
#define RBA_REG_PSI5_RMICLR1_RMI4_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMICLR1_RMI5 (w) */
#define RBA_REG_PSI5_RMICLR1_RMI5_POS                                      RBA_REG_PSI5_UL(5)
#define RBA_REG_PSI5_RMICLR1_RMI5_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMICLR1_RMI6 (w) */
#define RBA_REG_PSI5_RMICLR1_RMI6_POS                                      RBA_REG_PSI5_UL(6)
#define RBA_REG_PSI5_RMICLR1_RMI6_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMICLR1_RMI7 (w) */
#define RBA_REG_PSI5_RMICLR1_RMI7_POS                                      RBA_REG_PSI5_UL(7)
#define RBA_REG_PSI5_RMICLR1_RMI7_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMICLR1_RMI8 (w) */
#define RBA_REG_PSI5_RMICLR1_RMI8_POS                                      RBA_REG_PSI5_UL(8)
#define RBA_REG_PSI5_RMICLR1_RMI8_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMICLR1_RMI9 (w) */
#define RBA_REG_PSI5_RMICLR1_RMI9_POS                                      RBA_REG_PSI5_UL(9)
#define RBA_REG_PSI5_RMICLR1_RMI9_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMICLR1_RMI10 (w) */
#define RBA_REG_PSI5_RMICLR1_RMI10_POS                                     RBA_REG_PSI5_UL(10)
#define RBA_REG_PSI5_RMICLR1_RMI10_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMICLR1_RMI11 (w) */
#define RBA_REG_PSI5_RMICLR1_RMI11_POS                                     RBA_REG_PSI5_UL(11)
#define RBA_REG_PSI5_RMICLR1_RMI11_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMICLR1_RMI12 (w) */
#define RBA_REG_PSI5_RMICLR1_RMI12_POS                                     RBA_REG_PSI5_UL(12)
#define RBA_REG_PSI5_RMICLR1_RMI12_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMICLR1_RMI13 (w) */
#define RBA_REG_PSI5_RMICLR1_RMI13_POS                                     RBA_REG_PSI5_UL(13)
#define RBA_REG_PSI5_RMICLR1_RMI13_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMICLR1_RMI14 (w) */
#define RBA_REG_PSI5_RMICLR1_RMI14_POS                                     RBA_REG_PSI5_UL(14)
#define RBA_REG_PSI5_RMICLR1_RMI14_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMICLR1_RMI15 (w) */
#define RBA_REG_PSI5_RMICLR1_RMI15_POS                                     RBA_REG_PSI5_UL(15)
#define RBA_REG_PSI5_RMICLR1_RMI15_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMICLR1_RMI16 (w) */
#define RBA_REG_PSI5_RMICLR1_RMI16_POS                                     RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_RMICLR1_RMI16_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMICLR1_RMI17 (w) */
#define RBA_REG_PSI5_RMICLR1_RMI17_POS                                     RBA_REG_PSI5_UL(17)
#define RBA_REG_PSI5_RMICLR1_RMI17_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMICLR1_RMI18 (w) */
#define RBA_REG_PSI5_RMICLR1_RMI18_POS                                     RBA_REG_PSI5_UL(18)
#define RBA_REG_PSI5_RMICLR1_RMI18_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMICLR1_RMI19 (w) */
#define RBA_REG_PSI5_RMICLR1_RMI19_POS                                     RBA_REG_PSI5_UL(19)
#define RBA_REG_PSI5_RMICLR1_RMI19_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMICLR1_RMI20 (w) */
#define RBA_REG_PSI5_RMICLR1_RMI20_POS                                     RBA_REG_PSI5_UL(20)
#define RBA_REG_PSI5_RMICLR1_RMI20_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMICLR1_RMI21 (w) */
#define RBA_REG_PSI5_RMICLR1_RMI21_POS                                     RBA_REG_PSI5_UL(21)
#define RBA_REG_PSI5_RMICLR1_RMI21_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMICLR1_RMI22 (w) */
#define RBA_REG_PSI5_RMICLR1_RMI22_POS                                     RBA_REG_PSI5_UL(22)
#define RBA_REG_PSI5_RMICLR1_RMI22_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMICLR1_RMI23 (w) */
#define RBA_REG_PSI5_RMICLR1_RMI23_POS                                     RBA_REG_PSI5_UL(23)
#define RBA_REG_PSI5_RMICLR1_RMI23_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMICLR1_RMI24 (w) */
#define RBA_REG_PSI5_RMICLR1_RMI24_POS                                     RBA_REG_PSI5_UL(24)
#define RBA_REG_PSI5_RMICLR1_RMI24_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMICLR1_RMI25 (w) */
#define RBA_REG_PSI5_RMICLR1_RMI25_POS                                     RBA_REG_PSI5_UL(25)
#define RBA_REG_PSI5_RMICLR1_RMI25_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMICLR1_RMI26 (w) */
#define RBA_REG_PSI5_RMICLR1_RMI26_POS                                     RBA_REG_PSI5_UL(26)
#define RBA_REG_PSI5_RMICLR1_RMI26_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMICLR1_RMI27 (w) */
#define RBA_REG_PSI5_RMICLR1_RMI27_POS                                     RBA_REG_PSI5_UL(27)
#define RBA_REG_PSI5_RMICLR1_RMI27_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMICLR1_RMI28 (w) */
#define RBA_REG_PSI5_RMICLR1_RMI28_POS                                     RBA_REG_PSI5_UL(28)
#define RBA_REG_PSI5_RMICLR1_RMI28_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMICLR1_RMI29 (w) */
#define RBA_REG_PSI5_RMICLR1_RMI29_POS                                     RBA_REG_PSI5_UL(29)
#define RBA_REG_PSI5_RMICLR1_RMI29_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMICLR1_RMI30 (w) */
#define RBA_REG_PSI5_RMICLR1_RMI30_POS                                     RBA_REG_PSI5_UL(30)
#define RBA_REG_PSI5_RMICLR1_RMI30_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMICLR1_RMI31 (w) */
#define RBA_REG_PSI5_RMICLR1_RMI31_POS                                     RBA_REG_PSI5_UL(31)
#define RBA_REG_PSI5_RMICLR1_RMI31_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMICLR2_RMI0 (w) */
#define RBA_REG_PSI5_RMICLR2_RMI0_POS                                      RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_RMICLR2_RMI0_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMICLR2_RMI1 (w) */
#define RBA_REG_PSI5_RMICLR2_RMI1_POS                                      RBA_REG_PSI5_UL(1)
#define RBA_REG_PSI5_RMICLR2_RMI1_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMICLR2_RMI2 (w) */
#define RBA_REG_PSI5_RMICLR2_RMI2_POS                                      RBA_REG_PSI5_UL(2)
#define RBA_REG_PSI5_RMICLR2_RMI2_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMICLR2_RMI3 (w) */
#define RBA_REG_PSI5_RMICLR2_RMI3_POS                                      RBA_REG_PSI5_UL(3)
#define RBA_REG_PSI5_RMICLR2_RMI3_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMICLR2_RMI4 (w) */
#define RBA_REG_PSI5_RMICLR2_RMI4_POS                                      RBA_REG_PSI5_UL(4)
#define RBA_REG_PSI5_RMICLR2_RMI4_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMICLR2_RMI5 (w) */
#define RBA_REG_PSI5_RMICLR2_RMI5_POS                                      RBA_REG_PSI5_UL(5)
#define RBA_REG_PSI5_RMICLR2_RMI5_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMICLR2_RMI6 (w) */
#define RBA_REG_PSI5_RMICLR2_RMI6_POS                                      RBA_REG_PSI5_UL(6)
#define RBA_REG_PSI5_RMICLR2_RMI6_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMICLR2_RMI7 (w) */
#define RBA_REG_PSI5_RMICLR2_RMI7_POS                                      RBA_REG_PSI5_UL(7)
#define RBA_REG_PSI5_RMICLR2_RMI7_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMICLR2_RMI8 (w) */
#define RBA_REG_PSI5_RMICLR2_RMI8_POS                                      RBA_REG_PSI5_UL(8)
#define RBA_REG_PSI5_RMICLR2_RMI8_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMICLR2_RMI9 (w) */
#define RBA_REG_PSI5_RMICLR2_RMI9_POS                                      RBA_REG_PSI5_UL(9)
#define RBA_REG_PSI5_RMICLR2_RMI9_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMICLR2_RMI10 (w) */
#define RBA_REG_PSI5_RMICLR2_RMI10_POS                                     RBA_REG_PSI5_UL(10)
#define RBA_REG_PSI5_RMICLR2_RMI10_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMICLR2_RMI11 (w) */
#define RBA_REG_PSI5_RMICLR2_RMI11_POS                                     RBA_REG_PSI5_UL(11)
#define RBA_REG_PSI5_RMICLR2_RMI11_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMICLR2_RMI12 (w) */
#define RBA_REG_PSI5_RMICLR2_RMI12_POS                                     RBA_REG_PSI5_UL(12)
#define RBA_REG_PSI5_RMICLR2_RMI12_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMICLR2_RMI13 (w) */
#define RBA_REG_PSI5_RMICLR2_RMI13_POS                                     RBA_REG_PSI5_UL(13)
#define RBA_REG_PSI5_RMICLR2_RMI13_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMICLR2_RMI14 (w) */
#define RBA_REG_PSI5_RMICLR2_RMI14_POS                                     RBA_REG_PSI5_UL(14)
#define RBA_REG_PSI5_RMICLR2_RMI14_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMICLR2_RMI15 (w) */
#define RBA_REG_PSI5_RMICLR2_RMI15_POS                                     RBA_REG_PSI5_UL(15)
#define RBA_REG_PSI5_RMICLR2_RMI15_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMICLR2_RMI16 (w) */
#define RBA_REG_PSI5_RMICLR2_RMI16_POS                                     RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_RMICLR2_RMI16_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMICLR2_RMI17 (w) */
#define RBA_REG_PSI5_RMICLR2_RMI17_POS                                     RBA_REG_PSI5_UL(17)
#define RBA_REG_PSI5_RMICLR2_RMI17_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMICLR2_RMI18 (w) */
#define RBA_REG_PSI5_RMICLR2_RMI18_POS                                     RBA_REG_PSI5_UL(18)
#define RBA_REG_PSI5_RMICLR2_RMI18_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMICLR2_RMI19 (w) */
#define RBA_REG_PSI5_RMICLR2_RMI19_POS                                     RBA_REG_PSI5_UL(19)
#define RBA_REG_PSI5_RMICLR2_RMI19_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMICLR2_RMI20 (w) */
#define RBA_REG_PSI5_RMICLR2_RMI20_POS                                     RBA_REG_PSI5_UL(20)
#define RBA_REG_PSI5_RMICLR2_RMI20_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMICLR2_RMI21 (w) */
#define RBA_REG_PSI5_RMICLR2_RMI21_POS                                     RBA_REG_PSI5_UL(21)
#define RBA_REG_PSI5_RMICLR2_RMI21_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMICLR2_RMI22 (w) */
#define RBA_REG_PSI5_RMICLR2_RMI22_POS                                     RBA_REG_PSI5_UL(22)
#define RBA_REG_PSI5_RMICLR2_RMI22_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMICLR2_RMI23 (w) */
#define RBA_REG_PSI5_RMICLR2_RMI23_POS                                     RBA_REG_PSI5_UL(23)
#define RBA_REG_PSI5_RMICLR2_RMI23_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMICLR2_RMI24 (w) */
#define RBA_REG_PSI5_RMICLR2_RMI24_POS                                     RBA_REG_PSI5_UL(24)
#define RBA_REG_PSI5_RMICLR2_RMI24_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMICLR2_RMI25 (w) */
#define RBA_REG_PSI5_RMICLR2_RMI25_POS                                     RBA_REG_PSI5_UL(25)
#define RBA_REG_PSI5_RMICLR2_RMI25_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMICLR2_RMI26 (w) */
#define RBA_REG_PSI5_RMICLR2_RMI26_POS                                     RBA_REG_PSI5_UL(26)
#define RBA_REG_PSI5_RMICLR2_RMI26_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMICLR2_RMI27 (w) */
#define RBA_REG_PSI5_RMICLR2_RMI27_POS                                     RBA_REG_PSI5_UL(27)
#define RBA_REG_PSI5_RMICLR2_RMI27_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMICLR2_RMI28 (w) */
#define RBA_REG_PSI5_RMICLR2_RMI28_POS                                     RBA_REG_PSI5_UL(28)
#define RBA_REG_PSI5_RMICLR2_RMI28_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMICLR2_RMI29 (w) */
#define RBA_REG_PSI5_RMICLR2_RMI29_POS                                     RBA_REG_PSI5_UL(29)
#define RBA_REG_PSI5_RMICLR2_RMI29_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMICLR2_RMI30 (w) */
#define RBA_REG_PSI5_RMICLR2_RMI30_POS                                     RBA_REG_PSI5_UL(30)
#define RBA_REG_PSI5_RMICLR2_RMI30_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RMICLR2_RMI31 (w) */
#define RBA_REG_PSI5_RMICLR2_RMI31_POS                                     RBA_REG_PSI5_UL(31)
#define RBA_REG_PSI5_RMICLR2_RMI31_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBICLR0_NBI0 (w) */
#define RBA_REG_PSI5_NBICLR0_NBI0_POS                                      RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_NBICLR0_NBI0_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBICLR0_NBI1 (w) */
#define RBA_REG_PSI5_NBICLR0_NBI1_POS                                      RBA_REG_PSI5_UL(1)
#define RBA_REG_PSI5_NBICLR0_NBI1_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBICLR0_NBI2 (w) */
#define RBA_REG_PSI5_NBICLR0_NBI2_POS                                      RBA_REG_PSI5_UL(2)
#define RBA_REG_PSI5_NBICLR0_NBI2_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBICLR0_NBI3 (w) */
#define RBA_REG_PSI5_NBICLR0_NBI3_POS                                      RBA_REG_PSI5_UL(3)
#define RBA_REG_PSI5_NBICLR0_NBI3_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBICLR0_NBI4 (w) */
#define RBA_REG_PSI5_NBICLR0_NBI4_POS                                      RBA_REG_PSI5_UL(4)
#define RBA_REG_PSI5_NBICLR0_NBI4_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBICLR0_NBI5 (w) */
#define RBA_REG_PSI5_NBICLR0_NBI5_POS                                      RBA_REG_PSI5_UL(5)
#define RBA_REG_PSI5_NBICLR0_NBI5_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBICLR0_NBI6 (w) */
#define RBA_REG_PSI5_NBICLR0_NBI6_POS                                      RBA_REG_PSI5_UL(6)
#define RBA_REG_PSI5_NBICLR0_NBI6_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBICLR0_NBI7 (w) */
#define RBA_REG_PSI5_NBICLR0_NBI7_POS                                      RBA_REG_PSI5_UL(7)
#define RBA_REG_PSI5_NBICLR0_NBI7_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBICLR0_NBI8 (w) */
#define RBA_REG_PSI5_NBICLR0_NBI8_POS                                      RBA_REG_PSI5_UL(8)
#define RBA_REG_PSI5_NBICLR0_NBI8_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBICLR0_NBI9 (w) */
#define RBA_REG_PSI5_NBICLR0_NBI9_POS                                      RBA_REG_PSI5_UL(9)
#define RBA_REG_PSI5_NBICLR0_NBI9_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBICLR0_NBI10 (w) */
#define RBA_REG_PSI5_NBICLR0_NBI10_POS                                     RBA_REG_PSI5_UL(10)
#define RBA_REG_PSI5_NBICLR0_NBI10_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBICLR0_NBI11 (w) */
#define RBA_REG_PSI5_NBICLR0_NBI11_POS                                     RBA_REG_PSI5_UL(11)
#define RBA_REG_PSI5_NBICLR0_NBI11_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBICLR0_NBI12 (w) */
#define RBA_REG_PSI5_NBICLR0_NBI12_POS                                     RBA_REG_PSI5_UL(12)
#define RBA_REG_PSI5_NBICLR0_NBI12_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBICLR0_NBI13 (w) */
#define RBA_REG_PSI5_NBICLR0_NBI13_POS                                     RBA_REG_PSI5_UL(13)
#define RBA_REG_PSI5_NBICLR0_NBI13_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBICLR0_NBI14 (w) */
#define RBA_REG_PSI5_NBICLR0_NBI14_POS                                     RBA_REG_PSI5_UL(14)
#define RBA_REG_PSI5_NBICLR0_NBI14_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBICLR0_NBI15 (w) */
#define RBA_REG_PSI5_NBICLR0_NBI15_POS                                     RBA_REG_PSI5_UL(15)
#define RBA_REG_PSI5_NBICLR0_NBI15_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBICLR0_NBI16 (w) */
#define RBA_REG_PSI5_NBICLR0_NBI16_POS                                     RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_NBICLR0_NBI16_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBICLR0_NBI17 (w) */
#define RBA_REG_PSI5_NBICLR0_NBI17_POS                                     RBA_REG_PSI5_UL(17)
#define RBA_REG_PSI5_NBICLR0_NBI17_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBICLR0_NBI18 (w) */
#define RBA_REG_PSI5_NBICLR0_NBI18_POS                                     RBA_REG_PSI5_UL(18)
#define RBA_REG_PSI5_NBICLR0_NBI18_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBICLR0_NBI19 (w) */
#define RBA_REG_PSI5_NBICLR0_NBI19_POS                                     RBA_REG_PSI5_UL(19)
#define RBA_REG_PSI5_NBICLR0_NBI19_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBICLR0_NBI20 (w) */
#define RBA_REG_PSI5_NBICLR0_NBI20_POS                                     RBA_REG_PSI5_UL(20)
#define RBA_REG_PSI5_NBICLR0_NBI20_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBICLR0_NBI21 (w) */
#define RBA_REG_PSI5_NBICLR0_NBI21_POS                                     RBA_REG_PSI5_UL(21)
#define RBA_REG_PSI5_NBICLR0_NBI21_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBICLR0_NBI22 (w) */
#define RBA_REG_PSI5_NBICLR0_NBI22_POS                                     RBA_REG_PSI5_UL(22)
#define RBA_REG_PSI5_NBICLR0_NBI22_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBICLR0_NBI23 (w) */
#define RBA_REG_PSI5_NBICLR0_NBI23_POS                                     RBA_REG_PSI5_UL(23)
#define RBA_REG_PSI5_NBICLR0_NBI23_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBICLR0_NBI24 (w) */
#define RBA_REG_PSI5_NBICLR0_NBI24_POS                                     RBA_REG_PSI5_UL(24)
#define RBA_REG_PSI5_NBICLR0_NBI24_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBICLR0_NBI25 (w) */
#define RBA_REG_PSI5_NBICLR0_NBI25_POS                                     RBA_REG_PSI5_UL(25)
#define RBA_REG_PSI5_NBICLR0_NBI25_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBICLR0_NBI26 (w) */
#define RBA_REG_PSI5_NBICLR0_NBI26_POS                                     RBA_REG_PSI5_UL(26)
#define RBA_REG_PSI5_NBICLR0_NBI26_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBICLR0_NBI27 (w) */
#define RBA_REG_PSI5_NBICLR0_NBI27_POS                                     RBA_REG_PSI5_UL(27)
#define RBA_REG_PSI5_NBICLR0_NBI27_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBICLR0_NBI28 (w) */
#define RBA_REG_PSI5_NBICLR0_NBI28_POS                                     RBA_REG_PSI5_UL(28)
#define RBA_REG_PSI5_NBICLR0_NBI28_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBICLR0_NBI29 (w) */
#define RBA_REG_PSI5_NBICLR0_NBI29_POS                                     RBA_REG_PSI5_UL(29)
#define RBA_REG_PSI5_NBICLR0_NBI29_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBICLR0_NBI30 (w) */
#define RBA_REG_PSI5_NBICLR0_NBI30_POS                                     RBA_REG_PSI5_UL(30)
#define RBA_REG_PSI5_NBICLR0_NBI30_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBICLR0_NBI31 (w) */
#define RBA_REG_PSI5_NBICLR0_NBI31_POS                                     RBA_REG_PSI5_UL(31)
#define RBA_REG_PSI5_NBICLR0_NBI31_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBICLR1_NBI0 (w) */
#define RBA_REG_PSI5_NBICLR1_NBI0_POS                                      RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_NBICLR1_NBI0_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBICLR1_NBI1 (w) */
#define RBA_REG_PSI5_NBICLR1_NBI1_POS                                      RBA_REG_PSI5_UL(1)
#define RBA_REG_PSI5_NBICLR1_NBI1_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBICLR1_NBI2 (w) */
#define RBA_REG_PSI5_NBICLR1_NBI2_POS                                      RBA_REG_PSI5_UL(2)
#define RBA_REG_PSI5_NBICLR1_NBI2_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBICLR1_NBI3 (w) */
#define RBA_REG_PSI5_NBICLR1_NBI3_POS                                      RBA_REG_PSI5_UL(3)
#define RBA_REG_PSI5_NBICLR1_NBI3_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBICLR1_NBI4 (w) */
#define RBA_REG_PSI5_NBICLR1_NBI4_POS                                      RBA_REG_PSI5_UL(4)
#define RBA_REG_PSI5_NBICLR1_NBI4_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBICLR1_NBI5 (w) */
#define RBA_REG_PSI5_NBICLR1_NBI5_POS                                      RBA_REG_PSI5_UL(5)
#define RBA_REG_PSI5_NBICLR1_NBI5_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBICLR1_NBI6 (w) */
#define RBA_REG_PSI5_NBICLR1_NBI6_POS                                      RBA_REG_PSI5_UL(6)
#define RBA_REG_PSI5_NBICLR1_NBI6_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBICLR1_NBI7 (w) */
#define RBA_REG_PSI5_NBICLR1_NBI7_POS                                      RBA_REG_PSI5_UL(7)
#define RBA_REG_PSI5_NBICLR1_NBI7_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBICLR1_NBI8 (w) */
#define RBA_REG_PSI5_NBICLR1_NBI8_POS                                      RBA_REG_PSI5_UL(8)
#define RBA_REG_PSI5_NBICLR1_NBI8_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBICLR1_NBI9 (w) */
#define RBA_REG_PSI5_NBICLR1_NBI9_POS                                      RBA_REG_PSI5_UL(9)
#define RBA_REG_PSI5_NBICLR1_NBI9_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBICLR1_NBI10 (w) */
#define RBA_REG_PSI5_NBICLR1_NBI10_POS                                     RBA_REG_PSI5_UL(10)
#define RBA_REG_PSI5_NBICLR1_NBI10_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBICLR1_NBI11 (w) */
#define RBA_REG_PSI5_NBICLR1_NBI11_POS                                     RBA_REG_PSI5_UL(11)
#define RBA_REG_PSI5_NBICLR1_NBI11_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBICLR1_NBI12 (w) */
#define RBA_REG_PSI5_NBICLR1_NBI12_POS                                     RBA_REG_PSI5_UL(12)
#define RBA_REG_PSI5_NBICLR1_NBI12_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBICLR1_NBI13 (w) */
#define RBA_REG_PSI5_NBICLR1_NBI13_POS                                     RBA_REG_PSI5_UL(13)
#define RBA_REG_PSI5_NBICLR1_NBI13_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBICLR1_NBI14 (w) */
#define RBA_REG_PSI5_NBICLR1_NBI14_POS                                     RBA_REG_PSI5_UL(14)
#define RBA_REG_PSI5_NBICLR1_NBI14_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBICLR1_NBI15 (w) */
#define RBA_REG_PSI5_NBICLR1_NBI15_POS                                     RBA_REG_PSI5_UL(15)
#define RBA_REG_PSI5_NBICLR1_NBI15_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBICLR1_NBI16 (w) */
#define RBA_REG_PSI5_NBICLR1_NBI16_POS                                     RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_NBICLR1_NBI16_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBICLR1_NBI17 (w) */
#define RBA_REG_PSI5_NBICLR1_NBI17_POS                                     RBA_REG_PSI5_UL(17)
#define RBA_REG_PSI5_NBICLR1_NBI17_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBICLR1_NBI18 (w) */
#define RBA_REG_PSI5_NBICLR1_NBI18_POS                                     RBA_REG_PSI5_UL(18)
#define RBA_REG_PSI5_NBICLR1_NBI18_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBICLR1_NBI19 (w) */
#define RBA_REG_PSI5_NBICLR1_NBI19_POS                                     RBA_REG_PSI5_UL(19)
#define RBA_REG_PSI5_NBICLR1_NBI19_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBICLR1_NBI20 (w) */
#define RBA_REG_PSI5_NBICLR1_NBI20_POS                                     RBA_REG_PSI5_UL(20)
#define RBA_REG_PSI5_NBICLR1_NBI20_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBICLR1_NBI21 (w) */
#define RBA_REG_PSI5_NBICLR1_NBI21_POS                                     RBA_REG_PSI5_UL(21)
#define RBA_REG_PSI5_NBICLR1_NBI21_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBICLR1_NBI22 (w) */
#define RBA_REG_PSI5_NBICLR1_NBI22_POS                                     RBA_REG_PSI5_UL(22)
#define RBA_REG_PSI5_NBICLR1_NBI22_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBICLR1_NBI23 (w) */
#define RBA_REG_PSI5_NBICLR1_NBI23_POS                                     RBA_REG_PSI5_UL(23)
#define RBA_REG_PSI5_NBICLR1_NBI23_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBICLR1_NBI24 (w) */
#define RBA_REG_PSI5_NBICLR1_NBI24_POS                                     RBA_REG_PSI5_UL(24)
#define RBA_REG_PSI5_NBICLR1_NBI24_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBICLR1_NBI25 (w) */
#define RBA_REG_PSI5_NBICLR1_NBI25_POS                                     RBA_REG_PSI5_UL(25)
#define RBA_REG_PSI5_NBICLR1_NBI25_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBICLR1_NBI26 (w) */
#define RBA_REG_PSI5_NBICLR1_NBI26_POS                                     RBA_REG_PSI5_UL(26)
#define RBA_REG_PSI5_NBICLR1_NBI26_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBICLR1_NBI27 (w) */
#define RBA_REG_PSI5_NBICLR1_NBI27_POS                                     RBA_REG_PSI5_UL(27)
#define RBA_REG_PSI5_NBICLR1_NBI27_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBICLR1_NBI28 (w) */
#define RBA_REG_PSI5_NBICLR1_NBI28_POS                                     RBA_REG_PSI5_UL(28)
#define RBA_REG_PSI5_NBICLR1_NBI28_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBICLR1_NBI29 (w) */
#define RBA_REG_PSI5_NBICLR1_NBI29_POS                                     RBA_REG_PSI5_UL(29)
#define RBA_REG_PSI5_NBICLR1_NBI29_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBICLR1_NBI30 (w) */
#define RBA_REG_PSI5_NBICLR1_NBI30_POS                                     RBA_REG_PSI5_UL(30)
#define RBA_REG_PSI5_NBICLR1_NBI30_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBICLR1_NBI31 (w) */
#define RBA_REG_PSI5_NBICLR1_NBI31_POS                                     RBA_REG_PSI5_UL(31)
#define RBA_REG_PSI5_NBICLR1_NBI31_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBICLR2_NBI0 (w) */
#define RBA_REG_PSI5_NBICLR2_NBI0_POS                                      RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_NBICLR2_NBI0_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBICLR2_NBI1 (w) */
#define RBA_REG_PSI5_NBICLR2_NBI1_POS                                      RBA_REG_PSI5_UL(1)
#define RBA_REG_PSI5_NBICLR2_NBI1_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBICLR2_NBI2 (w) */
#define RBA_REG_PSI5_NBICLR2_NBI2_POS                                      RBA_REG_PSI5_UL(2)
#define RBA_REG_PSI5_NBICLR2_NBI2_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBICLR2_NBI3 (w) */
#define RBA_REG_PSI5_NBICLR2_NBI3_POS                                      RBA_REG_PSI5_UL(3)
#define RBA_REG_PSI5_NBICLR2_NBI3_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBICLR2_NBI4 (w) */
#define RBA_REG_PSI5_NBICLR2_NBI4_POS                                      RBA_REG_PSI5_UL(4)
#define RBA_REG_PSI5_NBICLR2_NBI4_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBICLR2_NBI5 (w) */
#define RBA_REG_PSI5_NBICLR2_NBI5_POS                                      RBA_REG_PSI5_UL(5)
#define RBA_REG_PSI5_NBICLR2_NBI5_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBICLR2_NBI6 (w) */
#define RBA_REG_PSI5_NBICLR2_NBI6_POS                                      RBA_REG_PSI5_UL(6)
#define RBA_REG_PSI5_NBICLR2_NBI6_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBICLR2_NBI7 (w) */
#define RBA_REG_PSI5_NBICLR2_NBI7_POS                                      RBA_REG_PSI5_UL(7)
#define RBA_REG_PSI5_NBICLR2_NBI7_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBICLR2_NBI8 (w) */
#define RBA_REG_PSI5_NBICLR2_NBI8_POS                                      RBA_REG_PSI5_UL(8)
#define RBA_REG_PSI5_NBICLR2_NBI8_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBICLR2_NBI9 (w) */
#define RBA_REG_PSI5_NBICLR2_NBI9_POS                                      RBA_REG_PSI5_UL(9)
#define RBA_REG_PSI5_NBICLR2_NBI9_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBICLR2_NBI10 (w) */
#define RBA_REG_PSI5_NBICLR2_NBI10_POS                                     RBA_REG_PSI5_UL(10)
#define RBA_REG_PSI5_NBICLR2_NBI10_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBICLR2_NBI11 (w) */
#define RBA_REG_PSI5_NBICLR2_NBI11_POS                                     RBA_REG_PSI5_UL(11)
#define RBA_REG_PSI5_NBICLR2_NBI11_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBICLR2_NBI12 (w) */
#define RBA_REG_PSI5_NBICLR2_NBI12_POS                                     RBA_REG_PSI5_UL(12)
#define RBA_REG_PSI5_NBICLR2_NBI12_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBICLR2_NBI13 (w) */
#define RBA_REG_PSI5_NBICLR2_NBI13_POS                                     RBA_REG_PSI5_UL(13)
#define RBA_REG_PSI5_NBICLR2_NBI13_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBICLR2_NBI14 (w) */
#define RBA_REG_PSI5_NBICLR2_NBI14_POS                                     RBA_REG_PSI5_UL(14)
#define RBA_REG_PSI5_NBICLR2_NBI14_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBICLR2_NBI15 (w) */
#define RBA_REG_PSI5_NBICLR2_NBI15_POS                                     RBA_REG_PSI5_UL(15)
#define RBA_REG_PSI5_NBICLR2_NBI15_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBICLR2_NBI16 (w) */
#define RBA_REG_PSI5_NBICLR2_NBI16_POS                                     RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_NBICLR2_NBI16_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBICLR2_NBI17 (w) */
#define RBA_REG_PSI5_NBICLR2_NBI17_POS                                     RBA_REG_PSI5_UL(17)
#define RBA_REG_PSI5_NBICLR2_NBI17_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBICLR2_NBI18 (w) */
#define RBA_REG_PSI5_NBICLR2_NBI18_POS                                     RBA_REG_PSI5_UL(18)
#define RBA_REG_PSI5_NBICLR2_NBI18_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBICLR2_NBI19 (w) */
#define RBA_REG_PSI5_NBICLR2_NBI19_POS                                     RBA_REG_PSI5_UL(19)
#define RBA_REG_PSI5_NBICLR2_NBI19_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBICLR2_NBI20 (w) */
#define RBA_REG_PSI5_NBICLR2_NBI20_POS                                     RBA_REG_PSI5_UL(20)
#define RBA_REG_PSI5_NBICLR2_NBI20_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBICLR2_NBI21 (w) */
#define RBA_REG_PSI5_NBICLR2_NBI21_POS                                     RBA_REG_PSI5_UL(21)
#define RBA_REG_PSI5_NBICLR2_NBI21_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBICLR2_NBI22 (w) */
#define RBA_REG_PSI5_NBICLR2_NBI22_POS                                     RBA_REG_PSI5_UL(22)
#define RBA_REG_PSI5_NBICLR2_NBI22_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBICLR2_NBI23 (w) */
#define RBA_REG_PSI5_NBICLR2_NBI23_POS                                     RBA_REG_PSI5_UL(23)
#define RBA_REG_PSI5_NBICLR2_NBI23_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBICLR2_NBI24 (w) */
#define RBA_REG_PSI5_NBICLR2_NBI24_POS                                     RBA_REG_PSI5_UL(24)
#define RBA_REG_PSI5_NBICLR2_NBI24_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBICLR2_NBI25 (w) */
#define RBA_REG_PSI5_NBICLR2_NBI25_POS                                     RBA_REG_PSI5_UL(25)
#define RBA_REG_PSI5_NBICLR2_NBI25_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBICLR2_NBI26 (w) */
#define RBA_REG_PSI5_NBICLR2_NBI26_POS                                     RBA_REG_PSI5_UL(26)
#define RBA_REG_PSI5_NBICLR2_NBI26_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBICLR2_NBI27 (w) */
#define RBA_REG_PSI5_NBICLR2_NBI27_POS                                     RBA_REG_PSI5_UL(27)
#define RBA_REG_PSI5_NBICLR2_NBI27_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBICLR2_NBI28 (w) */
#define RBA_REG_PSI5_NBICLR2_NBI28_POS                                     RBA_REG_PSI5_UL(28)
#define RBA_REG_PSI5_NBICLR2_NBI28_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBICLR2_NBI29 (w) */
#define RBA_REG_PSI5_NBICLR2_NBI29_POS                                     RBA_REG_PSI5_UL(29)
#define RBA_REG_PSI5_NBICLR2_NBI29_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBICLR2_NBI30 (w) */
#define RBA_REG_PSI5_NBICLR2_NBI30_POS                                     RBA_REG_PSI5_UL(30)
#define RBA_REG_PSI5_NBICLR2_NBI30_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NBICLR2_NBI31 (w) */
#define RBA_REG_PSI5_NBICLR2_NBI31_POS                                     RBA_REG_PSI5_UL(31)
#define RBA_REG_PSI5_NBICLR2_NBI31_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEICLR0_TEI0 (w) */
#define RBA_REG_PSI5_TEICLR0_TEI0_POS                                      RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_TEICLR0_TEI0_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEICLR0_TEI1 (w) */
#define RBA_REG_PSI5_TEICLR0_TEI1_POS                                      RBA_REG_PSI5_UL(1)
#define RBA_REG_PSI5_TEICLR0_TEI1_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEICLR0_TEI2 (w) */
#define RBA_REG_PSI5_TEICLR0_TEI2_POS                                      RBA_REG_PSI5_UL(2)
#define RBA_REG_PSI5_TEICLR0_TEI2_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEICLR0_TEI3 (w) */
#define RBA_REG_PSI5_TEICLR0_TEI3_POS                                      RBA_REG_PSI5_UL(3)
#define RBA_REG_PSI5_TEICLR0_TEI3_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEICLR0_TEI4 (w) */
#define RBA_REG_PSI5_TEICLR0_TEI4_POS                                      RBA_REG_PSI5_UL(4)
#define RBA_REG_PSI5_TEICLR0_TEI4_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEICLR0_TEI5 (w) */
#define RBA_REG_PSI5_TEICLR0_TEI5_POS                                      RBA_REG_PSI5_UL(5)
#define RBA_REG_PSI5_TEICLR0_TEI5_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEICLR0_TEI6 (w) */
#define RBA_REG_PSI5_TEICLR0_TEI6_POS                                      RBA_REG_PSI5_UL(6)
#define RBA_REG_PSI5_TEICLR0_TEI6_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEICLR0_TEI7 (w) */
#define RBA_REG_PSI5_TEICLR0_TEI7_POS                                      RBA_REG_PSI5_UL(7)
#define RBA_REG_PSI5_TEICLR0_TEI7_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEICLR0_TEI8 (w) */
#define RBA_REG_PSI5_TEICLR0_TEI8_POS                                      RBA_REG_PSI5_UL(8)
#define RBA_REG_PSI5_TEICLR0_TEI8_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEICLR0_TEI9 (w) */
#define RBA_REG_PSI5_TEICLR0_TEI9_POS                                      RBA_REG_PSI5_UL(9)
#define RBA_REG_PSI5_TEICLR0_TEI9_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEICLR0_TEI10 (w) */
#define RBA_REG_PSI5_TEICLR0_TEI10_POS                                     RBA_REG_PSI5_UL(10)
#define RBA_REG_PSI5_TEICLR0_TEI10_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEICLR0_TEI11 (w) */
#define RBA_REG_PSI5_TEICLR0_TEI11_POS                                     RBA_REG_PSI5_UL(11)
#define RBA_REG_PSI5_TEICLR0_TEI11_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEICLR0_TEI12 (w) */
#define RBA_REG_PSI5_TEICLR0_TEI12_POS                                     RBA_REG_PSI5_UL(12)
#define RBA_REG_PSI5_TEICLR0_TEI12_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEICLR0_TEI13 (w) */
#define RBA_REG_PSI5_TEICLR0_TEI13_POS                                     RBA_REG_PSI5_UL(13)
#define RBA_REG_PSI5_TEICLR0_TEI13_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEICLR0_TEI14 (w) */
#define RBA_REG_PSI5_TEICLR0_TEI14_POS                                     RBA_REG_PSI5_UL(14)
#define RBA_REG_PSI5_TEICLR0_TEI14_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEICLR0_TEI15 (w) */
#define RBA_REG_PSI5_TEICLR0_TEI15_POS                                     RBA_REG_PSI5_UL(15)
#define RBA_REG_PSI5_TEICLR0_TEI15_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEICLR0_TEI16 (w) */
#define RBA_REG_PSI5_TEICLR0_TEI16_POS                                     RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_TEICLR0_TEI16_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEICLR0_TEI17 (w) */
#define RBA_REG_PSI5_TEICLR0_TEI17_POS                                     RBA_REG_PSI5_UL(17)
#define RBA_REG_PSI5_TEICLR0_TEI17_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEICLR0_TEI18 (w) */
#define RBA_REG_PSI5_TEICLR0_TEI18_POS                                     RBA_REG_PSI5_UL(18)
#define RBA_REG_PSI5_TEICLR0_TEI18_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEICLR0_TEI19 (w) */
#define RBA_REG_PSI5_TEICLR0_TEI19_POS                                     RBA_REG_PSI5_UL(19)
#define RBA_REG_PSI5_TEICLR0_TEI19_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEICLR0_TEI20 (w) */
#define RBA_REG_PSI5_TEICLR0_TEI20_POS                                     RBA_REG_PSI5_UL(20)
#define RBA_REG_PSI5_TEICLR0_TEI20_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEICLR0_TEI21 (w) */
#define RBA_REG_PSI5_TEICLR0_TEI21_POS                                     RBA_REG_PSI5_UL(21)
#define RBA_REG_PSI5_TEICLR0_TEI21_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEICLR0_TEI22 (w) */
#define RBA_REG_PSI5_TEICLR0_TEI22_POS                                     RBA_REG_PSI5_UL(22)
#define RBA_REG_PSI5_TEICLR0_TEI22_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEICLR0_TEI23 (w) */
#define RBA_REG_PSI5_TEICLR0_TEI23_POS                                     RBA_REG_PSI5_UL(23)
#define RBA_REG_PSI5_TEICLR0_TEI23_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEICLR0_TEI24 (w) */
#define RBA_REG_PSI5_TEICLR0_TEI24_POS                                     RBA_REG_PSI5_UL(24)
#define RBA_REG_PSI5_TEICLR0_TEI24_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEICLR0_TEI25 (w) */
#define RBA_REG_PSI5_TEICLR0_TEI25_POS                                     RBA_REG_PSI5_UL(25)
#define RBA_REG_PSI5_TEICLR0_TEI25_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEICLR0_TEI26 (w) */
#define RBA_REG_PSI5_TEICLR0_TEI26_POS                                     RBA_REG_PSI5_UL(26)
#define RBA_REG_PSI5_TEICLR0_TEI26_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEICLR0_TEI27 (w) */
#define RBA_REG_PSI5_TEICLR0_TEI27_POS                                     RBA_REG_PSI5_UL(27)
#define RBA_REG_PSI5_TEICLR0_TEI27_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEICLR0_TEI28 (w) */
#define RBA_REG_PSI5_TEICLR0_TEI28_POS                                     RBA_REG_PSI5_UL(28)
#define RBA_REG_PSI5_TEICLR0_TEI28_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEICLR0_TEI29 (w) */
#define RBA_REG_PSI5_TEICLR0_TEI29_POS                                     RBA_REG_PSI5_UL(29)
#define RBA_REG_PSI5_TEICLR0_TEI29_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEICLR0_TEI30 (w) */
#define RBA_REG_PSI5_TEICLR0_TEI30_POS                                     RBA_REG_PSI5_UL(30)
#define RBA_REG_PSI5_TEICLR0_TEI30_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEICLR0_TEI31 (w) */
#define RBA_REG_PSI5_TEICLR0_TEI31_POS                                     RBA_REG_PSI5_UL(31)
#define RBA_REG_PSI5_TEICLR0_TEI31_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEICLR1_TEI0 (w) */
#define RBA_REG_PSI5_TEICLR1_TEI0_POS                                      RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_TEICLR1_TEI0_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEICLR1_TEI1 (w) */
#define RBA_REG_PSI5_TEICLR1_TEI1_POS                                      RBA_REG_PSI5_UL(1)
#define RBA_REG_PSI5_TEICLR1_TEI1_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEICLR1_TEI2 (w) */
#define RBA_REG_PSI5_TEICLR1_TEI2_POS                                      RBA_REG_PSI5_UL(2)
#define RBA_REG_PSI5_TEICLR1_TEI2_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEICLR1_TEI3 (w) */
#define RBA_REG_PSI5_TEICLR1_TEI3_POS                                      RBA_REG_PSI5_UL(3)
#define RBA_REG_PSI5_TEICLR1_TEI3_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEICLR1_TEI4 (w) */
#define RBA_REG_PSI5_TEICLR1_TEI4_POS                                      RBA_REG_PSI5_UL(4)
#define RBA_REG_PSI5_TEICLR1_TEI4_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEICLR1_TEI5 (w) */
#define RBA_REG_PSI5_TEICLR1_TEI5_POS                                      RBA_REG_PSI5_UL(5)
#define RBA_REG_PSI5_TEICLR1_TEI5_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEICLR1_TEI6 (w) */
#define RBA_REG_PSI5_TEICLR1_TEI6_POS                                      RBA_REG_PSI5_UL(6)
#define RBA_REG_PSI5_TEICLR1_TEI6_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEICLR1_TEI7 (w) */
#define RBA_REG_PSI5_TEICLR1_TEI7_POS                                      RBA_REG_PSI5_UL(7)
#define RBA_REG_PSI5_TEICLR1_TEI7_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEICLR1_TEI8 (w) */
#define RBA_REG_PSI5_TEICLR1_TEI8_POS                                      RBA_REG_PSI5_UL(8)
#define RBA_REG_PSI5_TEICLR1_TEI8_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEICLR1_TEI9 (w) */
#define RBA_REG_PSI5_TEICLR1_TEI9_POS                                      RBA_REG_PSI5_UL(9)
#define RBA_REG_PSI5_TEICLR1_TEI9_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEICLR1_TEI10 (w) */
#define RBA_REG_PSI5_TEICLR1_TEI10_POS                                     RBA_REG_PSI5_UL(10)
#define RBA_REG_PSI5_TEICLR1_TEI10_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEICLR1_TEI11 (w) */
#define RBA_REG_PSI5_TEICLR1_TEI11_POS                                     RBA_REG_PSI5_UL(11)
#define RBA_REG_PSI5_TEICLR1_TEI11_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEICLR1_TEI12 (w) */
#define RBA_REG_PSI5_TEICLR1_TEI12_POS                                     RBA_REG_PSI5_UL(12)
#define RBA_REG_PSI5_TEICLR1_TEI12_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEICLR1_TEI13 (w) */
#define RBA_REG_PSI5_TEICLR1_TEI13_POS                                     RBA_REG_PSI5_UL(13)
#define RBA_REG_PSI5_TEICLR1_TEI13_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEICLR1_TEI14 (w) */
#define RBA_REG_PSI5_TEICLR1_TEI14_POS                                     RBA_REG_PSI5_UL(14)
#define RBA_REG_PSI5_TEICLR1_TEI14_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEICLR1_TEI15 (w) */
#define RBA_REG_PSI5_TEICLR1_TEI15_POS                                     RBA_REG_PSI5_UL(15)
#define RBA_REG_PSI5_TEICLR1_TEI15_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEICLR1_TEI16 (w) */
#define RBA_REG_PSI5_TEICLR1_TEI16_POS                                     RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_TEICLR1_TEI16_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEICLR1_TEI17 (w) */
#define RBA_REG_PSI5_TEICLR1_TEI17_POS                                     RBA_REG_PSI5_UL(17)
#define RBA_REG_PSI5_TEICLR1_TEI17_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEICLR1_TEI18 (w) */
#define RBA_REG_PSI5_TEICLR1_TEI18_POS                                     RBA_REG_PSI5_UL(18)
#define RBA_REG_PSI5_TEICLR1_TEI18_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEICLR1_TEI19 (w) */
#define RBA_REG_PSI5_TEICLR1_TEI19_POS                                     RBA_REG_PSI5_UL(19)
#define RBA_REG_PSI5_TEICLR1_TEI19_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEICLR1_TEI20 (w) */
#define RBA_REG_PSI5_TEICLR1_TEI20_POS                                     RBA_REG_PSI5_UL(20)
#define RBA_REG_PSI5_TEICLR1_TEI20_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEICLR1_TEI21 (w) */
#define RBA_REG_PSI5_TEICLR1_TEI21_POS                                     RBA_REG_PSI5_UL(21)
#define RBA_REG_PSI5_TEICLR1_TEI21_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEICLR1_TEI22 (w) */
#define RBA_REG_PSI5_TEICLR1_TEI22_POS                                     RBA_REG_PSI5_UL(22)
#define RBA_REG_PSI5_TEICLR1_TEI22_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEICLR1_TEI23 (w) */
#define RBA_REG_PSI5_TEICLR1_TEI23_POS                                     RBA_REG_PSI5_UL(23)
#define RBA_REG_PSI5_TEICLR1_TEI23_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEICLR1_TEI24 (w) */
#define RBA_REG_PSI5_TEICLR1_TEI24_POS                                     RBA_REG_PSI5_UL(24)
#define RBA_REG_PSI5_TEICLR1_TEI24_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEICLR1_TEI25 (w) */
#define RBA_REG_PSI5_TEICLR1_TEI25_POS                                     RBA_REG_PSI5_UL(25)
#define RBA_REG_PSI5_TEICLR1_TEI25_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEICLR1_TEI26 (w) */
#define RBA_REG_PSI5_TEICLR1_TEI26_POS                                     RBA_REG_PSI5_UL(26)
#define RBA_REG_PSI5_TEICLR1_TEI26_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEICLR1_TEI27 (w) */
#define RBA_REG_PSI5_TEICLR1_TEI27_POS                                     RBA_REG_PSI5_UL(27)
#define RBA_REG_PSI5_TEICLR1_TEI27_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEICLR1_TEI28 (w) */
#define RBA_REG_PSI5_TEICLR1_TEI28_POS                                     RBA_REG_PSI5_UL(28)
#define RBA_REG_PSI5_TEICLR1_TEI28_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEICLR1_TEI29 (w) */
#define RBA_REG_PSI5_TEICLR1_TEI29_POS                                     RBA_REG_PSI5_UL(29)
#define RBA_REG_PSI5_TEICLR1_TEI29_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEICLR1_TEI30 (w) */
#define RBA_REG_PSI5_TEICLR1_TEI30_POS                                     RBA_REG_PSI5_UL(30)
#define RBA_REG_PSI5_TEICLR1_TEI30_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEICLR1_TEI31 (w) */
#define RBA_REG_PSI5_TEICLR1_TEI31_POS                                     RBA_REG_PSI5_UL(31)
#define RBA_REG_PSI5_TEICLR1_TEI31_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEICLR2_TEI0 (w) */
#define RBA_REG_PSI5_TEICLR2_TEI0_POS                                      RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_TEICLR2_TEI0_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEICLR2_TEI1 (w) */
#define RBA_REG_PSI5_TEICLR2_TEI1_POS                                      RBA_REG_PSI5_UL(1)
#define RBA_REG_PSI5_TEICLR2_TEI1_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEICLR2_TEI2 (w) */
#define RBA_REG_PSI5_TEICLR2_TEI2_POS                                      RBA_REG_PSI5_UL(2)
#define RBA_REG_PSI5_TEICLR2_TEI2_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEICLR2_TEI3 (w) */
#define RBA_REG_PSI5_TEICLR2_TEI3_POS                                      RBA_REG_PSI5_UL(3)
#define RBA_REG_PSI5_TEICLR2_TEI3_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEICLR2_TEI4 (w) */
#define RBA_REG_PSI5_TEICLR2_TEI4_POS                                      RBA_REG_PSI5_UL(4)
#define RBA_REG_PSI5_TEICLR2_TEI4_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEICLR2_TEI5 (w) */
#define RBA_REG_PSI5_TEICLR2_TEI5_POS                                      RBA_REG_PSI5_UL(5)
#define RBA_REG_PSI5_TEICLR2_TEI5_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEICLR2_TEI6 (w) */
#define RBA_REG_PSI5_TEICLR2_TEI6_POS                                      RBA_REG_PSI5_UL(6)
#define RBA_REG_PSI5_TEICLR2_TEI6_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEICLR2_TEI7 (w) */
#define RBA_REG_PSI5_TEICLR2_TEI7_POS                                      RBA_REG_PSI5_UL(7)
#define RBA_REG_PSI5_TEICLR2_TEI7_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEICLR2_TEI8 (w) */
#define RBA_REG_PSI5_TEICLR2_TEI8_POS                                      RBA_REG_PSI5_UL(8)
#define RBA_REG_PSI5_TEICLR2_TEI8_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEICLR2_TEI9 (w) */
#define RBA_REG_PSI5_TEICLR2_TEI9_POS                                      RBA_REG_PSI5_UL(9)
#define RBA_REG_PSI5_TEICLR2_TEI9_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEICLR2_TEI10 (w) */
#define RBA_REG_PSI5_TEICLR2_TEI10_POS                                     RBA_REG_PSI5_UL(10)
#define RBA_REG_PSI5_TEICLR2_TEI10_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEICLR2_TEI11 (w) */
#define RBA_REG_PSI5_TEICLR2_TEI11_POS                                     RBA_REG_PSI5_UL(11)
#define RBA_REG_PSI5_TEICLR2_TEI11_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEICLR2_TEI12 (w) */
#define RBA_REG_PSI5_TEICLR2_TEI12_POS                                     RBA_REG_PSI5_UL(12)
#define RBA_REG_PSI5_TEICLR2_TEI12_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEICLR2_TEI13 (w) */
#define RBA_REG_PSI5_TEICLR2_TEI13_POS                                     RBA_REG_PSI5_UL(13)
#define RBA_REG_PSI5_TEICLR2_TEI13_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEICLR2_TEI14 (w) */
#define RBA_REG_PSI5_TEICLR2_TEI14_POS                                     RBA_REG_PSI5_UL(14)
#define RBA_REG_PSI5_TEICLR2_TEI14_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEICLR2_TEI15 (w) */
#define RBA_REG_PSI5_TEICLR2_TEI15_POS                                     RBA_REG_PSI5_UL(15)
#define RBA_REG_PSI5_TEICLR2_TEI15_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEICLR2_TEI16 (w) */
#define RBA_REG_PSI5_TEICLR2_TEI16_POS                                     RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_TEICLR2_TEI16_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEICLR2_TEI17 (w) */
#define RBA_REG_PSI5_TEICLR2_TEI17_POS                                     RBA_REG_PSI5_UL(17)
#define RBA_REG_PSI5_TEICLR2_TEI17_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEICLR2_TEI18 (w) */
#define RBA_REG_PSI5_TEICLR2_TEI18_POS                                     RBA_REG_PSI5_UL(18)
#define RBA_REG_PSI5_TEICLR2_TEI18_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEICLR2_TEI19 (w) */
#define RBA_REG_PSI5_TEICLR2_TEI19_POS                                     RBA_REG_PSI5_UL(19)
#define RBA_REG_PSI5_TEICLR2_TEI19_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEICLR2_TEI20 (w) */
#define RBA_REG_PSI5_TEICLR2_TEI20_POS                                     RBA_REG_PSI5_UL(20)
#define RBA_REG_PSI5_TEICLR2_TEI20_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEICLR2_TEI21 (w) */
#define RBA_REG_PSI5_TEICLR2_TEI21_POS                                     RBA_REG_PSI5_UL(21)
#define RBA_REG_PSI5_TEICLR2_TEI21_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEICLR2_TEI22 (w) */
#define RBA_REG_PSI5_TEICLR2_TEI22_POS                                     RBA_REG_PSI5_UL(22)
#define RBA_REG_PSI5_TEICLR2_TEI22_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEICLR2_TEI23 (w) */
#define RBA_REG_PSI5_TEICLR2_TEI23_POS                                     RBA_REG_PSI5_UL(23)
#define RBA_REG_PSI5_TEICLR2_TEI23_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEICLR2_TEI24 (w) */
#define RBA_REG_PSI5_TEICLR2_TEI24_POS                                     RBA_REG_PSI5_UL(24)
#define RBA_REG_PSI5_TEICLR2_TEI24_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEICLR2_TEI25 (w) */
#define RBA_REG_PSI5_TEICLR2_TEI25_POS                                     RBA_REG_PSI5_UL(25)
#define RBA_REG_PSI5_TEICLR2_TEI25_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEICLR2_TEI26 (w) */
#define RBA_REG_PSI5_TEICLR2_TEI26_POS                                     RBA_REG_PSI5_UL(26)
#define RBA_REG_PSI5_TEICLR2_TEI26_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEICLR2_TEI27 (w) */
#define RBA_REG_PSI5_TEICLR2_TEI27_POS                                     RBA_REG_PSI5_UL(27)
#define RBA_REG_PSI5_TEICLR2_TEI27_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEICLR2_TEI28 (w) */
#define RBA_REG_PSI5_TEICLR2_TEI28_POS                                     RBA_REG_PSI5_UL(28)
#define RBA_REG_PSI5_TEICLR2_TEI28_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEICLR2_TEI29 (w) */
#define RBA_REG_PSI5_TEICLR2_TEI29_POS                                     RBA_REG_PSI5_UL(29)
#define RBA_REG_PSI5_TEICLR2_TEI29_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEICLR2_TEI30 (w) */
#define RBA_REG_PSI5_TEICLR2_TEI30_POS                                     RBA_REG_PSI5_UL(30)
#define RBA_REG_PSI5_TEICLR2_TEI30_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_TEICLR2_TEI31 (w) */
#define RBA_REG_PSI5_TEICLR2_TEI31_POS                                     RBA_REG_PSI5_UL(31)
#define RBA_REG_PSI5_TEICLR2_TEI31_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCICLR0_CRCI0 (w) */
#define RBA_REG_PSI5_CRCICLR0_CRCI0_POS                                    RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_CRCICLR0_CRCI0_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCICLR0_CRCI1 (w) */
#define RBA_REG_PSI5_CRCICLR0_CRCI1_POS                                    RBA_REG_PSI5_UL(1)
#define RBA_REG_PSI5_CRCICLR0_CRCI1_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCICLR0_CRCI2 (w) */
#define RBA_REG_PSI5_CRCICLR0_CRCI2_POS                                    RBA_REG_PSI5_UL(2)
#define RBA_REG_PSI5_CRCICLR0_CRCI2_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCICLR0_CRCI3 (w) */
#define RBA_REG_PSI5_CRCICLR0_CRCI3_POS                                    RBA_REG_PSI5_UL(3)
#define RBA_REG_PSI5_CRCICLR0_CRCI3_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCICLR0_CRCI4 (w) */
#define RBA_REG_PSI5_CRCICLR0_CRCI4_POS                                    RBA_REG_PSI5_UL(4)
#define RBA_REG_PSI5_CRCICLR0_CRCI4_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCICLR0_CRCI5 (w) */
#define RBA_REG_PSI5_CRCICLR0_CRCI5_POS                                    RBA_REG_PSI5_UL(5)
#define RBA_REG_PSI5_CRCICLR0_CRCI5_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCICLR0_CRCI6 (w) */
#define RBA_REG_PSI5_CRCICLR0_CRCI6_POS                                    RBA_REG_PSI5_UL(6)
#define RBA_REG_PSI5_CRCICLR0_CRCI6_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCICLR0_CRCI7 (w) */
#define RBA_REG_PSI5_CRCICLR0_CRCI7_POS                                    RBA_REG_PSI5_UL(7)
#define RBA_REG_PSI5_CRCICLR0_CRCI7_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCICLR0_CRCI8 (w) */
#define RBA_REG_PSI5_CRCICLR0_CRCI8_POS                                    RBA_REG_PSI5_UL(8)
#define RBA_REG_PSI5_CRCICLR0_CRCI8_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCICLR0_CRCI9 (w) */
#define RBA_REG_PSI5_CRCICLR0_CRCI9_POS                                    RBA_REG_PSI5_UL(9)
#define RBA_REG_PSI5_CRCICLR0_CRCI9_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCICLR0_CRCI10 (w) */
#define RBA_REG_PSI5_CRCICLR0_CRCI10_POS                                   RBA_REG_PSI5_UL(10)
#define RBA_REG_PSI5_CRCICLR0_CRCI10_LEN                                   RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCICLR0_CRCI11 (w) */
#define RBA_REG_PSI5_CRCICLR0_CRCI11_POS                                   RBA_REG_PSI5_UL(11)
#define RBA_REG_PSI5_CRCICLR0_CRCI11_LEN                                   RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCICLR0_CRCI12 (w) */
#define RBA_REG_PSI5_CRCICLR0_CRCI12_POS                                   RBA_REG_PSI5_UL(12)
#define RBA_REG_PSI5_CRCICLR0_CRCI12_LEN                                   RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCICLR0_CRCI13 (w) */
#define RBA_REG_PSI5_CRCICLR0_CRCI13_POS                                   RBA_REG_PSI5_UL(13)
#define RBA_REG_PSI5_CRCICLR0_CRCI13_LEN                                   RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCICLR0_CRCI14 (w) */
#define RBA_REG_PSI5_CRCICLR0_CRCI14_POS                                   RBA_REG_PSI5_UL(14)
#define RBA_REG_PSI5_CRCICLR0_CRCI14_LEN                                   RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCICLR0_CRCI15 (w) */
#define RBA_REG_PSI5_CRCICLR0_CRCI15_POS                                   RBA_REG_PSI5_UL(15)
#define RBA_REG_PSI5_CRCICLR0_CRCI15_LEN                                   RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCICLR0_CRCI16 (w) */
#define RBA_REG_PSI5_CRCICLR0_CRCI16_POS                                   RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_CRCICLR0_CRCI16_LEN                                   RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCICLR0_CRCI17 (w) */
#define RBA_REG_PSI5_CRCICLR0_CRCI17_POS                                   RBA_REG_PSI5_UL(17)
#define RBA_REG_PSI5_CRCICLR0_CRCI17_LEN                                   RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCICLR0_CRCI18 (w) */
#define RBA_REG_PSI5_CRCICLR0_CRCI18_POS                                   RBA_REG_PSI5_UL(18)
#define RBA_REG_PSI5_CRCICLR0_CRCI18_LEN                                   RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCICLR0_CRCI19 (w) */
#define RBA_REG_PSI5_CRCICLR0_CRCI19_POS                                   RBA_REG_PSI5_UL(19)
#define RBA_REG_PSI5_CRCICLR0_CRCI19_LEN                                   RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCICLR0_CRCI20 (w) */
#define RBA_REG_PSI5_CRCICLR0_CRCI20_POS                                   RBA_REG_PSI5_UL(20)
#define RBA_REG_PSI5_CRCICLR0_CRCI20_LEN                                   RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCICLR0_CRCI21 (w) */
#define RBA_REG_PSI5_CRCICLR0_CRCI21_POS                                   RBA_REG_PSI5_UL(21)
#define RBA_REG_PSI5_CRCICLR0_CRCI21_LEN                                   RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCICLR0_CRCI22 (w) */
#define RBA_REG_PSI5_CRCICLR0_CRCI22_POS                                   RBA_REG_PSI5_UL(22)
#define RBA_REG_PSI5_CRCICLR0_CRCI22_LEN                                   RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCICLR0_CRCI23 (w) */
#define RBA_REG_PSI5_CRCICLR0_CRCI23_POS                                   RBA_REG_PSI5_UL(23)
#define RBA_REG_PSI5_CRCICLR0_CRCI23_LEN                                   RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCICLR0_CRCI24 (w) */
#define RBA_REG_PSI5_CRCICLR0_CRCI24_POS                                   RBA_REG_PSI5_UL(24)
#define RBA_REG_PSI5_CRCICLR0_CRCI24_LEN                                   RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCICLR0_CRCI25 (w) */
#define RBA_REG_PSI5_CRCICLR0_CRCI25_POS                                   RBA_REG_PSI5_UL(25)
#define RBA_REG_PSI5_CRCICLR0_CRCI25_LEN                                   RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCICLR0_CRCI26 (w) */
#define RBA_REG_PSI5_CRCICLR0_CRCI26_POS                                   RBA_REG_PSI5_UL(26)
#define RBA_REG_PSI5_CRCICLR0_CRCI26_LEN                                   RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCICLR0_CRCI27 (w) */
#define RBA_REG_PSI5_CRCICLR0_CRCI27_POS                                   RBA_REG_PSI5_UL(27)
#define RBA_REG_PSI5_CRCICLR0_CRCI27_LEN                                   RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCICLR0_CRCI28 (w) */
#define RBA_REG_PSI5_CRCICLR0_CRCI28_POS                                   RBA_REG_PSI5_UL(28)
#define RBA_REG_PSI5_CRCICLR0_CRCI28_LEN                                   RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCICLR0_CRCI29 (w) */
#define RBA_REG_PSI5_CRCICLR0_CRCI29_POS                                   RBA_REG_PSI5_UL(29)
#define RBA_REG_PSI5_CRCICLR0_CRCI29_LEN                                   RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCICLR0_CRCI30 (w) */
#define RBA_REG_PSI5_CRCICLR0_CRCI30_POS                                   RBA_REG_PSI5_UL(30)
#define RBA_REG_PSI5_CRCICLR0_CRCI30_LEN                                   RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCICLR0_CRCI31 (w) */
#define RBA_REG_PSI5_CRCICLR0_CRCI31_POS                                   RBA_REG_PSI5_UL(31)
#define RBA_REG_PSI5_CRCICLR0_CRCI31_LEN                                   RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCICLR1_CRCI0 (w) */
#define RBA_REG_PSI5_CRCICLR1_CRCI0_POS                                    RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_CRCICLR1_CRCI0_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCICLR1_CRCI1 (w) */
#define RBA_REG_PSI5_CRCICLR1_CRCI1_POS                                    RBA_REG_PSI5_UL(1)
#define RBA_REG_PSI5_CRCICLR1_CRCI1_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCICLR1_CRCI2 (w) */
#define RBA_REG_PSI5_CRCICLR1_CRCI2_POS                                    RBA_REG_PSI5_UL(2)
#define RBA_REG_PSI5_CRCICLR1_CRCI2_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCICLR1_CRCI3 (w) */
#define RBA_REG_PSI5_CRCICLR1_CRCI3_POS                                    RBA_REG_PSI5_UL(3)
#define RBA_REG_PSI5_CRCICLR1_CRCI3_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCICLR1_CRCI4 (w) */
#define RBA_REG_PSI5_CRCICLR1_CRCI4_POS                                    RBA_REG_PSI5_UL(4)
#define RBA_REG_PSI5_CRCICLR1_CRCI4_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCICLR1_CRCI5 (w) */
#define RBA_REG_PSI5_CRCICLR1_CRCI5_POS                                    RBA_REG_PSI5_UL(5)
#define RBA_REG_PSI5_CRCICLR1_CRCI5_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCICLR1_CRCI6 (w) */
#define RBA_REG_PSI5_CRCICLR1_CRCI6_POS                                    RBA_REG_PSI5_UL(6)
#define RBA_REG_PSI5_CRCICLR1_CRCI6_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCICLR1_CRCI7 (w) */
#define RBA_REG_PSI5_CRCICLR1_CRCI7_POS                                    RBA_REG_PSI5_UL(7)
#define RBA_REG_PSI5_CRCICLR1_CRCI7_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCICLR1_CRCI8 (w) */
#define RBA_REG_PSI5_CRCICLR1_CRCI8_POS                                    RBA_REG_PSI5_UL(8)
#define RBA_REG_PSI5_CRCICLR1_CRCI8_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCICLR1_CRCI9 (w) */
#define RBA_REG_PSI5_CRCICLR1_CRCI9_POS                                    RBA_REG_PSI5_UL(9)
#define RBA_REG_PSI5_CRCICLR1_CRCI9_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCICLR1_CRCI10 (w) */
#define RBA_REG_PSI5_CRCICLR1_CRCI10_POS                                   RBA_REG_PSI5_UL(10)
#define RBA_REG_PSI5_CRCICLR1_CRCI10_LEN                                   RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCICLR1_CRCI11 (w) */
#define RBA_REG_PSI5_CRCICLR1_CRCI11_POS                                   RBA_REG_PSI5_UL(11)
#define RBA_REG_PSI5_CRCICLR1_CRCI11_LEN                                   RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCICLR1_CRCI12 (w) */
#define RBA_REG_PSI5_CRCICLR1_CRCI12_POS                                   RBA_REG_PSI5_UL(12)
#define RBA_REG_PSI5_CRCICLR1_CRCI12_LEN                                   RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCICLR1_CRCI13 (w) */
#define RBA_REG_PSI5_CRCICLR1_CRCI13_POS                                   RBA_REG_PSI5_UL(13)
#define RBA_REG_PSI5_CRCICLR1_CRCI13_LEN                                   RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCICLR1_CRCI14 (w) */
#define RBA_REG_PSI5_CRCICLR1_CRCI14_POS                                   RBA_REG_PSI5_UL(14)
#define RBA_REG_PSI5_CRCICLR1_CRCI14_LEN                                   RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCICLR1_CRCI15 (w) */
#define RBA_REG_PSI5_CRCICLR1_CRCI15_POS                                   RBA_REG_PSI5_UL(15)
#define RBA_REG_PSI5_CRCICLR1_CRCI15_LEN                                   RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCICLR1_CRCI16 (w) */
#define RBA_REG_PSI5_CRCICLR1_CRCI16_POS                                   RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_CRCICLR1_CRCI16_LEN                                   RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCICLR1_CRCI17 (w) */
#define RBA_REG_PSI5_CRCICLR1_CRCI17_POS                                   RBA_REG_PSI5_UL(17)
#define RBA_REG_PSI5_CRCICLR1_CRCI17_LEN                                   RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCICLR1_CRCI18 (w) */
#define RBA_REG_PSI5_CRCICLR1_CRCI18_POS                                   RBA_REG_PSI5_UL(18)
#define RBA_REG_PSI5_CRCICLR1_CRCI18_LEN                                   RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCICLR1_CRCI19 (w) */
#define RBA_REG_PSI5_CRCICLR1_CRCI19_POS                                   RBA_REG_PSI5_UL(19)
#define RBA_REG_PSI5_CRCICLR1_CRCI19_LEN                                   RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCICLR1_CRCI20 (w) */
#define RBA_REG_PSI5_CRCICLR1_CRCI20_POS                                   RBA_REG_PSI5_UL(20)
#define RBA_REG_PSI5_CRCICLR1_CRCI20_LEN                                   RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCICLR1_CRCI21 (w) */
#define RBA_REG_PSI5_CRCICLR1_CRCI21_POS                                   RBA_REG_PSI5_UL(21)
#define RBA_REG_PSI5_CRCICLR1_CRCI21_LEN                                   RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCICLR1_CRCI22 (w) */
#define RBA_REG_PSI5_CRCICLR1_CRCI22_POS                                   RBA_REG_PSI5_UL(22)
#define RBA_REG_PSI5_CRCICLR1_CRCI22_LEN                                   RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCICLR1_CRCI23 (w) */
#define RBA_REG_PSI5_CRCICLR1_CRCI23_POS                                   RBA_REG_PSI5_UL(23)
#define RBA_REG_PSI5_CRCICLR1_CRCI23_LEN                                   RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCICLR1_CRCI24 (w) */
#define RBA_REG_PSI5_CRCICLR1_CRCI24_POS                                   RBA_REG_PSI5_UL(24)
#define RBA_REG_PSI5_CRCICLR1_CRCI24_LEN                                   RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCICLR1_CRCI25 (w) */
#define RBA_REG_PSI5_CRCICLR1_CRCI25_POS                                   RBA_REG_PSI5_UL(25)
#define RBA_REG_PSI5_CRCICLR1_CRCI25_LEN                                   RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCICLR1_CRCI26 (w) */
#define RBA_REG_PSI5_CRCICLR1_CRCI26_POS                                   RBA_REG_PSI5_UL(26)
#define RBA_REG_PSI5_CRCICLR1_CRCI26_LEN                                   RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCICLR1_CRCI27 (w) */
#define RBA_REG_PSI5_CRCICLR1_CRCI27_POS                                   RBA_REG_PSI5_UL(27)
#define RBA_REG_PSI5_CRCICLR1_CRCI27_LEN                                   RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCICLR1_CRCI28 (w) */
#define RBA_REG_PSI5_CRCICLR1_CRCI28_POS                                   RBA_REG_PSI5_UL(28)
#define RBA_REG_PSI5_CRCICLR1_CRCI28_LEN                                   RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCICLR1_CRCI29 (w) */
#define RBA_REG_PSI5_CRCICLR1_CRCI29_POS                                   RBA_REG_PSI5_UL(29)
#define RBA_REG_PSI5_CRCICLR1_CRCI29_LEN                                   RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCICLR1_CRCI30 (w) */
#define RBA_REG_PSI5_CRCICLR1_CRCI30_POS                                   RBA_REG_PSI5_UL(30)
#define RBA_REG_PSI5_CRCICLR1_CRCI30_LEN                                   RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCICLR1_CRCI31 (w) */
#define RBA_REG_PSI5_CRCICLR1_CRCI31_POS                                   RBA_REG_PSI5_UL(31)
#define RBA_REG_PSI5_CRCICLR1_CRCI31_LEN                                   RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCICLR2_CRCI0 (w) */
#define RBA_REG_PSI5_CRCICLR2_CRCI0_POS                                    RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_CRCICLR2_CRCI0_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCICLR2_CRCI1 (w) */
#define RBA_REG_PSI5_CRCICLR2_CRCI1_POS                                    RBA_REG_PSI5_UL(1)
#define RBA_REG_PSI5_CRCICLR2_CRCI1_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCICLR2_CRCI2 (w) */
#define RBA_REG_PSI5_CRCICLR2_CRCI2_POS                                    RBA_REG_PSI5_UL(2)
#define RBA_REG_PSI5_CRCICLR2_CRCI2_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCICLR2_CRCI3 (w) */
#define RBA_REG_PSI5_CRCICLR2_CRCI3_POS                                    RBA_REG_PSI5_UL(3)
#define RBA_REG_PSI5_CRCICLR2_CRCI3_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCICLR2_CRCI4 (w) */
#define RBA_REG_PSI5_CRCICLR2_CRCI4_POS                                    RBA_REG_PSI5_UL(4)
#define RBA_REG_PSI5_CRCICLR2_CRCI4_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCICLR2_CRCI5 (w) */
#define RBA_REG_PSI5_CRCICLR2_CRCI5_POS                                    RBA_REG_PSI5_UL(5)
#define RBA_REG_PSI5_CRCICLR2_CRCI5_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCICLR2_CRCI6 (w) */
#define RBA_REG_PSI5_CRCICLR2_CRCI6_POS                                    RBA_REG_PSI5_UL(6)
#define RBA_REG_PSI5_CRCICLR2_CRCI6_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCICLR2_CRCI7 (w) */
#define RBA_REG_PSI5_CRCICLR2_CRCI7_POS                                    RBA_REG_PSI5_UL(7)
#define RBA_REG_PSI5_CRCICLR2_CRCI7_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCICLR2_CRCI8 (w) */
#define RBA_REG_PSI5_CRCICLR2_CRCI8_POS                                    RBA_REG_PSI5_UL(8)
#define RBA_REG_PSI5_CRCICLR2_CRCI8_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCICLR2_CRCI9 (w) */
#define RBA_REG_PSI5_CRCICLR2_CRCI9_POS                                    RBA_REG_PSI5_UL(9)
#define RBA_REG_PSI5_CRCICLR2_CRCI9_LEN                                    RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCICLR2_CRCI10 (w) */
#define RBA_REG_PSI5_CRCICLR2_CRCI10_POS                                   RBA_REG_PSI5_UL(10)
#define RBA_REG_PSI5_CRCICLR2_CRCI10_LEN                                   RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCICLR2_CRCI11 (w) */
#define RBA_REG_PSI5_CRCICLR2_CRCI11_POS                                   RBA_REG_PSI5_UL(11)
#define RBA_REG_PSI5_CRCICLR2_CRCI11_LEN                                   RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCICLR2_CRCI12 (w) */
#define RBA_REG_PSI5_CRCICLR2_CRCI12_POS                                   RBA_REG_PSI5_UL(12)
#define RBA_REG_PSI5_CRCICLR2_CRCI12_LEN                                   RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCICLR2_CRCI13 (w) */
#define RBA_REG_PSI5_CRCICLR2_CRCI13_POS                                   RBA_REG_PSI5_UL(13)
#define RBA_REG_PSI5_CRCICLR2_CRCI13_LEN                                   RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCICLR2_CRCI14 (w) */
#define RBA_REG_PSI5_CRCICLR2_CRCI14_POS                                   RBA_REG_PSI5_UL(14)
#define RBA_REG_PSI5_CRCICLR2_CRCI14_LEN                                   RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCICLR2_CRCI15 (w) */
#define RBA_REG_PSI5_CRCICLR2_CRCI15_POS                                   RBA_REG_PSI5_UL(15)
#define RBA_REG_PSI5_CRCICLR2_CRCI15_LEN                                   RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCICLR2_CRCI16 (w) */
#define RBA_REG_PSI5_CRCICLR2_CRCI16_POS                                   RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_CRCICLR2_CRCI16_LEN                                   RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCICLR2_CRCI17 (w) */
#define RBA_REG_PSI5_CRCICLR2_CRCI17_POS                                   RBA_REG_PSI5_UL(17)
#define RBA_REG_PSI5_CRCICLR2_CRCI17_LEN                                   RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCICLR2_CRCI18 (w) */
#define RBA_REG_PSI5_CRCICLR2_CRCI18_POS                                   RBA_REG_PSI5_UL(18)
#define RBA_REG_PSI5_CRCICLR2_CRCI18_LEN                                   RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCICLR2_CRCI19 (w) */
#define RBA_REG_PSI5_CRCICLR2_CRCI19_POS                                   RBA_REG_PSI5_UL(19)
#define RBA_REG_PSI5_CRCICLR2_CRCI19_LEN                                   RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCICLR2_CRCI20 (w) */
#define RBA_REG_PSI5_CRCICLR2_CRCI20_POS                                   RBA_REG_PSI5_UL(20)
#define RBA_REG_PSI5_CRCICLR2_CRCI20_LEN                                   RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCICLR2_CRCI21 (w) */
#define RBA_REG_PSI5_CRCICLR2_CRCI21_POS                                   RBA_REG_PSI5_UL(21)
#define RBA_REG_PSI5_CRCICLR2_CRCI21_LEN                                   RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCICLR2_CRCI22 (w) */
#define RBA_REG_PSI5_CRCICLR2_CRCI22_POS                                   RBA_REG_PSI5_UL(22)
#define RBA_REG_PSI5_CRCICLR2_CRCI22_LEN                                   RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCICLR2_CRCI23 (w) */
#define RBA_REG_PSI5_CRCICLR2_CRCI23_POS                                   RBA_REG_PSI5_UL(23)
#define RBA_REG_PSI5_CRCICLR2_CRCI23_LEN                                   RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCICLR2_CRCI24 (w) */
#define RBA_REG_PSI5_CRCICLR2_CRCI24_POS                                   RBA_REG_PSI5_UL(24)
#define RBA_REG_PSI5_CRCICLR2_CRCI24_LEN                                   RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCICLR2_CRCI25 (w) */
#define RBA_REG_PSI5_CRCICLR2_CRCI25_POS                                   RBA_REG_PSI5_UL(25)
#define RBA_REG_PSI5_CRCICLR2_CRCI25_LEN                                   RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCICLR2_CRCI26 (w) */
#define RBA_REG_PSI5_CRCICLR2_CRCI26_POS                                   RBA_REG_PSI5_UL(26)
#define RBA_REG_PSI5_CRCICLR2_CRCI26_LEN                                   RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCICLR2_CRCI27 (w) */
#define RBA_REG_PSI5_CRCICLR2_CRCI27_POS                                   RBA_REG_PSI5_UL(27)
#define RBA_REG_PSI5_CRCICLR2_CRCI27_LEN                                   RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCICLR2_CRCI28 (w) */
#define RBA_REG_PSI5_CRCICLR2_CRCI28_POS                                   RBA_REG_PSI5_UL(28)
#define RBA_REG_PSI5_CRCICLR2_CRCI28_LEN                                   RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCICLR2_CRCI29 (w) */
#define RBA_REG_PSI5_CRCICLR2_CRCI29_POS                                   RBA_REG_PSI5_UL(29)
#define RBA_REG_PSI5_CRCICLR2_CRCI29_LEN                                   RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCICLR2_CRCI30 (w) */
#define RBA_REG_PSI5_CRCICLR2_CRCI30_POS                                   RBA_REG_PSI5_UL(30)
#define RBA_REG_PSI5_CRCICLR2_CRCI30_LEN                                   RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_CRCICLR2_CRCI31 (w) */
#define RBA_REG_PSI5_CRCICLR2_CRCI31_POS                                   RBA_REG_PSI5_UL(31)
#define RBA_REG_PSI5_CRCICLR2_CRCI31_LEN                                   RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDICLR0_RDI0 (w) */
#define RBA_REG_PSI5_RDICLR0_RDI0_POS                                      RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_RDICLR0_RDI0_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDICLR0_RDI1 (w) */
#define RBA_REG_PSI5_RDICLR0_RDI1_POS                                      RBA_REG_PSI5_UL(1)
#define RBA_REG_PSI5_RDICLR0_RDI1_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDICLR0_RDI2 (w) */
#define RBA_REG_PSI5_RDICLR0_RDI2_POS                                      RBA_REG_PSI5_UL(2)
#define RBA_REG_PSI5_RDICLR0_RDI2_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDICLR0_RDI3 (w) */
#define RBA_REG_PSI5_RDICLR0_RDI3_POS                                      RBA_REG_PSI5_UL(3)
#define RBA_REG_PSI5_RDICLR0_RDI3_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDICLR0_RDI4 (w) */
#define RBA_REG_PSI5_RDICLR0_RDI4_POS                                      RBA_REG_PSI5_UL(4)
#define RBA_REG_PSI5_RDICLR0_RDI4_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDICLR0_RDI5 (w) */
#define RBA_REG_PSI5_RDICLR0_RDI5_POS                                      RBA_REG_PSI5_UL(5)
#define RBA_REG_PSI5_RDICLR0_RDI5_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDICLR0_RDI6 (w) */
#define RBA_REG_PSI5_RDICLR0_RDI6_POS                                      RBA_REG_PSI5_UL(6)
#define RBA_REG_PSI5_RDICLR0_RDI6_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDICLR0_RDI7 (w) */
#define RBA_REG_PSI5_RDICLR0_RDI7_POS                                      RBA_REG_PSI5_UL(7)
#define RBA_REG_PSI5_RDICLR0_RDI7_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDICLR0_RDI8 (w) */
#define RBA_REG_PSI5_RDICLR0_RDI8_POS                                      RBA_REG_PSI5_UL(8)
#define RBA_REG_PSI5_RDICLR0_RDI8_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDICLR0_RDI9 (w) */
#define RBA_REG_PSI5_RDICLR0_RDI9_POS                                      RBA_REG_PSI5_UL(9)
#define RBA_REG_PSI5_RDICLR0_RDI9_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDICLR0_RDI10 (w) */
#define RBA_REG_PSI5_RDICLR0_RDI10_POS                                     RBA_REG_PSI5_UL(10)
#define RBA_REG_PSI5_RDICLR0_RDI10_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDICLR0_RDI11 (w) */
#define RBA_REG_PSI5_RDICLR0_RDI11_POS                                     RBA_REG_PSI5_UL(11)
#define RBA_REG_PSI5_RDICLR0_RDI11_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDICLR0_RDI12 (w) */
#define RBA_REG_PSI5_RDICLR0_RDI12_POS                                     RBA_REG_PSI5_UL(12)
#define RBA_REG_PSI5_RDICLR0_RDI12_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDICLR0_RDI13 (w) */
#define RBA_REG_PSI5_RDICLR0_RDI13_POS                                     RBA_REG_PSI5_UL(13)
#define RBA_REG_PSI5_RDICLR0_RDI13_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDICLR0_RDI14 (w) */
#define RBA_REG_PSI5_RDICLR0_RDI14_POS                                     RBA_REG_PSI5_UL(14)
#define RBA_REG_PSI5_RDICLR0_RDI14_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDICLR0_RDI15 (w) */
#define RBA_REG_PSI5_RDICLR0_RDI15_POS                                     RBA_REG_PSI5_UL(15)
#define RBA_REG_PSI5_RDICLR0_RDI15_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDICLR0_RDI16 (w) */
#define RBA_REG_PSI5_RDICLR0_RDI16_POS                                     RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_RDICLR0_RDI16_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDICLR0_RDI17 (w) */
#define RBA_REG_PSI5_RDICLR0_RDI17_POS                                     RBA_REG_PSI5_UL(17)
#define RBA_REG_PSI5_RDICLR0_RDI17_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDICLR0_RDI18 (w) */
#define RBA_REG_PSI5_RDICLR0_RDI18_POS                                     RBA_REG_PSI5_UL(18)
#define RBA_REG_PSI5_RDICLR0_RDI18_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDICLR0_RDI19 (w) */
#define RBA_REG_PSI5_RDICLR0_RDI19_POS                                     RBA_REG_PSI5_UL(19)
#define RBA_REG_PSI5_RDICLR0_RDI19_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDICLR0_RDI20 (w) */
#define RBA_REG_PSI5_RDICLR0_RDI20_POS                                     RBA_REG_PSI5_UL(20)
#define RBA_REG_PSI5_RDICLR0_RDI20_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDICLR0_RDI21 (w) */
#define RBA_REG_PSI5_RDICLR0_RDI21_POS                                     RBA_REG_PSI5_UL(21)
#define RBA_REG_PSI5_RDICLR0_RDI21_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDICLR0_RDI22 (w) */
#define RBA_REG_PSI5_RDICLR0_RDI22_POS                                     RBA_REG_PSI5_UL(22)
#define RBA_REG_PSI5_RDICLR0_RDI22_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDICLR0_RDI23 (w) */
#define RBA_REG_PSI5_RDICLR0_RDI23_POS                                     RBA_REG_PSI5_UL(23)
#define RBA_REG_PSI5_RDICLR0_RDI23_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDICLR0_RDI24 (w) */
#define RBA_REG_PSI5_RDICLR0_RDI24_POS                                     RBA_REG_PSI5_UL(24)
#define RBA_REG_PSI5_RDICLR0_RDI24_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDICLR0_RDI25 (w) */
#define RBA_REG_PSI5_RDICLR0_RDI25_POS                                     RBA_REG_PSI5_UL(25)
#define RBA_REG_PSI5_RDICLR0_RDI25_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDICLR0_RDI26 (w) */
#define RBA_REG_PSI5_RDICLR0_RDI26_POS                                     RBA_REG_PSI5_UL(26)
#define RBA_REG_PSI5_RDICLR0_RDI26_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDICLR0_RDI27 (w) */
#define RBA_REG_PSI5_RDICLR0_RDI27_POS                                     RBA_REG_PSI5_UL(27)
#define RBA_REG_PSI5_RDICLR0_RDI27_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDICLR0_RDI28 (w) */
#define RBA_REG_PSI5_RDICLR0_RDI28_POS                                     RBA_REG_PSI5_UL(28)
#define RBA_REG_PSI5_RDICLR0_RDI28_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDICLR0_RDI29 (w) */
#define RBA_REG_PSI5_RDICLR0_RDI29_POS                                     RBA_REG_PSI5_UL(29)
#define RBA_REG_PSI5_RDICLR0_RDI29_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDICLR0_RDI30 (w) */
#define RBA_REG_PSI5_RDICLR0_RDI30_POS                                     RBA_REG_PSI5_UL(30)
#define RBA_REG_PSI5_RDICLR0_RDI30_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDICLR0_RDI31 (w) */
#define RBA_REG_PSI5_RDICLR0_RDI31_POS                                     RBA_REG_PSI5_UL(31)
#define RBA_REG_PSI5_RDICLR0_RDI31_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDICLR1_RDI0 (w) */
#define RBA_REG_PSI5_RDICLR1_RDI0_POS                                      RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_RDICLR1_RDI0_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDICLR1_RDI1 (w) */
#define RBA_REG_PSI5_RDICLR1_RDI1_POS                                      RBA_REG_PSI5_UL(1)
#define RBA_REG_PSI5_RDICLR1_RDI1_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDICLR1_RDI2 (w) */
#define RBA_REG_PSI5_RDICLR1_RDI2_POS                                      RBA_REG_PSI5_UL(2)
#define RBA_REG_PSI5_RDICLR1_RDI2_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDICLR1_RDI3 (w) */
#define RBA_REG_PSI5_RDICLR1_RDI3_POS                                      RBA_REG_PSI5_UL(3)
#define RBA_REG_PSI5_RDICLR1_RDI3_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDICLR1_RDI4 (w) */
#define RBA_REG_PSI5_RDICLR1_RDI4_POS                                      RBA_REG_PSI5_UL(4)
#define RBA_REG_PSI5_RDICLR1_RDI4_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDICLR1_RDI5 (w) */
#define RBA_REG_PSI5_RDICLR1_RDI5_POS                                      RBA_REG_PSI5_UL(5)
#define RBA_REG_PSI5_RDICLR1_RDI5_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDICLR1_RDI6 (w) */
#define RBA_REG_PSI5_RDICLR1_RDI6_POS                                      RBA_REG_PSI5_UL(6)
#define RBA_REG_PSI5_RDICLR1_RDI6_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDICLR1_RDI7 (w) */
#define RBA_REG_PSI5_RDICLR1_RDI7_POS                                      RBA_REG_PSI5_UL(7)
#define RBA_REG_PSI5_RDICLR1_RDI7_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDICLR1_RDI8 (w) */
#define RBA_REG_PSI5_RDICLR1_RDI8_POS                                      RBA_REG_PSI5_UL(8)
#define RBA_REG_PSI5_RDICLR1_RDI8_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDICLR1_RDI9 (w) */
#define RBA_REG_PSI5_RDICLR1_RDI9_POS                                      RBA_REG_PSI5_UL(9)
#define RBA_REG_PSI5_RDICLR1_RDI9_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDICLR1_RDI10 (w) */
#define RBA_REG_PSI5_RDICLR1_RDI10_POS                                     RBA_REG_PSI5_UL(10)
#define RBA_REG_PSI5_RDICLR1_RDI10_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDICLR1_RDI11 (w) */
#define RBA_REG_PSI5_RDICLR1_RDI11_POS                                     RBA_REG_PSI5_UL(11)
#define RBA_REG_PSI5_RDICLR1_RDI11_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDICLR1_RDI12 (w) */
#define RBA_REG_PSI5_RDICLR1_RDI12_POS                                     RBA_REG_PSI5_UL(12)
#define RBA_REG_PSI5_RDICLR1_RDI12_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDICLR1_RDI13 (w) */
#define RBA_REG_PSI5_RDICLR1_RDI13_POS                                     RBA_REG_PSI5_UL(13)
#define RBA_REG_PSI5_RDICLR1_RDI13_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDICLR1_RDI14 (w) */
#define RBA_REG_PSI5_RDICLR1_RDI14_POS                                     RBA_REG_PSI5_UL(14)
#define RBA_REG_PSI5_RDICLR1_RDI14_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDICLR1_RDI15 (w) */
#define RBA_REG_PSI5_RDICLR1_RDI15_POS                                     RBA_REG_PSI5_UL(15)
#define RBA_REG_PSI5_RDICLR1_RDI15_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDICLR1_RDI16 (w) */
#define RBA_REG_PSI5_RDICLR1_RDI16_POS                                     RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_RDICLR1_RDI16_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDICLR1_RDI17 (w) */
#define RBA_REG_PSI5_RDICLR1_RDI17_POS                                     RBA_REG_PSI5_UL(17)
#define RBA_REG_PSI5_RDICLR1_RDI17_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDICLR1_RDI18 (w) */
#define RBA_REG_PSI5_RDICLR1_RDI18_POS                                     RBA_REG_PSI5_UL(18)
#define RBA_REG_PSI5_RDICLR1_RDI18_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDICLR1_RDI19 (w) */
#define RBA_REG_PSI5_RDICLR1_RDI19_POS                                     RBA_REG_PSI5_UL(19)
#define RBA_REG_PSI5_RDICLR1_RDI19_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDICLR1_RDI20 (w) */
#define RBA_REG_PSI5_RDICLR1_RDI20_POS                                     RBA_REG_PSI5_UL(20)
#define RBA_REG_PSI5_RDICLR1_RDI20_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDICLR1_RDI21 (w) */
#define RBA_REG_PSI5_RDICLR1_RDI21_POS                                     RBA_REG_PSI5_UL(21)
#define RBA_REG_PSI5_RDICLR1_RDI21_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDICLR1_RDI22 (w) */
#define RBA_REG_PSI5_RDICLR1_RDI22_POS                                     RBA_REG_PSI5_UL(22)
#define RBA_REG_PSI5_RDICLR1_RDI22_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDICLR1_RDI23 (w) */
#define RBA_REG_PSI5_RDICLR1_RDI23_POS                                     RBA_REG_PSI5_UL(23)
#define RBA_REG_PSI5_RDICLR1_RDI23_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDICLR1_RDI24 (w) */
#define RBA_REG_PSI5_RDICLR1_RDI24_POS                                     RBA_REG_PSI5_UL(24)
#define RBA_REG_PSI5_RDICLR1_RDI24_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDICLR1_RDI25 (w) */
#define RBA_REG_PSI5_RDICLR1_RDI25_POS                                     RBA_REG_PSI5_UL(25)
#define RBA_REG_PSI5_RDICLR1_RDI25_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDICLR1_RDI26 (w) */
#define RBA_REG_PSI5_RDICLR1_RDI26_POS                                     RBA_REG_PSI5_UL(26)
#define RBA_REG_PSI5_RDICLR1_RDI26_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDICLR1_RDI27 (w) */
#define RBA_REG_PSI5_RDICLR1_RDI27_POS                                     RBA_REG_PSI5_UL(27)
#define RBA_REG_PSI5_RDICLR1_RDI27_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDICLR1_RDI28 (w) */
#define RBA_REG_PSI5_RDICLR1_RDI28_POS                                     RBA_REG_PSI5_UL(28)
#define RBA_REG_PSI5_RDICLR1_RDI28_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDICLR1_RDI29 (w) */
#define RBA_REG_PSI5_RDICLR1_RDI29_POS                                     RBA_REG_PSI5_UL(29)
#define RBA_REG_PSI5_RDICLR1_RDI29_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDICLR1_RDI30 (w) */
#define RBA_REG_PSI5_RDICLR1_RDI30_POS                                     RBA_REG_PSI5_UL(30)
#define RBA_REG_PSI5_RDICLR1_RDI30_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDICLR1_RDI31 (w) */
#define RBA_REG_PSI5_RDICLR1_RDI31_POS                                     RBA_REG_PSI5_UL(31)
#define RBA_REG_PSI5_RDICLR1_RDI31_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDICLR2_RDI0 (w) */
#define RBA_REG_PSI5_RDICLR2_RDI0_POS                                      RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_RDICLR2_RDI0_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDICLR2_RDI1 (w) */
#define RBA_REG_PSI5_RDICLR2_RDI1_POS                                      RBA_REG_PSI5_UL(1)
#define RBA_REG_PSI5_RDICLR2_RDI1_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDICLR2_RDI2 (w) */
#define RBA_REG_PSI5_RDICLR2_RDI2_POS                                      RBA_REG_PSI5_UL(2)
#define RBA_REG_PSI5_RDICLR2_RDI2_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDICLR2_RDI3 (w) */
#define RBA_REG_PSI5_RDICLR2_RDI3_POS                                      RBA_REG_PSI5_UL(3)
#define RBA_REG_PSI5_RDICLR2_RDI3_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDICLR2_RDI4 (w) */
#define RBA_REG_PSI5_RDICLR2_RDI4_POS                                      RBA_REG_PSI5_UL(4)
#define RBA_REG_PSI5_RDICLR2_RDI4_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDICLR2_RDI5 (w) */
#define RBA_REG_PSI5_RDICLR2_RDI5_POS                                      RBA_REG_PSI5_UL(5)
#define RBA_REG_PSI5_RDICLR2_RDI5_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDICLR2_RDI6 (w) */
#define RBA_REG_PSI5_RDICLR2_RDI6_POS                                      RBA_REG_PSI5_UL(6)
#define RBA_REG_PSI5_RDICLR2_RDI6_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDICLR2_RDI7 (w) */
#define RBA_REG_PSI5_RDICLR2_RDI7_POS                                      RBA_REG_PSI5_UL(7)
#define RBA_REG_PSI5_RDICLR2_RDI7_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDICLR2_RDI8 (w) */
#define RBA_REG_PSI5_RDICLR2_RDI8_POS                                      RBA_REG_PSI5_UL(8)
#define RBA_REG_PSI5_RDICLR2_RDI8_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDICLR2_RDI9 (w) */
#define RBA_REG_PSI5_RDICLR2_RDI9_POS                                      RBA_REG_PSI5_UL(9)
#define RBA_REG_PSI5_RDICLR2_RDI9_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDICLR2_RDI10 (w) */
#define RBA_REG_PSI5_RDICLR2_RDI10_POS                                     RBA_REG_PSI5_UL(10)
#define RBA_REG_PSI5_RDICLR2_RDI10_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDICLR2_RDI11 (w) */
#define RBA_REG_PSI5_RDICLR2_RDI11_POS                                     RBA_REG_PSI5_UL(11)
#define RBA_REG_PSI5_RDICLR2_RDI11_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDICLR2_RDI12 (w) */
#define RBA_REG_PSI5_RDICLR2_RDI12_POS                                     RBA_REG_PSI5_UL(12)
#define RBA_REG_PSI5_RDICLR2_RDI12_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDICLR2_RDI13 (w) */
#define RBA_REG_PSI5_RDICLR2_RDI13_POS                                     RBA_REG_PSI5_UL(13)
#define RBA_REG_PSI5_RDICLR2_RDI13_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDICLR2_RDI14 (w) */
#define RBA_REG_PSI5_RDICLR2_RDI14_POS                                     RBA_REG_PSI5_UL(14)
#define RBA_REG_PSI5_RDICLR2_RDI14_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDICLR2_RDI15 (w) */
#define RBA_REG_PSI5_RDICLR2_RDI15_POS                                     RBA_REG_PSI5_UL(15)
#define RBA_REG_PSI5_RDICLR2_RDI15_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDICLR2_RDI16 (w) */
#define RBA_REG_PSI5_RDICLR2_RDI16_POS                                     RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_RDICLR2_RDI16_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDICLR2_RDI17 (w) */
#define RBA_REG_PSI5_RDICLR2_RDI17_POS                                     RBA_REG_PSI5_UL(17)
#define RBA_REG_PSI5_RDICLR2_RDI17_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDICLR2_RDI18 (w) */
#define RBA_REG_PSI5_RDICLR2_RDI18_POS                                     RBA_REG_PSI5_UL(18)
#define RBA_REG_PSI5_RDICLR2_RDI18_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDICLR2_RDI19 (w) */
#define RBA_REG_PSI5_RDICLR2_RDI19_POS                                     RBA_REG_PSI5_UL(19)
#define RBA_REG_PSI5_RDICLR2_RDI19_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDICLR2_RDI20 (w) */
#define RBA_REG_PSI5_RDICLR2_RDI20_POS                                     RBA_REG_PSI5_UL(20)
#define RBA_REG_PSI5_RDICLR2_RDI20_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDICLR2_RDI21 (w) */
#define RBA_REG_PSI5_RDICLR2_RDI21_POS                                     RBA_REG_PSI5_UL(21)
#define RBA_REG_PSI5_RDICLR2_RDI21_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDICLR2_RDI22 (w) */
#define RBA_REG_PSI5_RDICLR2_RDI22_POS                                     RBA_REG_PSI5_UL(22)
#define RBA_REG_PSI5_RDICLR2_RDI22_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDICLR2_RDI23 (w) */
#define RBA_REG_PSI5_RDICLR2_RDI23_POS                                     RBA_REG_PSI5_UL(23)
#define RBA_REG_PSI5_RDICLR2_RDI23_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDICLR2_RDI24 (w) */
#define RBA_REG_PSI5_RDICLR2_RDI24_POS                                     RBA_REG_PSI5_UL(24)
#define RBA_REG_PSI5_RDICLR2_RDI24_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDICLR2_RDI25 (w) */
#define RBA_REG_PSI5_RDICLR2_RDI25_POS                                     RBA_REG_PSI5_UL(25)
#define RBA_REG_PSI5_RDICLR2_RDI25_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDICLR2_RDI26 (w) */
#define RBA_REG_PSI5_RDICLR2_RDI26_POS                                     RBA_REG_PSI5_UL(26)
#define RBA_REG_PSI5_RDICLR2_RDI26_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDICLR2_RDI27 (w) */
#define RBA_REG_PSI5_RDICLR2_RDI27_POS                                     RBA_REG_PSI5_UL(27)
#define RBA_REG_PSI5_RDICLR2_RDI27_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDICLR2_RDI28 (w) */
#define RBA_REG_PSI5_RDICLR2_RDI28_POS                                     RBA_REG_PSI5_UL(28)
#define RBA_REG_PSI5_RDICLR2_RDI28_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDICLR2_RDI29 (w) */
#define RBA_REG_PSI5_RDICLR2_RDI29_POS                                     RBA_REG_PSI5_UL(29)
#define RBA_REG_PSI5_RDICLR2_RDI29_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDICLR2_RDI30 (w) */
#define RBA_REG_PSI5_RDICLR2_RDI30_POS                                     RBA_REG_PSI5_UL(30)
#define RBA_REG_PSI5_RDICLR2_RDI30_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDICLR2_RDI31 (w) */
#define RBA_REG_PSI5_RDICLR2_RDI31_POS                                     RBA_REG_PSI5_UL(31)
#define RBA_REG_PSI5_RDICLR2_RDI31_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFICLR0_NFI0 (w) */
#define RBA_REG_PSI5_NFICLR0_NFI0_POS                                      RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_NFICLR0_NFI0_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFICLR0_NFI1 (w) */
#define RBA_REG_PSI5_NFICLR0_NFI1_POS                                      RBA_REG_PSI5_UL(1)
#define RBA_REG_PSI5_NFICLR0_NFI1_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFICLR0_NFI2 (w) */
#define RBA_REG_PSI5_NFICLR0_NFI2_POS                                      RBA_REG_PSI5_UL(2)
#define RBA_REG_PSI5_NFICLR0_NFI2_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFICLR0_NFI3 (w) */
#define RBA_REG_PSI5_NFICLR0_NFI3_POS                                      RBA_REG_PSI5_UL(3)
#define RBA_REG_PSI5_NFICLR0_NFI3_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFICLR0_NFI4 (w) */
#define RBA_REG_PSI5_NFICLR0_NFI4_POS                                      RBA_REG_PSI5_UL(4)
#define RBA_REG_PSI5_NFICLR0_NFI4_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFICLR0_NFI5 (w) */
#define RBA_REG_PSI5_NFICLR0_NFI5_POS                                      RBA_REG_PSI5_UL(5)
#define RBA_REG_PSI5_NFICLR0_NFI5_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFICLR0_NFI6 (w) */
#define RBA_REG_PSI5_NFICLR0_NFI6_POS                                      RBA_REG_PSI5_UL(6)
#define RBA_REG_PSI5_NFICLR0_NFI6_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFICLR0_NFI7 (w) */
#define RBA_REG_PSI5_NFICLR0_NFI7_POS                                      RBA_REG_PSI5_UL(7)
#define RBA_REG_PSI5_NFICLR0_NFI7_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFICLR0_NFI8 (w) */
#define RBA_REG_PSI5_NFICLR0_NFI8_POS                                      RBA_REG_PSI5_UL(8)
#define RBA_REG_PSI5_NFICLR0_NFI8_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFICLR0_NFI9 (w) */
#define RBA_REG_PSI5_NFICLR0_NFI9_POS                                      RBA_REG_PSI5_UL(9)
#define RBA_REG_PSI5_NFICLR0_NFI9_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFICLR0_NFI10 (w) */
#define RBA_REG_PSI5_NFICLR0_NFI10_POS                                     RBA_REG_PSI5_UL(10)
#define RBA_REG_PSI5_NFICLR0_NFI10_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFICLR0_NFI11 (w) */
#define RBA_REG_PSI5_NFICLR0_NFI11_POS                                     RBA_REG_PSI5_UL(11)
#define RBA_REG_PSI5_NFICLR0_NFI11_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFICLR0_NFI12 (w) */
#define RBA_REG_PSI5_NFICLR0_NFI12_POS                                     RBA_REG_PSI5_UL(12)
#define RBA_REG_PSI5_NFICLR0_NFI12_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFICLR0_NFI13 (w) */
#define RBA_REG_PSI5_NFICLR0_NFI13_POS                                     RBA_REG_PSI5_UL(13)
#define RBA_REG_PSI5_NFICLR0_NFI13_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFICLR0_NFI14 (w) */
#define RBA_REG_PSI5_NFICLR0_NFI14_POS                                     RBA_REG_PSI5_UL(14)
#define RBA_REG_PSI5_NFICLR0_NFI14_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFICLR0_NFI15 (w) */
#define RBA_REG_PSI5_NFICLR0_NFI15_POS                                     RBA_REG_PSI5_UL(15)
#define RBA_REG_PSI5_NFICLR0_NFI15_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFICLR0_NFI16 (w) */
#define RBA_REG_PSI5_NFICLR0_NFI16_POS                                     RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_NFICLR0_NFI16_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFICLR0_NFI17 (w) */
#define RBA_REG_PSI5_NFICLR0_NFI17_POS                                     RBA_REG_PSI5_UL(17)
#define RBA_REG_PSI5_NFICLR0_NFI17_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFICLR0_NFI18 (w) */
#define RBA_REG_PSI5_NFICLR0_NFI18_POS                                     RBA_REG_PSI5_UL(18)
#define RBA_REG_PSI5_NFICLR0_NFI18_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFICLR0_NFI19 (w) */
#define RBA_REG_PSI5_NFICLR0_NFI19_POS                                     RBA_REG_PSI5_UL(19)
#define RBA_REG_PSI5_NFICLR0_NFI19_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFICLR0_NFI20 (w) */
#define RBA_REG_PSI5_NFICLR0_NFI20_POS                                     RBA_REG_PSI5_UL(20)
#define RBA_REG_PSI5_NFICLR0_NFI20_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFICLR0_NFI21 (w) */
#define RBA_REG_PSI5_NFICLR0_NFI21_POS                                     RBA_REG_PSI5_UL(21)
#define RBA_REG_PSI5_NFICLR0_NFI21_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFICLR0_NFI22 (w) */
#define RBA_REG_PSI5_NFICLR0_NFI22_POS                                     RBA_REG_PSI5_UL(22)
#define RBA_REG_PSI5_NFICLR0_NFI22_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFICLR0_NFI23 (w) */
#define RBA_REG_PSI5_NFICLR0_NFI23_POS                                     RBA_REG_PSI5_UL(23)
#define RBA_REG_PSI5_NFICLR0_NFI23_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFICLR0_NFI24 (w) */
#define RBA_REG_PSI5_NFICLR0_NFI24_POS                                     RBA_REG_PSI5_UL(24)
#define RBA_REG_PSI5_NFICLR0_NFI24_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFICLR0_NFI25 (w) */
#define RBA_REG_PSI5_NFICLR0_NFI25_POS                                     RBA_REG_PSI5_UL(25)
#define RBA_REG_PSI5_NFICLR0_NFI25_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFICLR0_NFI26 (w) */
#define RBA_REG_PSI5_NFICLR0_NFI26_POS                                     RBA_REG_PSI5_UL(26)
#define RBA_REG_PSI5_NFICLR0_NFI26_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFICLR0_NFI27 (w) */
#define RBA_REG_PSI5_NFICLR0_NFI27_POS                                     RBA_REG_PSI5_UL(27)
#define RBA_REG_PSI5_NFICLR0_NFI27_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFICLR0_NFI28 (w) */
#define RBA_REG_PSI5_NFICLR0_NFI28_POS                                     RBA_REG_PSI5_UL(28)
#define RBA_REG_PSI5_NFICLR0_NFI28_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFICLR0_NFI29 (w) */
#define RBA_REG_PSI5_NFICLR0_NFI29_POS                                     RBA_REG_PSI5_UL(29)
#define RBA_REG_PSI5_NFICLR0_NFI29_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFICLR0_NFI30 (w) */
#define RBA_REG_PSI5_NFICLR0_NFI30_POS                                     RBA_REG_PSI5_UL(30)
#define RBA_REG_PSI5_NFICLR0_NFI30_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFICLR0_NFI31 (w) */
#define RBA_REG_PSI5_NFICLR0_NFI31_POS                                     RBA_REG_PSI5_UL(31)
#define RBA_REG_PSI5_NFICLR0_NFI31_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFICLR1_NFI0 (w) */
#define RBA_REG_PSI5_NFICLR1_NFI0_POS                                      RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_NFICLR1_NFI0_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFICLR1_NFI1 (w) */
#define RBA_REG_PSI5_NFICLR1_NFI1_POS                                      RBA_REG_PSI5_UL(1)
#define RBA_REG_PSI5_NFICLR1_NFI1_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFICLR1_NFI2 (w) */
#define RBA_REG_PSI5_NFICLR1_NFI2_POS                                      RBA_REG_PSI5_UL(2)
#define RBA_REG_PSI5_NFICLR1_NFI2_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFICLR1_NFI3 (w) */
#define RBA_REG_PSI5_NFICLR1_NFI3_POS                                      RBA_REG_PSI5_UL(3)
#define RBA_REG_PSI5_NFICLR1_NFI3_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFICLR1_NFI4 (w) */
#define RBA_REG_PSI5_NFICLR1_NFI4_POS                                      RBA_REG_PSI5_UL(4)
#define RBA_REG_PSI5_NFICLR1_NFI4_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFICLR1_NFI5 (w) */
#define RBA_REG_PSI5_NFICLR1_NFI5_POS                                      RBA_REG_PSI5_UL(5)
#define RBA_REG_PSI5_NFICLR1_NFI5_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFICLR1_NFI6 (w) */
#define RBA_REG_PSI5_NFICLR1_NFI6_POS                                      RBA_REG_PSI5_UL(6)
#define RBA_REG_PSI5_NFICLR1_NFI6_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFICLR1_NFI7 (w) */
#define RBA_REG_PSI5_NFICLR1_NFI7_POS                                      RBA_REG_PSI5_UL(7)
#define RBA_REG_PSI5_NFICLR1_NFI7_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFICLR1_NFI8 (w) */
#define RBA_REG_PSI5_NFICLR1_NFI8_POS                                      RBA_REG_PSI5_UL(8)
#define RBA_REG_PSI5_NFICLR1_NFI8_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFICLR1_NFI9 (w) */
#define RBA_REG_PSI5_NFICLR1_NFI9_POS                                      RBA_REG_PSI5_UL(9)
#define RBA_REG_PSI5_NFICLR1_NFI9_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFICLR1_NFI10 (w) */
#define RBA_REG_PSI5_NFICLR1_NFI10_POS                                     RBA_REG_PSI5_UL(10)
#define RBA_REG_PSI5_NFICLR1_NFI10_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFICLR1_NFI11 (w) */
#define RBA_REG_PSI5_NFICLR1_NFI11_POS                                     RBA_REG_PSI5_UL(11)
#define RBA_REG_PSI5_NFICLR1_NFI11_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFICLR1_NFI12 (w) */
#define RBA_REG_PSI5_NFICLR1_NFI12_POS                                     RBA_REG_PSI5_UL(12)
#define RBA_REG_PSI5_NFICLR1_NFI12_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFICLR1_NFI13 (w) */
#define RBA_REG_PSI5_NFICLR1_NFI13_POS                                     RBA_REG_PSI5_UL(13)
#define RBA_REG_PSI5_NFICLR1_NFI13_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFICLR1_NFI14 (w) */
#define RBA_REG_PSI5_NFICLR1_NFI14_POS                                     RBA_REG_PSI5_UL(14)
#define RBA_REG_PSI5_NFICLR1_NFI14_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFICLR1_NFI15 (w) */
#define RBA_REG_PSI5_NFICLR1_NFI15_POS                                     RBA_REG_PSI5_UL(15)
#define RBA_REG_PSI5_NFICLR1_NFI15_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFICLR1_NFI16 (w) */
#define RBA_REG_PSI5_NFICLR1_NFI16_POS                                     RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_NFICLR1_NFI16_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFICLR1_NFI17 (w) */
#define RBA_REG_PSI5_NFICLR1_NFI17_POS                                     RBA_REG_PSI5_UL(17)
#define RBA_REG_PSI5_NFICLR1_NFI17_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFICLR1_NFI18 (w) */
#define RBA_REG_PSI5_NFICLR1_NFI18_POS                                     RBA_REG_PSI5_UL(18)
#define RBA_REG_PSI5_NFICLR1_NFI18_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFICLR1_NFI19 (w) */
#define RBA_REG_PSI5_NFICLR1_NFI19_POS                                     RBA_REG_PSI5_UL(19)
#define RBA_REG_PSI5_NFICLR1_NFI19_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFICLR1_NFI20 (w) */
#define RBA_REG_PSI5_NFICLR1_NFI20_POS                                     RBA_REG_PSI5_UL(20)
#define RBA_REG_PSI5_NFICLR1_NFI20_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFICLR1_NFI21 (w) */
#define RBA_REG_PSI5_NFICLR1_NFI21_POS                                     RBA_REG_PSI5_UL(21)
#define RBA_REG_PSI5_NFICLR1_NFI21_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFICLR1_NFI22 (w) */
#define RBA_REG_PSI5_NFICLR1_NFI22_POS                                     RBA_REG_PSI5_UL(22)
#define RBA_REG_PSI5_NFICLR1_NFI22_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFICLR1_NFI23 (w) */
#define RBA_REG_PSI5_NFICLR1_NFI23_POS                                     RBA_REG_PSI5_UL(23)
#define RBA_REG_PSI5_NFICLR1_NFI23_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFICLR1_NFI24 (w) */
#define RBA_REG_PSI5_NFICLR1_NFI24_POS                                     RBA_REG_PSI5_UL(24)
#define RBA_REG_PSI5_NFICLR1_NFI24_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFICLR1_NFI25 (w) */
#define RBA_REG_PSI5_NFICLR1_NFI25_POS                                     RBA_REG_PSI5_UL(25)
#define RBA_REG_PSI5_NFICLR1_NFI25_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFICLR1_NFI26 (w) */
#define RBA_REG_PSI5_NFICLR1_NFI26_POS                                     RBA_REG_PSI5_UL(26)
#define RBA_REG_PSI5_NFICLR1_NFI26_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFICLR1_NFI27 (w) */
#define RBA_REG_PSI5_NFICLR1_NFI27_POS                                     RBA_REG_PSI5_UL(27)
#define RBA_REG_PSI5_NFICLR1_NFI27_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFICLR1_NFI28 (w) */
#define RBA_REG_PSI5_NFICLR1_NFI28_POS                                     RBA_REG_PSI5_UL(28)
#define RBA_REG_PSI5_NFICLR1_NFI28_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFICLR1_NFI29 (w) */
#define RBA_REG_PSI5_NFICLR1_NFI29_POS                                     RBA_REG_PSI5_UL(29)
#define RBA_REG_PSI5_NFICLR1_NFI29_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFICLR1_NFI30 (w) */
#define RBA_REG_PSI5_NFICLR1_NFI30_POS                                     RBA_REG_PSI5_UL(30)
#define RBA_REG_PSI5_NFICLR1_NFI30_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFICLR1_NFI31 (w) */
#define RBA_REG_PSI5_NFICLR1_NFI31_POS                                     RBA_REG_PSI5_UL(31)
#define RBA_REG_PSI5_NFICLR1_NFI31_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFICLR2_NFI0 (w) */
#define RBA_REG_PSI5_NFICLR2_NFI0_POS                                      RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_NFICLR2_NFI0_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFICLR2_NFI1 (w) */
#define RBA_REG_PSI5_NFICLR2_NFI1_POS                                      RBA_REG_PSI5_UL(1)
#define RBA_REG_PSI5_NFICLR2_NFI1_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFICLR2_NFI2 (w) */
#define RBA_REG_PSI5_NFICLR2_NFI2_POS                                      RBA_REG_PSI5_UL(2)
#define RBA_REG_PSI5_NFICLR2_NFI2_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFICLR2_NFI3 (w) */
#define RBA_REG_PSI5_NFICLR2_NFI3_POS                                      RBA_REG_PSI5_UL(3)
#define RBA_REG_PSI5_NFICLR2_NFI3_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFICLR2_NFI4 (w) */
#define RBA_REG_PSI5_NFICLR2_NFI4_POS                                      RBA_REG_PSI5_UL(4)
#define RBA_REG_PSI5_NFICLR2_NFI4_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFICLR2_NFI5 (w) */
#define RBA_REG_PSI5_NFICLR2_NFI5_POS                                      RBA_REG_PSI5_UL(5)
#define RBA_REG_PSI5_NFICLR2_NFI5_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFICLR2_NFI6 (w) */
#define RBA_REG_PSI5_NFICLR2_NFI6_POS                                      RBA_REG_PSI5_UL(6)
#define RBA_REG_PSI5_NFICLR2_NFI6_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFICLR2_NFI7 (w) */
#define RBA_REG_PSI5_NFICLR2_NFI7_POS                                      RBA_REG_PSI5_UL(7)
#define RBA_REG_PSI5_NFICLR2_NFI7_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFICLR2_NFI8 (w) */
#define RBA_REG_PSI5_NFICLR2_NFI8_POS                                      RBA_REG_PSI5_UL(8)
#define RBA_REG_PSI5_NFICLR2_NFI8_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFICLR2_NFI9 (w) */
#define RBA_REG_PSI5_NFICLR2_NFI9_POS                                      RBA_REG_PSI5_UL(9)
#define RBA_REG_PSI5_NFICLR2_NFI9_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFICLR2_NFI10 (w) */
#define RBA_REG_PSI5_NFICLR2_NFI10_POS                                     RBA_REG_PSI5_UL(10)
#define RBA_REG_PSI5_NFICLR2_NFI10_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFICLR2_NFI11 (w) */
#define RBA_REG_PSI5_NFICLR2_NFI11_POS                                     RBA_REG_PSI5_UL(11)
#define RBA_REG_PSI5_NFICLR2_NFI11_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFICLR2_NFI12 (w) */
#define RBA_REG_PSI5_NFICLR2_NFI12_POS                                     RBA_REG_PSI5_UL(12)
#define RBA_REG_PSI5_NFICLR2_NFI12_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFICLR2_NFI13 (w) */
#define RBA_REG_PSI5_NFICLR2_NFI13_POS                                     RBA_REG_PSI5_UL(13)
#define RBA_REG_PSI5_NFICLR2_NFI13_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFICLR2_NFI14 (w) */
#define RBA_REG_PSI5_NFICLR2_NFI14_POS                                     RBA_REG_PSI5_UL(14)
#define RBA_REG_PSI5_NFICLR2_NFI14_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFICLR2_NFI15 (w) */
#define RBA_REG_PSI5_NFICLR2_NFI15_POS                                     RBA_REG_PSI5_UL(15)
#define RBA_REG_PSI5_NFICLR2_NFI15_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFICLR2_NFI16 (w) */
#define RBA_REG_PSI5_NFICLR2_NFI16_POS                                     RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_NFICLR2_NFI16_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFICLR2_NFI17 (w) */
#define RBA_REG_PSI5_NFICLR2_NFI17_POS                                     RBA_REG_PSI5_UL(17)
#define RBA_REG_PSI5_NFICLR2_NFI17_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFICLR2_NFI18 (w) */
#define RBA_REG_PSI5_NFICLR2_NFI18_POS                                     RBA_REG_PSI5_UL(18)
#define RBA_REG_PSI5_NFICLR2_NFI18_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFICLR2_NFI19 (w) */
#define RBA_REG_PSI5_NFICLR2_NFI19_POS                                     RBA_REG_PSI5_UL(19)
#define RBA_REG_PSI5_NFICLR2_NFI19_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFICLR2_NFI20 (w) */
#define RBA_REG_PSI5_NFICLR2_NFI20_POS                                     RBA_REG_PSI5_UL(20)
#define RBA_REG_PSI5_NFICLR2_NFI20_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFICLR2_NFI21 (w) */
#define RBA_REG_PSI5_NFICLR2_NFI21_POS                                     RBA_REG_PSI5_UL(21)
#define RBA_REG_PSI5_NFICLR2_NFI21_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFICLR2_NFI22 (w) */
#define RBA_REG_PSI5_NFICLR2_NFI22_POS                                     RBA_REG_PSI5_UL(22)
#define RBA_REG_PSI5_NFICLR2_NFI22_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFICLR2_NFI23 (w) */
#define RBA_REG_PSI5_NFICLR2_NFI23_POS                                     RBA_REG_PSI5_UL(23)
#define RBA_REG_PSI5_NFICLR2_NFI23_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFICLR2_NFI24 (w) */
#define RBA_REG_PSI5_NFICLR2_NFI24_POS                                     RBA_REG_PSI5_UL(24)
#define RBA_REG_PSI5_NFICLR2_NFI24_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFICLR2_NFI25 (w) */
#define RBA_REG_PSI5_NFICLR2_NFI25_POS                                     RBA_REG_PSI5_UL(25)
#define RBA_REG_PSI5_NFICLR2_NFI25_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFICLR2_NFI26 (w) */
#define RBA_REG_PSI5_NFICLR2_NFI26_POS                                     RBA_REG_PSI5_UL(26)
#define RBA_REG_PSI5_NFICLR2_NFI26_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFICLR2_NFI27 (w) */
#define RBA_REG_PSI5_NFICLR2_NFI27_POS                                     RBA_REG_PSI5_UL(27)
#define RBA_REG_PSI5_NFICLR2_NFI27_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFICLR2_NFI28 (w) */
#define RBA_REG_PSI5_NFICLR2_NFI28_POS                                     RBA_REG_PSI5_UL(28)
#define RBA_REG_PSI5_NFICLR2_NFI28_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFICLR2_NFI29 (w) */
#define RBA_REG_PSI5_NFICLR2_NFI29_POS                                     RBA_REG_PSI5_UL(29)
#define RBA_REG_PSI5_NFICLR2_NFI29_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFICLR2_NFI30 (w) */
#define RBA_REG_PSI5_NFICLR2_NFI30_POS                                     RBA_REG_PSI5_UL(30)
#define RBA_REG_PSI5_NFICLR2_NFI30_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_NFICLR2_NFI31 (w) */
#define RBA_REG_PSI5_NFICLR2_NFI31_POS                                     RBA_REG_PSI5_UL(31)
#define RBA_REG_PSI5_NFICLR2_NFI31_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEICLR0_MEI0 (w) */
#define RBA_REG_PSI5_MEICLR0_MEI0_POS                                      RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_MEICLR0_MEI0_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEICLR0_MEI1 (w) */
#define RBA_REG_PSI5_MEICLR0_MEI1_POS                                      RBA_REG_PSI5_UL(1)
#define RBA_REG_PSI5_MEICLR0_MEI1_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEICLR0_MEI2 (w) */
#define RBA_REG_PSI5_MEICLR0_MEI2_POS                                      RBA_REG_PSI5_UL(2)
#define RBA_REG_PSI5_MEICLR0_MEI2_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEICLR0_MEI3 (w) */
#define RBA_REG_PSI5_MEICLR0_MEI3_POS                                      RBA_REG_PSI5_UL(3)
#define RBA_REG_PSI5_MEICLR0_MEI3_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEICLR0_MEI4 (w) */
#define RBA_REG_PSI5_MEICLR0_MEI4_POS                                      RBA_REG_PSI5_UL(4)
#define RBA_REG_PSI5_MEICLR0_MEI4_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEICLR0_MEI5 (w) */
#define RBA_REG_PSI5_MEICLR0_MEI5_POS                                      RBA_REG_PSI5_UL(5)
#define RBA_REG_PSI5_MEICLR0_MEI5_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEICLR0_MEI6 (w) */
#define RBA_REG_PSI5_MEICLR0_MEI6_POS                                      RBA_REG_PSI5_UL(6)
#define RBA_REG_PSI5_MEICLR0_MEI6_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEICLR0_MEI7 (w) */
#define RBA_REG_PSI5_MEICLR0_MEI7_POS                                      RBA_REG_PSI5_UL(7)
#define RBA_REG_PSI5_MEICLR0_MEI7_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEICLR0_MEI8 (w) */
#define RBA_REG_PSI5_MEICLR0_MEI8_POS                                      RBA_REG_PSI5_UL(8)
#define RBA_REG_PSI5_MEICLR0_MEI8_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEICLR0_MEI9 (w) */
#define RBA_REG_PSI5_MEICLR0_MEI9_POS                                      RBA_REG_PSI5_UL(9)
#define RBA_REG_PSI5_MEICLR0_MEI9_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEICLR0_MEI10 (w) */
#define RBA_REG_PSI5_MEICLR0_MEI10_POS                                     RBA_REG_PSI5_UL(10)
#define RBA_REG_PSI5_MEICLR0_MEI10_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEICLR0_MEI11 (w) */
#define RBA_REG_PSI5_MEICLR0_MEI11_POS                                     RBA_REG_PSI5_UL(11)
#define RBA_REG_PSI5_MEICLR0_MEI11_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEICLR0_MEI12 (w) */
#define RBA_REG_PSI5_MEICLR0_MEI12_POS                                     RBA_REG_PSI5_UL(12)
#define RBA_REG_PSI5_MEICLR0_MEI12_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEICLR0_MEI13 (w) */
#define RBA_REG_PSI5_MEICLR0_MEI13_POS                                     RBA_REG_PSI5_UL(13)
#define RBA_REG_PSI5_MEICLR0_MEI13_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEICLR0_MEI14 (w) */
#define RBA_REG_PSI5_MEICLR0_MEI14_POS                                     RBA_REG_PSI5_UL(14)
#define RBA_REG_PSI5_MEICLR0_MEI14_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEICLR0_MEI15 (w) */
#define RBA_REG_PSI5_MEICLR0_MEI15_POS                                     RBA_REG_PSI5_UL(15)
#define RBA_REG_PSI5_MEICLR0_MEI15_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEICLR0_MEI16 (w) */
#define RBA_REG_PSI5_MEICLR0_MEI16_POS                                     RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_MEICLR0_MEI16_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEICLR0_MEI17 (w) */
#define RBA_REG_PSI5_MEICLR0_MEI17_POS                                     RBA_REG_PSI5_UL(17)
#define RBA_REG_PSI5_MEICLR0_MEI17_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEICLR0_MEI18 (w) */
#define RBA_REG_PSI5_MEICLR0_MEI18_POS                                     RBA_REG_PSI5_UL(18)
#define RBA_REG_PSI5_MEICLR0_MEI18_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEICLR0_MEI19 (w) */
#define RBA_REG_PSI5_MEICLR0_MEI19_POS                                     RBA_REG_PSI5_UL(19)
#define RBA_REG_PSI5_MEICLR0_MEI19_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEICLR0_MEI20 (w) */
#define RBA_REG_PSI5_MEICLR0_MEI20_POS                                     RBA_REG_PSI5_UL(20)
#define RBA_REG_PSI5_MEICLR0_MEI20_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEICLR0_MEI21 (w) */
#define RBA_REG_PSI5_MEICLR0_MEI21_POS                                     RBA_REG_PSI5_UL(21)
#define RBA_REG_PSI5_MEICLR0_MEI21_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEICLR0_MEI22 (w) */
#define RBA_REG_PSI5_MEICLR0_MEI22_POS                                     RBA_REG_PSI5_UL(22)
#define RBA_REG_PSI5_MEICLR0_MEI22_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEICLR0_MEI23 (w) */
#define RBA_REG_PSI5_MEICLR0_MEI23_POS                                     RBA_REG_PSI5_UL(23)
#define RBA_REG_PSI5_MEICLR0_MEI23_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEICLR0_MEI24 (w) */
#define RBA_REG_PSI5_MEICLR0_MEI24_POS                                     RBA_REG_PSI5_UL(24)
#define RBA_REG_PSI5_MEICLR0_MEI24_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEICLR0_MEI25 (w) */
#define RBA_REG_PSI5_MEICLR0_MEI25_POS                                     RBA_REG_PSI5_UL(25)
#define RBA_REG_PSI5_MEICLR0_MEI25_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEICLR0_MEI26 (w) */
#define RBA_REG_PSI5_MEICLR0_MEI26_POS                                     RBA_REG_PSI5_UL(26)
#define RBA_REG_PSI5_MEICLR0_MEI26_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEICLR0_MEI27 (w) */
#define RBA_REG_PSI5_MEICLR0_MEI27_POS                                     RBA_REG_PSI5_UL(27)
#define RBA_REG_PSI5_MEICLR0_MEI27_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEICLR0_MEI28 (w) */
#define RBA_REG_PSI5_MEICLR0_MEI28_POS                                     RBA_REG_PSI5_UL(28)
#define RBA_REG_PSI5_MEICLR0_MEI28_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEICLR0_MEI29 (w) */
#define RBA_REG_PSI5_MEICLR0_MEI29_POS                                     RBA_REG_PSI5_UL(29)
#define RBA_REG_PSI5_MEICLR0_MEI29_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEICLR0_MEI30 (w) */
#define RBA_REG_PSI5_MEICLR0_MEI30_POS                                     RBA_REG_PSI5_UL(30)
#define RBA_REG_PSI5_MEICLR0_MEI30_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEICLR0_MEI31 (w) */
#define RBA_REG_PSI5_MEICLR0_MEI31_POS                                     RBA_REG_PSI5_UL(31)
#define RBA_REG_PSI5_MEICLR0_MEI31_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEICLR1_MEI0 (w) */
#define RBA_REG_PSI5_MEICLR1_MEI0_POS                                      RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_MEICLR1_MEI0_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEICLR1_MEI1 (w) */
#define RBA_REG_PSI5_MEICLR1_MEI1_POS                                      RBA_REG_PSI5_UL(1)
#define RBA_REG_PSI5_MEICLR1_MEI1_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEICLR1_MEI2 (w) */
#define RBA_REG_PSI5_MEICLR1_MEI2_POS                                      RBA_REG_PSI5_UL(2)
#define RBA_REG_PSI5_MEICLR1_MEI2_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEICLR1_MEI3 (w) */
#define RBA_REG_PSI5_MEICLR1_MEI3_POS                                      RBA_REG_PSI5_UL(3)
#define RBA_REG_PSI5_MEICLR1_MEI3_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEICLR1_MEI4 (w) */
#define RBA_REG_PSI5_MEICLR1_MEI4_POS                                      RBA_REG_PSI5_UL(4)
#define RBA_REG_PSI5_MEICLR1_MEI4_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEICLR1_MEI5 (w) */
#define RBA_REG_PSI5_MEICLR1_MEI5_POS                                      RBA_REG_PSI5_UL(5)
#define RBA_REG_PSI5_MEICLR1_MEI5_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEICLR1_MEI6 (w) */
#define RBA_REG_PSI5_MEICLR1_MEI6_POS                                      RBA_REG_PSI5_UL(6)
#define RBA_REG_PSI5_MEICLR1_MEI6_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEICLR1_MEI7 (w) */
#define RBA_REG_PSI5_MEICLR1_MEI7_POS                                      RBA_REG_PSI5_UL(7)
#define RBA_REG_PSI5_MEICLR1_MEI7_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEICLR1_MEI8 (w) */
#define RBA_REG_PSI5_MEICLR1_MEI8_POS                                      RBA_REG_PSI5_UL(8)
#define RBA_REG_PSI5_MEICLR1_MEI8_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEICLR1_MEI9 (w) */
#define RBA_REG_PSI5_MEICLR1_MEI9_POS                                      RBA_REG_PSI5_UL(9)
#define RBA_REG_PSI5_MEICLR1_MEI9_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEICLR1_MEI10 (w) */
#define RBA_REG_PSI5_MEICLR1_MEI10_POS                                     RBA_REG_PSI5_UL(10)
#define RBA_REG_PSI5_MEICLR1_MEI10_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEICLR1_MEI11 (w) */
#define RBA_REG_PSI5_MEICLR1_MEI11_POS                                     RBA_REG_PSI5_UL(11)
#define RBA_REG_PSI5_MEICLR1_MEI11_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEICLR1_MEI12 (w) */
#define RBA_REG_PSI5_MEICLR1_MEI12_POS                                     RBA_REG_PSI5_UL(12)
#define RBA_REG_PSI5_MEICLR1_MEI12_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEICLR1_MEI13 (w) */
#define RBA_REG_PSI5_MEICLR1_MEI13_POS                                     RBA_REG_PSI5_UL(13)
#define RBA_REG_PSI5_MEICLR1_MEI13_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEICLR1_MEI14 (w) */
#define RBA_REG_PSI5_MEICLR1_MEI14_POS                                     RBA_REG_PSI5_UL(14)
#define RBA_REG_PSI5_MEICLR1_MEI14_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEICLR1_MEI15 (w) */
#define RBA_REG_PSI5_MEICLR1_MEI15_POS                                     RBA_REG_PSI5_UL(15)
#define RBA_REG_PSI5_MEICLR1_MEI15_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEICLR1_MEI16 (w) */
#define RBA_REG_PSI5_MEICLR1_MEI16_POS                                     RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_MEICLR1_MEI16_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEICLR1_MEI17 (w) */
#define RBA_REG_PSI5_MEICLR1_MEI17_POS                                     RBA_REG_PSI5_UL(17)
#define RBA_REG_PSI5_MEICLR1_MEI17_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEICLR1_MEI18 (w) */
#define RBA_REG_PSI5_MEICLR1_MEI18_POS                                     RBA_REG_PSI5_UL(18)
#define RBA_REG_PSI5_MEICLR1_MEI18_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEICLR1_MEI19 (w) */
#define RBA_REG_PSI5_MEICLR1_MEI19_POS                                     RBA_REG_PSI5_UL(19)
#define RBA_REG_PSI5_MEICLR1_MEI19_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEICLR1_MEI20 (w) */
#define RBA_REG_PSI5_MEICLR1_MEI20_POS                                     RBA_REG_PSI5_UL(20)
#define RBA_REG_PSI5_MEICLR1_MEI20_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEICLR1_MEI21 (w) */
#define RBA_REG_PSI5_MEICLR1_MEI21_POS                                     RBA_REG_PSI5_UL(21)
#define RBA_REG_PSI5_MEICLR1_MEI21_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEICLR1_MEI22 (w) */
#define RBA_REG_PSI5_MEICLR1_MEI22_POS                                     RBA_REG_PSI5_UL(22)
#define RBA_REG_PSI5_MEICLR1_MEI22_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEICLR1_MEI23 (w) */
#define RBA_REG_PSI5_MEICLR1_MEI23_POS                                     RBA_REG_PSI5_UL(23)
#define RBA_REG_PSI5_MEICLR1_MEI23_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEICLR1_MEI24 (w) */
#define RBA_REG_PSI5_MEICLR1_MEI24_POS                                     RBA_REG_PSI5_UL(24)
#define RBA_REG_PSI5_MEICLR1_MEI24_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEICLR1_MEI25 (w) */
#define RBA_REG_PSI5_MEICLR1_MEI25_POS                                     RBA_REG_PSI5_UL(25)
#define RBA_REG_PSI5_MEICLR1_MEI25_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEICLR1_MEI26 (w) */
#define RBA_REG_PSI5_MEICLR1_MEI26_POS                                     RBA_REG_PSI5_UL(26)
#define RBA_REG_PSI5_MEICLR1_MEI26_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEICLR1_MEI27 (w) */
#define RBA_REG_PSI5_MEICLR1_MEI27_POS                                     RBA_REG_PSI5_UL(27)
#define RBA_REG_PSI5_MEICLR1_MEI27_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEICLR1_MEI28 (w) */
#define RBA_REG_PSI5_MEICLR1_MEI28_POS                                     RBA_REG_PSI5_UL(28)
#define RBA_REG_PSI5_MEICLR1_MEI28_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEICLR1_MEI29 (w) */
#define RBA_REG_PSI5_MEICLR1_MEI29_POS                                     RBA_REG_PSI5_UL(29)
#define RBA_REG_PSI5_MEICLR1_MEI29_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEICLR1_MEI30 (w) */
#define RBA_REG_PSI5_MEICLR1_MEI30_POS                                     RBA_REG_PSI5_UL(30)
#define RBA_REG_PSI5_MEICLR1_MEI30_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEICLR1_MEI31 (w) */
#define RBA_REG_PSI5_MEICLR1_MEI31_POS                                     RBA_REG_PSI5_UL(31)
#define RBA_REG_PSI5_MEICLR1_MEI31_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEICLR2_MEI0 (w) */
#define RBA_REG_PSI5_MEICLR2_MEI0_POS                                      RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_MEICLR2_MEI0_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEICLR2_MEI1 (w) */
#define RBA_REG_PSI5_MEICLR2_MEI1_POS                                      RBA_REG_PSI5_UL(1)
#define RBA_REG_PSI5_MEICLR2_MEI1_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEICLR2_MEI2 (w) */
#define RBA_REG_PSI5_MEICLR2_MEI2_POS                                      RBA_REG_PSI5_UL(2)
#define RBA_REG_PSI5_MEICLR2_MEI2_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEICLR2_MEI3 (w) */
#define RBA_REG_PSI5_MEICLR2_MEI3_POS                                      RBA_REG_PSI5_UL(3)
#define RBA_REG_PSI5_MEICLR2_MEI3_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEICLR2_MEI4 (w) */
#define RBA_REG_PSI5_MEICLR2_MEI4_POS                                      RBA_REG_PSI5_UL(4)
#define RBA_REG_PSI5_MEICLR2_MEI4_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEICLR2_MEI5 (w) */
#define RBA_REG_PSI5_MEICLR2_MEI5_POS                                      RBA_REG_PSI5_UL(5)
#define RBA_REG_PSI5_MEICLR2_MEI5_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEICLR2_MEI6 (w) */
#define RBA_REG_PSI5_MEICLR2_MEI6_POS                                      RBA_REG_PSI5_UL(6)
#define RBA_REG_PSI5_MEICLR2_MEI6_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEICLR2_MEI7 (w) */
#define RBA_REG_PSI5_MEICLR2_MEI7_POS                                      RBA_REG_PSI5_UL(7)
#define RBA_REG_PSI5_MEICLR2_MEI7_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEICLR2_MEI8 (w) */
#define RBA_REG_PSI5_MEICLR2_MEI8_POS                                      RBA_REG_PSI5_UL(8)
#define RBA_REG_PSI5_MEICLR2_MEI8_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEICLR2_MEI9 (w) */
#define RBA_REG_PSI5_MEICLR2_MEI9_POS                                      RBA_REG_PSI5_UL(9)
#define RBA_REG_PSI5_MEICLR2_MEI9_LEN                                      RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEICLR2_MEI10 (w) */
#define RBA_REG_PSI5_MEICLR2_MEI10_POS                                     RBA_REG_PSI5_UL(10)
#define RBA_REG_PSI5_MEICLR2_MEI10_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEICLR2_MEI11 (w) */
#define RBA_REG_PSI5_MEICLR2_MEI11_POS                                     RBA_REG_PSI5_UL(11)
#define RBA_REG_PSI5_MEICLR2_MEI11_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEICLR2_MEI12 (w) */
#define RBA_REG_PSI5_MEICLR2_MEI12_POS                                     RBA_REG_PSI5_UL(12)
#define RBA_REG_PSI5_MEICLR2_MEI12_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEICLR2_MEI13 (w) */
#define RBA_REG_PSI5_MEICLR2_MEI13_POS                                     RBA_REG_PSI5_UL(13)
#define RBA_REG_PSI5_MEICLR2_MEI13_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEICLR2_MEI14 (w) */
#define RBA_REG_PSI5_MEICLR2_MEI14_POS                                     RBA_REG_PSI5_UL(14)
#define RBA_REG_PSI5_MEICLR2_MEI14_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEICLR2_MEI15 (w) */
#define RBA_REG_PSI5_MEICLR2_MEI15_POS                                     RBA_REG_PSI5_UL(15)
#define RBA_REG_PSI5_MEICLR2_MEI15_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEICLR2_MEI16 (w) */
#define RBA_REG_PSI5_MEICLR2_MEI16_POS                                     RBA_REG_PSI5_UL(16)
#define RBA_REG_PSI5_MEICLR2_MEI16_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEICLR2_MEI17 (w) */
#define RBA_REG_PSI5_MEICLR2_MEI17_POS                                     RBA_REG_PSI5_UL(17)
#define RBA_REG_PSI5_MEICLR2_MEI17_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEICLR2_MEI18 (w) */
#define RBA_REG_PSI5_MEICLR2_MEI18_POS                                     RBA_REG_PSI5_UL(18)
#define RBA_REG_PSI5_MEICLR2_MEI18_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEICLR2_MEI19 (w) */
#define RBA_REG_PSI5_MEICLR2_MEI19_POS                                     RBA_REG_PSI5_UL(19)
#define RBA_REG_PSI5_MEICLR2_MEI19_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEICLR2_MEI20 (w) */
#define RBA_REG_PSI5_MEICLR2_MEI20_POS                                     RBA_REG_PSI5_UL(20)
#define RBA_REG_PSI5_MEICLR2_MEI20_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEICLR2_MEI21 (w) */
#define RBA_REG_PSI5_MEICLR2_MEI21_POS                                     RBA_REG_PSI5_UL(21)
#define RBA_REG_PSI5_MEICLR2_MEI21_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEICLR2_MEI22 (w) */
#define RBA_REG_PSI5_MEICLR2_MEI22_POS                                     RBA_REG_PSI5_UL(22)
#define RBA_REG_PSI5_MEICLR2_MEI22_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEICLR2_MEI23 (w) */
#define RBA_REG_PSI5_MEICLR2_MEI23_POS                                     RBA_REG_PSI5_UL(23)
#define RBA_REG_PSI5_MEICLR2_MEI23_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEICLR2_MEI24 (w) */
#define RBA_REG_PSI5_MEICLR2_MEI24_POS                                     RBA_REG_PSI5_UL(24)
#define RBA_REG_PSI5_MEICLR2_MEI24_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEICLR2_MEI25 (w) */
#define RBA_REG_PSI5_MEICLR2_MEI25_POS                                     RBA_REG_PSI5_UL(25)
#define RBA_REG_PSI5_MEICLR2_MEI25_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEICLR2_MEI26 (w) */
#define RBA_REG_PSI5_MEICLR2_MEI26_POS                                     RBA_REG_PSI5_UL(26)
#define RBA_REG_PSI5_MEICLR2_MEI26_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEICLR2_MEI27 (w) */
#define RBA_REG_PSI5_MEICLR2_MEI27_POS                                     RBA_REG_PSI5_UL(27)
#define RBA_REG_PSI5_MEICLR2_MEI27_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEICLR2_MEI28 (w) */
#define RBA_REG_PSI5_MEICLR2_MEI28_POS                                     RBA_REG_PSI5_UL(28)
#define RBA_REG_PSI5_MEICLR2_MEI28_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEICLR2_MEI29 (w) */
#define RBA_REG_PSI5_MEICLR2_MEI29_POS                                     RBA_REG_PSI5_UL(29)
#define RBA_REG_PSI5_MEICLR2_MEI29_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEICLR2_MEI30 (w) */
#define RBA_REG_PSI5_MEICLR2_MEI30_POS                                     RBA_REG_PSI5_UL(30)
#define RBA_REG_PSI5_MEICLR2_MEI30_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_MEICLR2_MEI31 (w) */
#define RBA_REG_PSI5_MEICLR2_MEI31_POS                                     RBA_REG_PSI5_UL(31)
#define RBA_REG_PSI5_MEICLR2_MEI31_LEN                                     RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDMLxy_CRCI (RH) */
#define RBA_REG_PSI5_RDMLxy_CRCI_POS                                       RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_RDMLxy_CRCI_LEN                                       RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDMLxy_CRC (RH) */
#define RBA_REG_PSI5_RDMLxy_CRC_POS                                        RBA_REG_PSI5_UL(1)
#define RBA_REG_PSI5_RDMLxy_CRC_LEN                                        RBA_REG_PSI5_UL(3)

/* RBA_REG_PSI5_RDMLxy_RD (RH) */
#define RBA_REG_PSI5_RDMLxy_RD_POS                                         RBA_REG_PSI5_UL(4)
#define RBA_REG_PSI5_RDMLxy_RD_LEN                                         RBA_REG_PSI5_UL(28)

/* RBA_REG_PSI5_RDMHxy_TS (RH) */
#define RBA_REG_PSI5_RDMHxy_TS_POS                                         RBA_REG_PSI5_UL(0)
#define RBA_REG_PSI5_RDMHxy_TS_LEN                                         RBA_REG_PSI5_UL(24)

/* RBA_REG_PSI5_RDMHxy_SC (RH) */
#define RBA_REG_PSI5_RDMHxy_SC_POS                                         RBA_REG_PSI5_UL(24)
#define RBA_REG_PSI5_RDMHxy_SC_LEN                                         RBA_REG_PSI5_UL(3)

/* RBA_REG_PSI5_RDMHxy_TEI (RH) */
#define RBA_REG_PSI5_RDMHxy_TEI_POS                                        RBA_REG_PSI5_UL(27)
#define RBA_REG_PSI5_RDMHxy_TEI_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDMHxy_NBI (RH) */
#define RBA_REG_PSI5_RDMHxy_NBI_POS                                        RBA_REG_PSI5_UL(28)
#define RBA_REG_PSI5_RDMHxy_NBI_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDMHxy_MEI (RH) */
#define RBA_REG_PSI5_RDMHxy_MEI_POS                                        RBA_REG_PSI5_UL(29)
#define RBA_REG_PSI5_RDMHxy_MEI_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDMHxy_NFI (RH) */
#define RBA_REG_PSI5_RDMHxy_NFI_POS                                        RBA_REG_PSI5_UL(30)
#define RBA_REG_PSI5_RDMHxy_NFI_LEN                                        RBA_REG_PSI5_UL(1)

/* RBA_REG_PSI5_RDMHxy_RMI (RH) */
#define RBA_REG_PSI5_RDMHxy_RMI_POS                                        RBA_REG_PSI5_UL(31)
#define RBA_REG_PSI5_RDMHxy_RMI_LEN                                        RBA_REG_PSI5_UL(1)

#endif

/*<RBHead>
 ***********************************************************************************************************************
 * List of changes
 *
 * $History$
 *
 ***********************************************************************************************************************
</RBHead>*/

/*<RBHead>
 ***********************************************************************************************************************
 * End of header file: $Name______:$
 ***********************************************************************************************************************
</RBHead>*/
