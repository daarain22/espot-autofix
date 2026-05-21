/*<RBHead>
 ***************************************************************************************************
 *
 * (C) All rights reserved by ROBERT BOSCH GMBH, STUTTGART
 *
 ***************************************************************************************************
 *
 *    __   __   ___  ___
 *   /_ / /  / /__  /    /__/
 *  /__/ /__/ __ / /__  /  /
 *
 ***************************************************************************************************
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
 * $FDEF______:$
 *
 ***************************************************************************************************
</RBHead>*/

#ifndef DELIB_ELECACTRVDPOSNGOVRLIB_H
#define DELIB_ELECACTRVDPOSNGOVRLIB_H

#if (COL_ELECACTR_FEAT == 1)

  void ActrLib_VDPosGov1(ActrLib_VDPOSGOV1_msg           *msg,
                         ActrLib_VDPOSGOV2_msg     const *msg2,
                         DELib_ElecActr_Cal_t      const *cal,
                         ActrLib_VDPOSGOV1_mp             *mp,
                         ActrLib_VDPOSGOV1_stat          *stat1,
                         DevLib_PWMOutPar_t        const *pwmout,
                         uint32                           swtConf_C,
                         uint32                           swtConf2_C,
                         sint32                           Dt);


#endif /*delib_elecvdposgovrlib*/
#endif
