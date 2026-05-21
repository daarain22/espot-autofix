#
####################################################################################################
#
# (C) All rights reserved by ROBERT BOSCH GMBH, STUTTGART
#
####################################################################################################
#
#   __   __   ___  ___
#  /_ / /  / /__  /   /__/
# /__/ /__/ __ / /__ /  /
#
# C O R E
#
####################################################################################################
#

#package dsm_rdy;
#require Exporter;

#@ISA       = qw(Exporter);
#use strict;

# if group names change, keep synchronous with this variables, because they are used
# for direct referencing of groups in the script.
my $FlSysGrpName = 'FlSys';
my $FlSysNonContGrpName = 'FlSys_NonCont';

# flag for generating system constant
my $FlSysNonContGrpsFound = 0;

# default sizes for all readiness groups and sequence order numbers
my %DSMRdy = (
              Misf       =>{# GS and DS
                             FID_INH_SIZE => 0,
                             ENV_COND_SIZE => 0,
                             SIZE_PID41 => 0,
                             SIZE => 15,
                             SEQU => 0,
                             UNUSED => 0,
                           },
              FlSys      => {# GS and DS
                             FID_INH_SIZE => 0,
                             ENV_COND_SIZE => 0,
                             SIZE_PID41 => 0,
                             SIZE => 15,
                             SEQU => 1,
                             UNUSED => 0,
                           },
              ComprCmpnt => {# GS and DS
                             FID_INH_SIZE => 0,
                             ENV_COND_SIZE => 0,
                             SIZE_PID41 => 0,
                             SIZE => 15,
                             SEQU => 2,
                             UNUSED => 0,
                           },
              Cat        => {# GS
                             FID_INH_SIZE => 0,
                             ENV_COND_SIZE => 0,
                             SIZE_PID41 => 0,
                             SIZE => 15,
                             SEQU => 3,
                             UNUSED => 0,
                           },
              HCCat      => {# DS
                             FID_INH_SIZE => 0,
                             ENV_COND_SIZE => 0,
                             SIZE_PID41 => 0,
                             SIZE => 15,
                             SEQU => 3,
                             UNUSED => 0,
                           },                           
              HtCat      => {# GS
                             FID_INH_SIZE => 0,
                             ENV_COND_SIZE => 0,
                             SIZE_PID41 => 0,
                             SIZE => 15,
                             SEQU => 4,
                             UNUSED => 0,
                           },
              NOxCat     => {# DS
                             FID_INH_SIZE => 0,
                             ENV_COND_SIZE => 0,
                             SIZE_PID41 => 0,
                             SIZE => 15,
                             SEQU => 4,
                             UNUSED => 0,
                           },                           
              EvpSys     => {# GS
                             FID_INH_SIZE => 0,
                             ENV_COND_SIZE => 0,
                             SIZE_PID41 => 0,
                             SIZE => 15,
                             SEQU => 5,
                             UNUSED => 0,
                           },
              Resv       => {# DS
                             FID_INH_SIZE => 0,
                             ENV_COND_SIZE => 0,
                             SIZE_PID41 => 0,
                             SIZE => 15,
                             SEQU => 5,
                             UNUSED => 0,
                           },
              SecAirSys  => {# GS
                             FID_INH_SIZE => 0,
                             ENV_COND_SIZE => 0,
                             SIZE_PID41 => 0,
                             SIZE => 15,
                             SEQU => 6,
                             UNUSED => 0,
                           },
              BP         => {# DS
                             FID_INH_SIZE => 0,
                             ENV_COND_SIZE => 0,
                             SIZE_PID41 => 0,
                             SIZE => 15,
                             SEQU => 6,
                             UNUSED => 0,
                           },                           
              AC         => {# GS and DS
                             FID_INH_SIZE => 0,
                             ENV_COND_SIZE => 0,
                             SIZE_PID41 => 0,
                             SIZE => 15,
                             SEQU => 7,
                             UNUSED => 0,
                           },
              O2Sens     => {# GS
                             FID_INH_SIZE => 0,
                             ENV_COND_SIZE => 0,
                             SIZE_PID41 => 0,
                             SIZE => 15,
                             SEQU => 8,
                             UNUSED => 0,
                           },
              EGSens     => {# DS
                             FID_INH_SIZE => 0,
                             ENV_COND_SIZE => 0,
                             SIZE_PID41 => 0,
                             SIZE => 15,
                             SEQU => 8,
                             UNUSED => 0,
                           },                           
              O2SensHt   => {# GS
                             FID_INH_SIZE => 0,
                             ENV_COND_SIZE => 0,
                             SIZE_PID41 => 0,
                             SIZE => 15,
                             SEQU => 9,
                             UNUSED => 0,
                           },
              PMFlt       => {# DS
                             FID_INH_SIZE => 0,
                             ENV_COND_SIZE => 0,
                             SIZE_PID41 => 0,
                             SIZE => 15,
                             SEQU => 9,
                             UNUSED => 0,
                           },
              EGR        => {# GS and DS
                             FID_INH_SIZE => 0,
                             ENV_COND_SIZE => 0,
                             SIZE_PID41 => 0,
                             SIZE => 15,
                             SEQU => 10,
                             UNUSED => 0,
                           },
             );

# with DSMRDY_ENGSPEC_SY == 0 same groups for GS and DS
my %DSMRdyGroups_common = (
              Misf       =>0, # usage depending on CMBTYP_SY
              FlSys      =>0, # usage depending on CMBTYP_SY
              ComprCmpnt =>0, # usage depending on CMBTYP_SY
              Cat        =>1,
              HtCat      =>1,
              EvpSys     =>1,
              SecAirSys  =>1,
              AC         =>0,
              O2Sens     =>1,
              O2SensHt   =>1,
              EGR        =>1,
             );

# GS SAE J1979 groups and usage
my %DSMRdyGroups_GS = (
              Misf       =>0,
              FlSys      =>0, # may be changed later in skript
              ComprCmpnt =>0,
              Cat        =>1,
              HtCat      =>1,
              EvpSys     =>1,
              SecAirSys  =>1,
              AC         =>0,
              O2Sens     =>1,
              O2SensHt   =>1,
              EGR        =>1,
             );

# DS SAE J1979 groups and usage
my %DSMRdyGroups_DS = (
              Misf       =>1, 
              FlSys      =>1, # may be changed later in skript
              ComprCmpnt =>1, 
              HCCat      =>1,                           
              NOxCat     =>1,                           
              Resv       =>0,
              BP         =>1,                           
              AC         =>0,
              EGSens     =>1,                           
              PMFlt      =>1,
              EGR        =>1,
             );


sub ProcessRdyDefinitions
{
    # parameter passing:
    my $PtHash       =  $_[0];    # Hash wich contains all definitions after analyse call
    my $ctBorder     =  $_[1];    # array with border numbers between groups


    my $name;
    my $ElemName;
    my $buffer;
    my $buffer2;
    my $buffer3;
    my $Count;

    ## for enable status calulcation of PID41 ##
    my $FIdInhSize;
    my $GlblEnvSize;
    my $FIdInhSup = 0;
    my $GlblEnvSup = 0;

    if ($$PtHash{Out}->{SYSCONST}->{CMBTYP_SY} == $$PtHash{Out}->{SYSCONST}->{CMBTYP_DS} )
    {
        # groups used by DS with DSMRDY_ENGSPEC_SY == 0
        $DSMRdyGroups_common{Misf} = 1;
        $DSMRdyGroups_common{FlSys} = 1;
        $DSMRdyGroups_common{ComprCmpnt} = 1;        
    }
    
    # with 2009 change of SAE J1979, FlSys group needs to be used for GS and DS
    if (($$PtHash{Out}->{SYSCONST}->{DSMRDY_VERS_SC} + 0) > 0) {
        
        # mark group FlSys as used for GS
        $DSMRdyGroups_GS{FlSys} = 1;
    }

    # if 2009 change of SAE J1979 is selected and ReadOnly option for DSMRDY_Grp labels is disabled,
    # ReadOnly option for ForceMasks must not be enabled, since we can not provide a default value
    # which is correct in all situations in this case. So cancel build process with error message.
    if ( 
          (($$PtHash{Out}->{SYSCONST}->{DSMRDY_VERS_SC} + 0) > 0) &&
          ($$PtHash{DSM}->{DSM_CONF}->{OPTIONS}->{DSM_CONF_READONLY_LABELS}->{DSMRDYGRP} == 0) &&
          ($$PtHash{DSM}->{DSM_CONF}->{OPTIONS}->{DSM_CONF_READONLY_LABELS}->{DSMRDY} > 0)
       )
    {
        # Terminate script processing and output error message
        &errorLog("DSMRdy: ReadOnly option for DSMRdy_Grp-Labels (DSMRDYGRP) is disabled ".
                  "but ReadOnly option for DSMRdy ForceMasks (DSMRDY) is enabled.\n".
                  "Since it is not possible to provide default values for the ForceMasks ".
                  "which are always valid in this case, this combination is not allowed.",
                  '',
                  'DSMRdy', 
                  'DSM_Conf_Inconsist');
    }
    
    
################################################################################
# Process list size definitions
################################################################################

    if (exists  $$PtHash{DSM}->{DSM_RDY_CONF_LST})
    {
       my %CheckDouble = ();   # hash for checking of double definitions

       foreach $name (@{$$PtHash{DSM}->{DSM_RDY_CONF_LST}} )
       {
           # check first whether the information is complete and syntax is ok
           # copy all information into a hash which can be assigned via the element name
           # and destroy the orignal information then

           if (!(exists $name->{DSM_RDY_CONF_LST_SIZE}->{content}))
             {
               &errorLog("DSM_RDY_CONF_LST definition without"
                        ." DSM_RDY_CONF_LST_SIZE definition found",
                         $name->{FileRef}, $name->{Module}, 'DSM_Gen_ReqTagMis');
             };
             # copy into local var for easy access
             $buffer = $name->{DSM_RDY_CONF_LST_SIZE}->{content};
             if (exists $name->{DSM_RDY_CONF_LST_PID41_SIZE}->{content})
             {
                $buffer3 = $name->{DSM_RDY_CONF_LST_PID41_SIZE}->{content};

                &processLog("DSM_RDY_CONF_LST_PID41_SIZE feature not supported any longer!\n"
                            ,$name->{FileRef}, $name->{Module}, 'DSM_Gen_OldFeature');
                # feature is disabled in dsm_rdy.dump and C code           
                 
             }
             else
             {
                 $buffer3 = 0;
             }

             if (exists $name->{DSM_RDY_CONF_FINAL_FLAG_FIDINH_ARRAYSIZE}->{content})
             {
                 $FIdInhSize = $name->{DSM_RDY_CONF_FINAL_FLAG_FIDINH_ARRAYSIZE}->{content}; 
             }
             else
             {
                 $FIdInhSize = 0;
             }

             if (exists $name->{DSM_RDY_CONF_FINAL_FLAG_ENVCOND_ARRAYSIZE}->{content})
             {
                 $GlblEnvSize = $name->{DSM_RDY_CONF_FINAL_FLAG_ENVCOND_ARRAYSIZE}->{content}; 
             }
             else
             {
                 $GlblEnvSize = 0;
             }



             # remove eventual blanks
             $buffer =~ s/ //sg;
             $buffer3 =~ s/ //sg;
             $FIdInhSize =~ s/ //sg;
             $GlblEnvSize =~ s/ //sg;

             # check that size is a number
             unless($buffer =~ m/\A\d+\z/s)
             {
                 &errorLog("DSM_RDY_CONF_LST_SIZE definition contains "
                         . "incorrect value $buffer\n"
                          ."Only numbers are allowed.",
                           $name->{FileRef}, $name->{Module}, 'DSM_Gen_InvContent');
             }
             unless($buffer3 =~ m/\A\d+\z/s)
             {
                 &errorLog("DSM_RDY_CONF_LST_PID41_SIZE definition contains "
                         . "incorrect value $buffer3\n"
                          ."Only numbers are allowed.",
                           $name->{FileRef}, $name->{Module}, 'DSM_Gen_InvContent');
             }

             unless($FIdInhSize =~ m/\A\d+\z/s)
             {
                 &errorLog("DSM_RDY_CONF_FINAL_FLAG_FIDINH_ARRAYSIZE definition contains "
                         . "incorrect value $FIdInhSize\n"
                          ."Only numbers are allowed.",
                           $name->{FileRef}, $name->{Module}, 'DSM_Gen_InvContent');
             }


             unless($GlblEnvSize =~ m/\A\d+\z/s)
             {
                 &errorLog("DSM_RDY_CONF_FINAL_FLAG_ENVCOND_ARRAYSIZE definition contains "
                         . "incorrect value $GlblEnvSize\n"
                          ."Only numbers are allowed.",
                           $name->{FileRef}, $name->{Module}, 'DSM_Gen_InvContent');
             }




           if (!(exists $name->{DSM_RDY_CONF_LST_GRP}->{content}))
             {
               &errorLog("DSM_RDY_CONF_LST definition without "
                        ."DSM_RDY_CONF_LST_GRP definition found",
                         $name->{FileRef}, $name->{Module}, 'DSM_Gen_ReqTagMis');
             };

           if (!(exists $DSMRdy{
                                $name->{DSM_RDY_CONF_LST_GRP}->{content}
                                }))
             {
               &errorLog("DSM_RDY_CONF_LST_GRP definition contains"
                        ." $name->{DSM_RDY_CONF_LST_GRP}->{content} which is no valid group keyword.\n",
                         $name->{FileRef}, $name->{Module}, 'DSM_Gen_InvContent');
             }
           # check for double definitions
           if (exists  $CheckDouble{$name->{DSM_RDY_CONF_LST_GRP}->{content}})
           {
             &errorLog("DSM_RDY_CONF_LST_GRP definition contains"
                      ." $name->{DSM_RDY_CONF_LST_GRP}->{content} which is defined double.\n"
                      ."previous definition in $CheckDouble{$name->{DSM_RDY_CONF_LST_GRP}->{content}}",
                       $name->{FileRef}, $name->{Module}, 'DSM_Gen_ElemDouble');
           }
           else
           {
               # store place of occurance to have qualified error message on double def.
               $CheckDouble{$name->{DSM_RDY_CONF_LST_GRP}->{content}}= $name->{FileRef};
           }

           if ($FIdInhSize > 0)
           {
                $FIdInhSup = 1;
           }

           if ($GlblEnvSize > 0)
           {
                $GlblEnvSup = 1;
           }


           # now replace default value (ensure size of each list > 0)
           if (($buffer + 0) > 0)
           {
                $DSMRdy{$name->{DSM_RDY_CONF_LST_GRP}->{content}}->{SIZE} = $buffer;
           }
           else
           {
                $DSMRdy{$name->{DSM_RDY_CONF_LST_GRP}->{content}}->{SIZE} = 1;
           }
           #remove PID41 exclusive DFCs $DSMRdy{$name->{DSM_RDY_CONF_LST_GRP}->{content}}->{SIZE_PID41} = $buffer3;
           $DSMRdy{$name->{DSM_RDY_CONF_LST_GRP}->{content}}->{SIZE_PID41} = 0;
           $DSMRdy{$name->{DSM_RDY_CONF_LST_GRP}->{content}}->{FID_INH_SIZE} = $FIdInhSize;
           $DSMRdy{$name->{DSM_RDY_CONF_LST_GRP}->{content}}->{ENV_COND_SIZE} = $GlblEnvSize;
        }

    }

    $$PtHash{Out}->{RDY_FINAL}->{DSM_RDY_FIDINH_SUP}=$FIdInhSup;
    $$PtHash{Out}->{RDY_FINAL}->{DSM_RDY_ENVCOND_SUP}=$GlblEnvSup;

################################################################################
# standard configuration, count group size and pre calibrate
################################################################################

    if ($$PtHash{Out}->{StandardConfig}->{DSM_STANDARD_CONFIG_DSMRDY} == 1)
    {
        # Create list to store DFCs with group FlSys_NonCont
        my @flSysNonCont_a;
    
        foreach my $grp (keys %DSMRdy)
        {
            my @dummy_a;
            $DSMRdy{$grp}->{DFCs} = \@dummy_a;
        }

        #collect the DFCs configured for a readiness group
        foreach my $dfc (keys %{$$PtHash{Out}->{DFCbyName}})
        {
            my $dfcElemRef_ph = $$PtHash{Out}->{DFCbyName}->{$dfc}->{ElemRef};
            if (exists $dfcElemRef_ph->{DSM_READY_GRP})
            {
                my $group = &trim($dfcElemRef_ph->{DSM_READY_GRP}->{content});
                
                $$PtHash{Out}->{DFCbyName}->{$dfc}->{READY_GRP} = $group;
                if (exists $DSMRdy{$group})
                {
                    my @dfc_a = split /,/, &replaceArray($dfc);
                    push @{$DSMRdy{$group}->{DFCs}}, @dfc_a;
                }
                elsif ( ($group eq $FlSysNonContGrpName) && 
                        (($$PtHash{Out}->{SYSCONST}->{"DSMRDY_VERS_SC"} + 0) > 0) ) 
                {
                    # special handling for group "FlSys_NonCont"
                    # Store in external list first
                    my @dfc_a = split /,/, &replaceArray($dfc);
                    push @flSysNonCont_a, @dfc_a;
                    
                    # set flag for system constant
                    $FlSysNonContGrpsFound = 1;
                    
                }
                elsif ($group ne 'None')
                {
                    &errorLog("DFC definition ".  $dfc
                             ." does contain an invalid readiness group ". $group,
                              $dfcElemRef_ph->{FileRef}, $dfcElemRef_ph->{Module}, 'DSM_Gen_InvContent');
                }
            }
            else
            {
                $$PtHash{Out}->{DFCbyName}->{$dfc}->{READY_GRP} = 'None';
            }
        }
        
        # Check if DSMRDY_VERS_SC > 0 <=> support for FlSys_NonCont DFCs enabled
        if (($$PtHash{Out}->{SYSCONST}->{"DSMRDY_VERS_SC"} + 0) > 0)
        {
            # if non continuous fuel system diagnoses were found, replace all continuous FlSys diagnoses
            if ($FlSysNonContGrpsFound == 1) 
            {
                # exchange list of DFCs
                $DSMRdy{$FlSysGrpName}->{DFCs} = \@flSysNonCont_a;
            }
            # if no non continuous fuel system diagnoses were found, set group FlSys empty
            else 
            {
                # replace content of list by one element "DFC_Unused"
                @{$DSMRdy{$FlSysGrpName}->{DFCs}} = ('DFC_Unused');
            }
        }
        
    }
    else 
    {
        # if standard config is not active and DSMRDYGRP Read-only attribute is set, the script
        # should terminate, since no one would be able to fill the Ready-Groups with DFCs.
        if ($$PtHash{DSM}->{DSM_CONF}->{OPTIONS}->{DSM_CONF_READONLY_LABELS}->{DSMRDYGRP} > 0) {
            
            # Terminate script processing and output error message
            &errorLog("DSMRdy: Standard configuration for DSMRdy is inactive and ".
                      "Read-Only option for DSMRdy_Grp-Labels is set. This is not allowed ".
                      "since DSMRdy can not be calibrated with this setting.\n".
                      "Either activate standard configuration or deactivate Read-Only option",
                      '',
                      'DSMRdy', 
                      'DSM_Conf_Inconsist');
        }
    }

################################################################################
# reduce %DSMRdy to used groups
################################################################################   
    
    my $rdyGrpReq_ph;
    if ( $$PtHash{Out}->{SYSCONST}->{DSMRDY_ENGSPEC_SY} == 0)
    {
        $rdyGrpReq_ph = \%DSMRdyGroups_common;
    }
    else
    {
        if ($$PtHash{Out}->{SYSCONST}->{CMBTYP_SY} == $$PtHash{Out}->{SYSCONST}->{CMBTYP_DS})
        {
            # DS
            $rdyGrpReq_ph = \%DSMRdyGroups_DS;
        }
        else
        {
            # GS
            $rdyGrpReq_ph = \%DSMRdyGroups_GS;
        }
    }

    foreach my $grp (keys %DSMRdy)
    {
        if (exists $rdyGrpReq_ph->{$grp})
        {        
            if ($rdyGrpReq_ph->{$grp} == 0)
            {
                # mark group as unused
                $DSMRdy{$grp}->{UNUSED} = 1;

                # generate info if DFCs were assigned
                if ($$PtHash{Out}->{StandardConfig}->{DSM_STANDARD_CONFIG_DSMRDY} == 1)
                {
                    if (@{$DSMRdy{$grp}->{DFCs}} > 0)
                    {
                        &infoLog("Readiness group $grp containing the DFCs".&getComSepList($DSMRdy{$grp}->{DFCs})
                        ." is not used \n"
                        ,'','','DSM_DFC_RdyGrpNotUsed');                        
                    }                
                }

                # reduce DFC list to DFC_Unused
                @{$DSMRdy{$grp}->{DFCs}} = ('DFC_Unused');                
            }
        }
        else
        {
            # generate info if DFCs were assigned
            if ($$PtHash{Out}->{StandardConfig}->{DSM_STANDARD_CONFIG_DSMRDY} == 1)
            {
                if (@{$DSMRdy{$grp}->{DFCs}} > 0)
                {
                    &infoLog("Readiness group $grp containing the DFCs".&getComSepList($DSMRdy{$grp}->{DFCs})
                    ."  is removed \n"
                    ,'','','DSM_DFC_RdyGrpNotUsed');                        
                    
                }                
            }            
        
            # remove group because it must not be allocated
            delete $DSMRdy{$grp}; 
        }
    }

    if ($$PtHash{Out}->{StandardConfig}->{DSM_STANDARD_CONFIG_DSMRDY} == 1)
    {
        #make sure that at least one element for each group exists and determine the group size
        foreach my $grp (keys %DSMRdy)
        {            
            if (@{$DSMRdy{$grp}->{DFCs}} < 1)
            {
                push @{$DSMRdy{$grp}->{DFCs}}, 'DFC_Unused';
            }

            if (   ($$PtHash{DSM}->{DSM_CONF}->{OPTIONS}->{DSM_CONF_READONLY_LABELS}->{DSMRDYGRP} > 0)
                 ||($DSMRdy{$grp}->{UNUSED} > 0) 
                )
            
            {
                # size is fixed by precalibration
                $DSMRdy{$grp}->{SIZE} = @{$DSMRdy{$grp}->{DFCs}};

                if ($DSMRdy{$grp}->{UNUSED} == 1)
                {
                    # fix also SIZE_PID41 for unused groups
                    $DSMRdy{$grp}->{SIZE_PID41} = 0;
                }
                
            }
            else
            {
                # size should be max of precalibration and configuration value

                # fill DFC list if necessary
                my $size = scalar (@{$DSMRdy{$grp}->{DFCs}});
                for (; $size < $DSMRdy{$grp}->{SIZE}; $size++)
                {
                    push @{$DSMRdy{$grp}->{DFCs}}, 'DFC_Unused';
                }

                $DSMRdy{$grp}->{SIZE} = @{$DSMRdy{$grp}->{DFCs}};                
            }             
        }    
    }

################################################################################
# evaluate the start offset for each group within the global list
################################################################################   

    my $sum = 0;
    my $sum2 = 0;
    my $sum3 = 0;
    foreach $name ( sort {$DSMRdy{ ${a}}->{SEQU}
                    <=>
                    $DSMRdy{ ${b}}->{SEQU} }
                      (keys %DSMRdy) )
    {
        $sum += $DSMRdy{$name}->{SIZE};
        $DSMRdy{$name}->{SUMM} = $sum;
        $sum += $DSMRdy{$name}->{SIZE_PID41};
        $DSMRdy{$name}->{SUMM_PID41} = $sum;

        $sum2 += $DSMRdy{$name}->{FID_INH_SIZE};
        $DSMRdy{$name}->{FID_INH_SUMM} = $sum2;

        $sum3 += $DSMRdy{$name}->{ENV_COND_SIZE};
        $DSMRdy{$name}->{ENV_COND_SUMM} = $sum3;

    }


### make list of readiness groups visible for global generate module
    $$PtHash{Out}->{RDY_LST} =  \%DSMRdy;

}





sub generateRdyOutput
  {
    local $/;
    # parameter passing:
    my $PtHash       =  $_[0];   # Hash wich contains all definitions after analyse call
    my $header_out   =  $_[1];   # Include path for generated files
    my $source_out   =  $_[2];   # path for generated source files
    my $docu_out     =  $_[3];   # path for generated source files
    my $pavast_out   =  $_[4];   # path for pavast files
    my $PtOutDefines =  $_[5];   # file which contains definition of output processing
    my $adx_out      =  $_[6];
    my @FilesToGen ;             # prototype for array to load with eval

    # private loop variables and buffers
    my $outfile;
    my $outfilename;
    my $outfilecontent = "";
    my $loopPt;
    my $name2;
    my $buffer;
    my $buffer2;
    my $LOOP;
    my $EvRes;


    my $fileCont;
    my $stat_var; # used within dump evaluation
    my $CalcRels = 0;
    my @CalcFID_Calc_DFCs; # currently only DFCs (DSQs might be added if requested)
    my $grrr01;
    my $grrr02;
    my $testval;
    my $loc_Cursor;
    my $num_idx_fid;
    my $num_idx_dfc;
    my $idx_r;
    my $idx_n;
    my $adxLoopIdx;   # stores element index at adx file generation
    my $dump_id;      # identifies the loops during eval of dump file


    ##############################################
    #  prepare FID calculating DFC table
    ##############################################
    foreach $grrr01 (sort {$$PtHash{Out}->{FIDS}->{${a}}->{FidNum}
                              <=>
                              $$PtHash{Out}->{FIDS}->{${b}}->{FidNum}}
            keys %{$$PtHash{Out}->{FIDS}} )
    {
        $stat_var = $$PtHash{Out}->{FIDS}->{$grrr01}->{FidNum};
        #print "\n FID $grrr01 betrachtet (Idx = $stat_var)";
        if (exists $$PtHash{Out}->{FIDS}->{$grrr01}->{PROV_DSM_OK})
        {
            #print "\n FID $grrr01 hat Array generierter DFCs";
            foreach $grrr02 (@{$$PtHash{Out}->{FIDS}->{$grrr01}->{PROV_DSM_OK}})
            {
                #print "\n FID $grrr01 berechnet $grrr02 ";
                if (uc(substr($grrr02, 0, 4)) eq "DFC_")
                {
                    #print "\n FID $grrr01 berechnet DFC: $grrr02\n";
                    $num_idx_fid = $$PtHash{Out}->{FIDS}->{$grrr01}->{FidNum};
                    if (exists ($$PtHash{Out}->{InhSources}->{$grrr02}))
                    {
                        #print "\n nach if-Abfrage";
                        $testval = $$PtHash{Out}->{InhSources};
                        #print "\n Hash erwartet @([ref($testval)])  (... DSM_ELEMENT_COUNT)";
                       # diese Abfrage klappt!!
                       # $testval = $$testval{DSM_ELEMENT_COUNT};
                        $testval = $testval->{$grrr02}->{DSM_ELEMENT_COUNT};
                        $num_idx_dfc = $$PtHash{Out}->{InhSources}->{$grrr02}->{DSM_ELEMENT_COUNT};

                        #print "\n  FID $grrr01 ($num_idx_fid) berechnet DFC $grrr02 ($num_idx_dfc)";
                        $CalcRels++;
                        push @CalcFID_Calc_DFCs, [$grrr01, $num_idx_fid, $grrr02, $num_idx_dfc];
                    }
                    else
                    {
                        # special case array of DFCs treated here
                        $num_idx_dfc = -1;
                        foreach $idx_r (@{$$PtHash{Out}->{DFC_FULL_LIST}})
                        {
                            if ($$idx_r{'name'} eq $grrr02)
                            {
                                $num_idx_dfc = $$idx_r{'num'};
                            }
                        }
                        if ($num_idx_dfc < 0)
                        {
                            #print " \n $grrr02 konnte nicht umgerechnet werden! ";
                            ;
                        }
                        else
                        {
                            $CalcRels++;
                            push @CalcFID_Calc_DFCs, [$grrr01, $num_idx_fid, $grrr02, $num_idx_dfc];
                        }
                    }
                }
            }
        }
    }


    # same context during eval - all lexical/static variables are visible

    $fileCont = conf_process::GetFileContent(dsmbas_process::WhoAmI(), $$PtOutDefines);
    eval $fileCont;


    conf_process::Exit("cant create output information from template file: $@") if $@;



    ##############################################
    # define generated syntax by hash containing all, this can be later
    # read from a file by eval and allowes then flexible changes and configurations
    ##############################################
    # fixed text strings which will be used allways at the top of the files
    # for C context:
    my $CHead        =
      "/*********************************************************************************************\n"
    . " *   This is an automatically generated file! D o  n o t   e d i t ! \n"
    . " *   \n"
    . " *   The file is created by the DSM scripts based on the information given by the\n"
    . " *   MSR modul definition files.\n"
    . " *  \n"
    . " *********************************************************************************************/\n";

    # These lines are required to be able to use the global variables in eval-expressions!
    my %Definitions = %DSMRdy;
    my $loctmp = $FlSysNonContGrpsFound;
    

    ##############################################
    # Generate the files defined by configuration hash
    ##############################################
    # for all files to gnerate
    foreach  $outfile (@FilesToGen)
      {

        # open the configurated file:
        $outfilename = ${$outfile}{"FILE"};
        $outfilecontent = "";


        # write header with auto generated statement and fixed part
        # but write the general header not for xml files, because in xml it is not interpreted as
        # comment
        if(!($outfilename =~ m/.*?\.xml/sg))
        {
            if(!($outfilename =~ m/.*?\.adx/sg)) # address calculator
            {               
                $outfilecontent .= $CHead;
            }
        }

        $buffer = ${$outfile}{"FIX"};
        # evaluate within a loop all expressions in :: :: and insert result
        # instead of the expression
        while ($buffer =~ m/::(.*?)::/s)
          {
            # evaluate result
            $EvRes = eval ($1);
            &cor_eval(\$EvRes, $@, $outfilename. " FIX : \n$1", \"");
            # and insert it
            $buffer =~ s/::.*?::/$EvRes/s;
          }
        $outfilecontent .= $buffer;

        # generate all loops specified for this file
        foreach $loopPt (@{@{$outfile}{"LOOPS"}})
           {
             $dump_id = ${$loopPt}{LOOP_ID};
             $buffer = ${$loopPt}{ LOOPHEAD};
             # evaluate within a loop all expressions in :: :: and insert result
             # instead of the expression
             while ($buffer =~ m/::(.*?)::/s)
               {
                 # evaluate result
                 $EvRes = eval ($1);
                 &cor_eval( \$EvRes, $@, " $outfilename ($dump_id) HEAD : \n$1", \"");
                 # and insert it
                 $buffer =~ s/::.*?::/$EvRes/s;


               }
             $outfilecontent .= $buffer;

             # foreach element within loop
             my @nrange = eval (${$loopPt}{LOOPCONTROL});
             &cor_eval(\@nrange, $@, $outfilename. " LOOPCONTROL :\n ${$loopPt}{LOOPCONTROL}", []);

             foreach $LOOP (@nrange)
               {

                $buffer = ${$loopPt}{LOOPBODY};  # get loop text from configuration hash
                 # evaluate within a loop all expressions in :: :: and insert result
                 # instead of the expression

                 while ($buffer =~ m/::(.*?)::/s)
                   {
                     # evaluate result
                     $EvRes = eval ($1);
                     &cor_eval( \$EvRes, $@, " $outfilename ($dump_id) LOOPBODY : \n $1", \"");
                     # and insert it
                     $buffer =~ s/::.*?::/$EvRes/s;
                   }
                    $outfilecontent .= $buffer;
               }
    #       $outfilecontent .= ${$loopPt}{LOOPFOOTER};

             $buffer = ${$loopPt}{LOOPFOOTER};
             # evaluate within a loop all expressions in :: :: and insert result
             # instead of the expression
             while ($buffer =~ m/::(.*?)::/s)
               {
                 # evaluate result
                 $EvRes = eval ($1);
                 &cor_eval( \$EvRes, $@, " $outfilename ($dump_id) FOOTER: \n$1 ", \"");
                 # and insert it
                 $buffer =~ s/::.*?::/$EvRes/s;

               }
             $outfilecontent .= $buffer;


          }

        conf_process::Log("Generating File $outfilename \n");
        conf_process::GenerateFile($outfilename,
                                   $outfilecontent);
    }

    undef @FilesToGen;  # template no longer needed
 }










#---------------------------------------------------------------------------------------------------
# anonymous function
#---------------------------------------------------------------------------------------------------
#{
#    1;
#}

#1;
