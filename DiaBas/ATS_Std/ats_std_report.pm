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

package ats_report;

#- pragmas and packages
use strict;
use Exporter;
#use Data::Dumper;

####################################################################################################
# SDOM VERSION
####################################################################################################
my  $VERSION  = "ATS 1.12.0";


####################################################################################################
# CreateReport
#   Creates the report file for this configuration run
# $_[0] Pointer to report hash
# $_[1] Pointer to report txt hash
# $_[2] Module name
####################################################################################################
sub CreateReport
{
  my $Report_ph      = $_[0];
  my $Report_txt_ph  = $_[1];
  my $platform       = $_[2];
  my $WhoAmI         = $_[3];

  my $report;
  my $chapter;
  my $temp;
  my $temp1;
  my $actuator;
  my $sensor;
  my  $para   = ();

#---------------------------------------------------------------------------------------------------

  $report = ats_report_gen->New(
                                  module => 'ATS (Advanced Test Service) (version ' . $VERSION . ')',
                                  date    => $Report_ph->{date},
                               );

  #Copy report into report hash
  $Report_txt_ph->{report}->{content} = $report->GetReport();

#---------------------------------------------------------------------------------------------------

  ##################################################################################################
  # print out Total amount of configured actuator and sensor values
  ##################################################################################################
  $chapter  = {
                title   =>  'Total amount of configured actuator and sensor values',
                content =>  [],
              };

  $temp = {
            type      =>  "TABLE",
            colwidths =>  [38,58],
            nobreak   =>  [0,1],
            border    =>  0,
            separator =>  ":",
            content      =>  [
                            ["Number of actuator and sensor values",$Report_ph->{number_total}],
                             ],
          };

  push @{$chapter->{content}}, $temp;

  $report->AddChapter($chapter);

#---------------------------------------------------------------------------------------------------

  ##################################################################################################
  # print out Total amount of configured actuator values
  ##################################################################################################
  $chapter  = {
                title   =>  'Total amount of configured actuator values',
                content =>  [],
              };

  $temp = {
            type      =>  "TABLE",
            colwidths =>  [38,58],
            nobreak   =>  [0,1],
            border    =>  0,
            separator =>  ":",
            content      =>  [
                            ["Number of actuator values",$Report_ph->{number_actor}],
                             ],
          };

  push @{$chapter->{content}}, $temp;

  $report->AddChapter($chapter);

#---------------------------------------------------------------------------------------------------

  ##################################################################################################
  # print out Total amount of configured sensor values
  ##################################################################################################
  $chapter  = {
                title   =>  'Total amount of configured sensor values',
                content =>  [],
              };

  $temp = {
            type      =>  "TABLE",
            colwidths =>  [38,58],
            nobreak   =>  [0,1],
            border    =>  0,
            separator =>  ":",
            content      =>  [
                            ["Number of sensor values",$Report_ph->{number_sensor}],
                             ],
          };

  push @{$chapter->{content}}, $temp;

  $report->AddChapter($chapter);



#---------------------------------------------------------------------------------------------------

  ##################################################################################################
  # print out Total amount of configured actuator and sensor values with specific timer
  ##################################################################################################
  $chapter  = {
                title   =>  'Total amount of configured actuator and sensor values with specific timer',
                content =>  [],
              };

  $temp = {
            type      =>  "TABLE",
            colwidths =>  [38,58],
            nobreak   =>  [0,1],
            border    =>  0,
            separator =>  ":",
            content      =>  [
                            ["Number of actuator and sensor values with specific timer",$Report_ph->{number_spctmr}],
                             ],
          };

  push @{$chapter->{content}}, $temp;

  $report->AddChapter($chapter);

if($platform eq "PCP")
{
#---------------------------------------------------------------------------------------------------

  ##################################################################################################
  #Build list of a quick overview of actuators that are overwritten by freeze configuration
  ##################################################################################################
  $chapter  = {
                title   =>  'A quick overview of all actuators that are overwritten by freeze configuration',
                content =>  [],
              };

  #Create a new paragraph
  $para = {
            type      =>  'TABLE',
            colwidths =>  [38,58],
            border    =>  0,
            separator =>  ":",
            content   =>  [],

          };


  foreach $actuator (sort {$Report_ph->{valid_ats_element_name}{$a}{ATS_NUMBER} <=> $Report_ph->{valid_ats_element_name}{$b}{ATS_NUMBER}} keys %{$Report_ph->{valid_ats_element_name}})
  {
    if(defined($Report_ph->{valid_ats_element_name}->{$actuator}->{Freeze_available}) and
    ($Report_ph->{valid_ats_element_name}->{$actuator}->{Freeze_available} eq "YES"))
    {
        push @{$para->{content}}, ["Actuator Name: ", $actuator];
    }
  
  }


  push @{$chapter->{content}}, $para;
  
  $report->AddChapter($chapter);



#---------------------------------------------------------------------------------------------------

  ##################################################################################################
  #Build list of a quick overview of sensors that are overwritten by freeze configuration
  ##################################################################################################
  $chapter  = {
                title   =>  'A quick overview of all sensors that are overwritten by freeze configuration',
                content =>  [],
              };

  #Create a new paragraph
  $para = {
            type      =>  'TABLE',
            colwidths =>  [38,58],
            border    =>  0,
            separator =>  ":",
            content   =>  [],

          };


  foreach $sensor (sort {$Report_ph->{valid_ats_sensor_element_name}{$a}{ATS_NUMBER} <=> $Report_ph->{valid_ats_sensor_element_name}{$b}{ATS_NUMBER}} keys %{$Report_ph->{valid_ats_sensor_element_name}})
  {
    if(defined($Report_ph->{valid_ats_sensor_element_name}->{$sensor}->{Freeze_available}) and
    ($Report_ph->{valid_ats_sensor_element_name}->{$sensor}->{Freeze_available} eq "YES"))
    {
        push @{$para->{content}}, ["Sensor Name: ", $sensor];
    }
  
  }


  push @{$chapter->{content}}, $para;
  
  $report->AddChapter($chapter);


}
#---------------------------------------------------------------------------------------------------

  ##################################################################################################
  #Build list of a quick overview of all created actuators
  ##################################################################################################
  $chapter  = {
                title   =>  'A quick overview of all created actuators',
                content =>  [],
              };

  #Create a new paragraph
  $para = {
            type      =>  'table',
            colwidths =>  [40,20,20],
            border    =>  0,
            separator =>  ":",
            content   =>  [],

          };


  foreach $actuator (sort {$Report_ph->{valid_ats_element_name}{$a}{ATS_NUMBER} <=> $Report_ph->{valid_ats_element_name}{$b}{ATS_NUMBER}} keys %{$Report_ph->{valid_ats_element_name}})
  {
    #push @{$para->{content}}, ["Actuator Name: " . $actuator, "Assigned ID: " . $Report_ph->{valid_ats_element_name}->{$actuator}->{ATS_NUMBER}];
    push @{$para->{content}}, ["Actuator Name: " . $actuator, "Assigned ID: " . $Report_ph->{valid_ats_element_name}->{$actuator}->{ATS_NUMBER}, "ID in hex: " . $Report_ph->{valid_ats_element_name}->{$actuator}->{ATS_NUMBER_HEX}];
  
  }


  push @{$chapter->{content}}, $para;
  
  $report->AddChapter($chapter);
#---------------------------------------------------------------------------------------------------

  ##################################################################################################
  #Build list of all actuators that are configured properly
  ##################################################################################################
  $chapter  = {
                title   =>  'List of all actuators that are configured properly',
                content =>  [],
              };

  foreach $actuator (sort {$Report_ph->{valid_ats_element_name}{$a}{ATS_NUMBER} <=> $Report_ph->{valid_ats_element_name}{$b}{ATS_NUMBER}} keys %{$Report_ph->{valid_ats_element_name}})
  {
    #Get the actuator according to the actuator name
	if($platform eq "PCP")
    {
    $temp    = {
                  type      =>  "TABLE",
                  colwidths =>  [28,68],
                  nobreak   =>  [0,1],
                  border    =>  0,
                  separator =>  ":",
                  content      =>  [
                                  ["Actuator Name", $actuator],
                                  ["Description", $Report_ph->{valid_ats_element_name}->{$actuator}->{ATS_DESC}],
                                  ["Assigned ID", $Report_ph->{valid_ats_element_name}->{$actuator}->{ATS_NUMBER}],
                                  ["Assigned ID in Hex", $Report_ph->{valid_ats_element_name}->{$actuator}->{ATS_NUMBER_HEX}],
                                  ["Class", $Report_ph->{valid_ats_element_name}->{$actuator}->{ATS_CLASS}],
                                  ["Datatype", uc($Report_ph->{valid_ats_element_name}->{$actuator}->{ATS_DATA_TYPE})],
                                  ["Type", $Report_ph->{valid_ats_element_name}->{$actuator}->{type}],
                                  ["CompuMethod", $Report_ph->{valid_ats_element_name}->{$actuator}->{ATS_COMPU_METHOD}],
                                  ["Limit Type Mask", $Report_ph->{valid_ats_element_name}->{$actuator}->{ATS_LIMIT_TYPE_MASK}],
                                  ["Lower Limit", $Report_ph->{valid_ats_element_name}->{$actuator}->{ATS_LOWER_LIMIT}],
                                  ["Upper Limit", $Report_ph->{valid_ats_element_name}->{$actuator}->{ATS_UPPER_LIMIT}],
                                  ["Position", $Report_ph->{valid_ats_element_name}->{$actuator}->{ATS_POS_SIGNUM}],
                                  ["Limit", $Report_ph->{valid_ats_element_name}->{$actuator}->{ATS_CONV_LIMIT}],
                                  ["Offset", $Report_ph->{valid_ats_element_name}->{$actuator}->{ATS_CONV_OFFSET}],
                                  ["Factor", $Report_ph->{valid_ats_element_name}->{$actuator}->{ATS_CONV_FACTOR}],
                                  ["Norm", $Report_ph->{valid_ats_element_name}->{$actuator}->{ATS_CONV_NORM}],
                                  ["Standby", $Report_ph->{valid_ats_element_name}->{$actuator}->{ATS_STANDBY_DEFAULT_VALUE}],
                                  ["Deactivated", $Report_ph->{valid_ats_element_name}->{$actuator}->{ATS_TEST_DEACTIVATED}],
                                  ["Callback function", $Report_ph->{valid_ats_element_name}->{$actuator}->{ATS_CALLBACK_FUNC}],
								  ["Behavior on communication break", $Report_ph->{valid_ats_element_name}->{$actuator}->{Behavior}],	
                                  ["Generate systemconst", $Report_ph->{valid_ats_element_name}->{$actuator}->{ATS_SYS_CONST_GEN}],
								  ["Specific Timer", $Report_ph->{valid_ats_element_name}->{$actuator}->{ATS_SPC_TMR}],
								  ["Configured in Module", $Report_ph->{valid_ats_element_name}->{$actuator}->{Module}],
                                  ["Configured in file", $Report_ph->{valid_ats_element_name}->{$actuator}->{FileRef}],
                                  ["Overwritten by freeze configuration", $Report_ph->{valid_ats_element_name}->{$actuator}->{Freeze_available}],
								  ["Freeze configuration Module", $Report_ph->{valid_ats_element_name}->{$actuator}->{Module_Freeze}],
                                  ["Freeze configuration file", $Report_ph->{valid_ats_element_name}->{$actuator}->{FileRef_Freeze}],
                                  ['Number of freeze special data', getFreezeSdNum($Report_ph->{freeze_actuator}, $actuator, 'ATS_FREEZE_ELEMENT_NAME'),]
                                ],
                };
    }
	else
	{
	$temp    = {
                  type      =>  "TABLE",
                  colwidths =>  [38,58],
                  nobreak   =>  [0,1],
                  border    =>  0,
                  separator =>  ":",
                  content      =>  [
                                  ["Actuator Name", $actuator],
                                  ["Description", $Report_ph->{valid_ats_element_name}->{$actuator}->{ATS_DESC}],
                                  ["Assigned ID", $Report_ph->{valid_ats_element_name}->{$actuator}->{ATS_NUMBER}],
                                  ["Assigned ID in Hex", $Report_ph->{valid_ats_element_name}->{$actuator}->{ATS_NUMBER_HEX}],
                                  ["Class", $Report_ph->{valid_ats_element_name}->{$actuator}->{ATS_CLASS}],
                                  ["Datatype", uc($Report_ph->{valid_ats_element_name}->{$actuator}->{ATS_DATA_TYPE})],
                                  ["Type", $Report_ph->{valid_ats_element_name}->{$actuator}->{type}],
                                  ["CompuMethod", $Report_ph->{valid_ats_element_name}->{$actuator}->{ATS_COMPU_METHOD}],
                                  ["Limit Type Mask", $Report_ph->{valid_ats_element_name}->{$actuator}->{ATS_LIMIT_TYPE_MASK}],
                                  ["Lower Limit", $Report_ph->{valid_ats_element_name}->{$actuator}->{ATS_LOWER_LIMIT}],
                                  ["Upper Limit", $Report_ph->{valid_ats_element_name}->{$actuator}->{ATS_UPPER_LIMIT}],
                                  ["Position", $Report_ph->{valid_ats_element_name}->{$actuator}->{ATS_POS_SIGNUM}],
                                  ["Limit", $Report_ph->{valid_ats_element_name}->{$actuator}->{ATS_CONV_LIMIT}],
                                  ["Offset", $Report_ph->{valid_ats_element_name}->{$actuator}->{ATS_CONV_OFFSET}],
                                  ["Factor", $Report_ph->{valid_ats_element_name}->{$actuator}->{ATS_CONV_FACTOR}],
                                  ["Norm", $Report_ph->{valid_ats_element_name}->{$actuator}->{ATS_CONV_NORM}],
                                  ["Standby", $Report_ph->{valid_ats_element_name}->{$actuator}->{ATS_STANDBY_DEFAULT_VALUE}],
                                  ["Deactivated", $Report_ph->{valid_ats_element_name}->{$actuator}->{ATS_TEST_DEACTIVATED}],
                                  ["Callback function", $Report_ph->{valid_ats_element_name}->{$actuator}->{ATS_CALLBACK_FUNC}],
								  ["Behavior on Communication break", $Report_ph->{valid_ats_element_name}->{$actuator}->{Behavior}],
								  ["Configured in Module", $Report_ph->{valid_ats_element_name}->{$actuator}->{Module}],
                                  ["ATS Calibration parameter", $Report_ph->{valid_ats_element_name}->{$actuator}->{ATS_ATS_PARAMETERNAME}],
                                  ["RCC Calibration parameter", $Report_ph->{valid_ats_element_name}->{$actuator}->{ATS_RCC_PARAMETERNAME}],
                                  ["Generate systemconst", $Report_ph->{valid_ats_element_name}->{$actuator}->{ATS_SYS_CONST_GEN}],
                                ],
				}
	}

                if(($Report_ph->{valid_ats_element_name}->{$actuator}->{ATS_CLASS}) eq "digital")
                {
                    push (@{$temp->{content}},["Off Value", $Report_ph->{valid_ats_element_name}->{$actuator}->{ATS_DIGITAL_ACTUATOR}->{ATS_OFF_VALUE}],);  
            
                    foreach $temp1 (@{$Report_ph->{valid_ats_element_name}->{$actuator}->{ATS_DIGITAL_ACTUATOR}->{ATS_ON_VALUE}})
                    {
                        push (@{$temp->{content}},["On Value", $temp1],);
                    };
                }
  
    push @{$chapter->{content}}, $temp;
  }
  $report->AddChapter($chapter);

#---------------------------------------------------------------------------------------------------

  ##################################################################################################
  #Build list of a quick overview of all created sensors
  ##################################################################################################
  $chapter  = {
                title   =>  'A quick overview of all created sensors',
                content =>  [],
              };

  #Create a new paragraph
  $para = {
            type      =>  'table',
            colwidths =>  [40,20,20],
            border    =>  0,
            separator =>  ":",
            content   =>  [],

          };


  foreach $sensor (sort {$Report_ph->{valid_ats_sensor_element_name}{$a}{ATS_NUMBER} <=> $Report_ph->{valid_ats_sensor_element_name}{$b}{ATS_NUMBER}} keys %{$Report_ph->{valid_ats_sensor_element_name}})
  {
    push @{$para->{content}}, ["Sensor Name: " . $sensor, "Assigned ID: " . $Report_ph->{valid_ats_sensor_element_name}->{$sensor}->{ATS_NUMBER}, "ID in hex: " . $Report_ph->{valid_ats_sensor_element_name}->{$sensor}->{ATS_NUMBER_HEX}];
  }


  push @{$chapter->{content}}, $para;
  
  $report->AddChapter($chapter);

#---------------------------------------------------------------------------------------------------

  ##################################################################################################
  #Build list of all sensors that are configured properly
  ##################################################################################################
  $chapter  = {
                title   =>  'List of all sensors that are configured properly',
                content =>  [],
              };

  foreach $sensor (sort {$Report_ph->{valid_ats_sensor_element_name}{$a}{ATS_NUMBER} <=> $Report_ph->{valid_ats_sensor_element_name}{$b}{ATS_NUMBER}} keys %{$Report_ph->{valid_ats_sensor_element_name}})
  {
     if($platform eq "PCP")
    {
    #Get the actuator according to the actuator name
    $temp    = {
                  type      =>  "TABLE",
                  colwidths =>  [38,58],
                  nobreak   =>  [0,1],
                  border    =>  0,
                  separator =>  ":",
                  content      =>  [
                                  ["Sensor Name", $sensor],
                                  ["Description", $Report_ph->{valid_ats_sensor_element_name}->{$sensor}->{ATS_DESC}],
                                  ["Assigned ID", $Report_ph->{valid_ats_sensor_element_name}->{$sensor}->{ATS_NUMBER}],
                                  ["Assigned ID in Hex", $Report_ph->{valid_ats_sensor_element_name}->{$sensor}->{ATS_NUMBER_HEX}],
                                  ["CompuMethod", $Report_ph->{valid_ats_sensor_element_name}->{$sensor}->{ATS_COMPU_METHOD}],
                                  ["Limit Type Mask", $Report_ph->{valid_ats_sensor_element_name}->{$sensor}->{ATS_LIMIT_TYPE_MASK}],
                                  ["Lower Limit", $Report_ph->{valid_ats_sensor_element_name}->{$sensor}->{ATS_LOWER_LIMIT}],
                                  ["Upper Limit", $Report_ph->{valid_ats_sensor_element_name}->{$sensor}->{ATS_UPPER_LIMIT}],
                                  ["Offset", $Report_ph->{valid_ats_sensor_element_name}->{$sensor}->{ATS_CONV_OFFSET}],
                                  ["Factor", $Report_ph->{valid_ats_sensor_element_name}->{$sensor}->{ATS_CONV_FACTOR}],
                                  ["Norm", $Report_ph->{valid_ats_sensor_element_name}->{$sensor}->{ATS_CONV_NORM}],
                                  ["Callback function", $Report_ph->{valid_ats_sensor_element_name}->{$sensor}->{ATS_CALLBACK_FUNC}],
								  ["Behavior on Communication break", $Report_ph->{valid_ats_sensor_element_name}->{$sensor}->{Behavior}],
								  ["Configured in Module", $Report_ph->{valid_ats_sensor_element_name}->{$sensor}->{Module}],
                                  ["Configured in file", $Report_ph->{valid_ats_sensor_element_name}->{$sensor}->{FileRef}],
								  ["Specific Timer", $Report_ph->{valid_ats_sensor_element_name}->{$sensor}->{ATS_SENSOR_SPC_TMR}],
                                  ["Overwritten by freeze configuration", $Report_ph->{valid_ats_sensor_element_name}->{$sensor}->{Freeze_available}],
								  ["Freeze configuration Module", $Report_ph->{valid_ats_sensor_element_name}->{$sensor}->{Module_Freeze}],
                                  ["Freeze configuration file", $Report_ph->{valid_ats_sensor_element_name}->{$sensor}->{FileRef_Freeze}],
                                  ['Number of freeze special data', getFreezeSdNum($Report_ph->{freeze_sensor}, $sensor, 'ATS_FREEZE_SENSOR_ELEMENT_NAME')]
                                ],
                };
	}
	else
	{
	 $temp    = {
                  type      =>  "TABLE",
                  colwidths =>  [38,58],
                  nobreak   =>  [0,1],
                  border    =>  0,
                  separator =>  ":",
                  content      =>  [
                                  ["Sensor Name", $sensor],
                                  ["Description", $Report_ph->{valid_ats_sensor_element_name}->{$sensor}->{ATS_DESC}],
                                  ["Assigned ID", $Report_ph->{valid_ats_sensor_element_name}->{$sensor}->{ATS_NUMBER}],
                                  ["Assigned ID in Hex", $Report_ph->{valid_ats_sensor_element_name}->{$sensor}->{ATS_NUMBER_HEX}],
                                  ["CompuMethod", $Report_ph->{valid_ats_sensor_element_name}->{$sensor}->{ATS_COMPU_METHOD}],
                                  ["Limit Type Mask", $Report_ph->{valid_ats_sensor_element_name}->{$sensor}->{ATS_LIMIT_TYPE_MASK}],
                                  ["Lower Limit", $Report_ph->{valid_ats_sensor_element_name}->{$sensor}->{ATS_LOWER_LIMIT}],
                                  ["Upper Limit", $Report_ph->{valid_ats_sensor_element_name}->{$sensor}->{ATS_UPPER_LIMIT}],
                                  ["Offset", $Report_ph->{valid_ats_sensor_element_name}->{$sensor}->{ATS_CONV_OFFSET}],
                                  ["Factor", $Report_ph->{valid_ats_sensor_element_name}->{$sensor}->{ATS_CONV_FACTOR}],
                                  ["Norm", $Report_ph->{valid_ats_sensor_element_name}->{$sensor}->{ATS_CONV_NORM}],
                                  ["Callback function", $Report_ph->{valid_ats_sensor_element_name}->{$sensor}->{ATS_CALLBACK_FUNC}],
								  ["Behavior on Communication break", $Report_ph->{valid_ats_sensor_element_name}->{$sensor}->{Behavior}],
								    ["Configured in Module", $Report_ph->{valid_ats_sensor_element_name}->{$sensor}->{Module}],
                                  ["ATS Calibration parameter", $Report_ph->{valid_ats_sensor_element_name}->{$sensor}->{ATS_ATS_PARAMETERNAME}],
                                  ["RCC Calibration parameter", $Report_ph->{valid_ats_sensor_element_name}->{$sensor}->{ATS_RCC_PARAMETERNAME}],
                                ],
                };
	}

    push @{$chapter->{content}}, $temp;
  }

  $report->AddChapter($chapter);


#---------------------------------------------------------------------------------------------------

  ##################################################################################################
  #Build list of a quick overview of all actuators with warnings
  ##################################################################################################
  $chapter  = {
                title   =>  'A quick overview of all actuators with warnings',
                content =>  [],
              };

  #Create a new paragraph
  $para = {
            type      =>  'table',
            colwidths =>  [40,60],
            border    =>  0,
            separator =>  ":",
            content   =>  [],

          };


  foreach $actuator (sort keys %{$Report_ph->{warning_ats_element_name}})
  {
    push @{$para->{content}}, ["Actuator Name: " , $actuator];
  }

  push @{$chapter->{content}}, $para;
  
  $report->AddChapter($chapter);

#---------------------------------------------------------------------------------------------------

  ##################################################################################################
  #Build list of all actuators with warnings
  ##################################################################################################
  $chapter  = {
                title   =>  'List of all actuators with warnings',
                content =>  [],
              };

  foreach $actuator (sort keys %{$Report_ph->{warning_ats_element_name}})
  {
    #Get the actuator according to the actuator name
    $temp    = {
                  type      =>  "TABLE",
                  colwidths =>  [38,58],
                  nobreak   =>  [0,1],
                  border    =>  0,
                  separator =>  ":",
                  content      =>  [
                                  ["Actuator Name", $actuator],
                                ],
                };
  

                foreach $temp1 (@{$Report_ph->{warning_ats_element_name}->{$actuator}->{Reason}})
                {
                    push (@{$temp->{content}},["Reason", $temp1],);
                };



    push @{$chapter->{content}}, $temp;
  }
  $report->AddChapter($chapter);

#---------------------------------------------------------------------------------------------------

  ##################################################################################################
  #Build list of a quick overview of all sensors with warnings
  ##################################################################################################
  $chapter  = {
                title   =>  'A quick overview of all sensors with warnings',
                content =>  [],
              };

  #Create a new paragraph
  $para = {
            type      =>  'table',
            colwidths =>  [40,60],
            border    =>  0,
            separator =>  ":",
            content   =>  [],

          };


  foreach $sensor (sort keys %{$Report_ph->{warning_ats_sensor_element_name}})
  {
    push @{$para->{content}}, ["Actuator Name: " , $sensor];
  }

  push @{$chapter->{content}}, $para;
  
  $report->AddChapter($chapter);
#---------------------------------------------------------------------------------------------------

  ##################################################################################################
  #List of a all elements shiftviewed
  ##################################################################################################
  $chapter  = {
                title   =>  'List of a all elements shiftviewed',
                content =>  [],
              };

  #Create a new paragraph
  $para = {
            type      =>  'table',
            colwidths =>  [40,60],
            border    =>  0,
            separator =>  ":",
            content   =>  [],

          };



  foreach my $x (@{$Report_ph->{elements_shifted}})
  {	
    push @{$para->{content}}, ["Actuator Name: " , $x];
	
	
  }

  push @{$chapter->{content}}, $para;
  
  $report->AddChapter($chapter);

#---------------------------------------------------------------------------------------------------

  ##################################################################################################
  #List of  all elements not shiftviewed due to invalid module name
  ##################################################################################################
  $chapter  = {
                title   =>  'List of all elements not shiftviewed due to invalid module name',
                content =>  [],
              };

  #Create a new paragraph
  $para = {
            type      =>  'table',
            colwidths =>  [40,60],
            border    =>  0,
            separator =>  ":",
            content   =>  [],

          };



  foreach my $x (@{$Report_ph->{elements_invalid_module}})
  {	
    push @{$para->{content}}, ["Actuator Name: " , $x];
	
	
  }

  push @{$chapter->{content}}, $para;
  
  $report->AddChapter($chapter);



#---------------------------------------------------------------------------------------------------

  ##################################################################################################
  #Build list of all sensors with warnings
  ##################################################################################################
  $chapter  = {
                title   =>  'List of all sensors with warnings',
                content =>  [],
              };

  foreach $sensor (sort keys %{$Report_ph->{warning_ats_sensor_element_name}})
  {
    #Get the actuator according to the actuator name
    $temp    = {
                  type      =>  "TABLE",
                  colwidths =>  [38,58],
                  nobreak   =>  [0,1],
                  border    =>  0,
                  separator =>  ":",
                  content      =>  [
                                  ["Sensor Name", $sensor],
                                ],
                };
  

                foreach $temp1 (@{$Report_ph->{warning_ats_sensor_element_name}->{$sensor}->{Reason}})
                {
                    push (@{$temp->{content}},["Reason", $temp1],);
                };



    push @{$chapter->{content}}, $temp;
  }
  $report->AddChapter($chapter);


#---------------------------------------------------------------------------------------------------

  ##################################################################################################
  #Build list of a quick overview of all not created actuators
  ##################################################################################################
  $chapter  = {
                title   =>  'A quick overview of all not created actuators',
                content =>  [],
              };

  #Create a new paragraph
  $para = {
            type      =>  'table',
            colwidths =>  [40,60],
            border    =>  0,
            separator =>  ":",
            content   =>  [],

          };


  foreach $actuator (sort keys %{$Report_ph->{invalid_ats_element_name}})
  {
    push @{$para->{content}}, ["Actuator Name: " , $actuator];
  }

  push @{$chapter->{content}}, $para;
  
  $report->AddChapter($chapter);
#---------------------------------------------------------------------------------------------------

  ##################################################################################################
  #Build list of all actuators that are not configured
  ##################################################################################################
  $chapter  = {
                title   =>  'List of all actuators that are not configured',
                content =>  [],
              };

  foreach $actuator (sort keys %{$Report_ph->{invalid_ats_element_name}})
  {
    #Get the actuator according to the actuator name
    $temp    = {
                  type      =>  "TABLE",
                  colwidths =>  [38,58],
                  nobreak   =>  [0,1],
                  border    =>  0,
                  separator =>  ":",
                  content      =>  [
                                  ["Actuator Name", $actuator],
                                ],
                };
  

                foreach $temp1 (@{$Report_ph->{invalid_ats_element_name}->{$actuator}->{Reason}})
                {
                    push (@{$temp->{content}},["Reason", $temp1],);
                };



    push @{$chapter->{content}}, $temp;
  }
  $report->AddChapter($chapter);
  
 if($platform eq "PCP")
 {
#---------------------------------------------------------------------------------------------------
  ##################################################################################################
  #Build list of all not assignable freeze special data groups for actuators
  ##################################################################################################

    $chapter  = {
                title   =>  'List of all not assignable freeze special data groups for actuators',
                content =>  [],
              };
              
    if(defined $Report_ph->{freeze_actuator})
    {
	    foreach my $fr (@{$Report_ph->{freeze_actuator}})
	    {
	    	my $fr_name = $fr->{ATS_FREEZE_ELEMENT_NAME}->{content};
	    	my $found = 0;
	    	foreach my $name (sort keys %{$Report_ph->{valid_ats_element_name}})
	    	{
	    		if($fr_name eq $name)
	    		{
	    			$found = 1;
	    		}
	    	}
	    	
	    	unless($found)
	    	{
	    		$temp    = {
	                  type      =>  'TABLE',
	                  colwidths =>  [38,58],
	                  nobreak   =>  [0,1],
	                  border    =>  0,
	                  separator =>  ':',
	                  content      =>  [
	                                  [$fr_name, $fr->{FileRef}],
	                                ],
	                };
	                push @{$chapter->{content}}, $temp;
	    	} 	
	    }
	    
    }
    $report->AddChapter($chapter);
}           
#---------------------------------------------------------------------------------------------------

  ##################################################################################################
  #Build list of a quick overview of all not created sensors
  ##################################################################################################
  $chapter  = {
                title   =>  'A quick overview of all not created sensors',
                content =>  [],
              };

  #Create a new paragraph
  $para = {
            type      =>  'table',
            colwidths =>  [40,60],
            border    =>  0,
            separator =>  ":",
            content   =>  [],

          };


  foreach $sensor (sort keys %{$Report_ph->{invalid_ats_sensor_element_name}})
  {
    push @{$para->{content}}, ["Actuator Name: " , $sensor];
  }

  push @{$chapter->{content}}, $para;
  
  $report->AddChapter($chapter);
#---------------------------------------------------------------------------------------------------

  ##################################################################################################
  #Build list of all sensors that are not configured
  ##################################################################################################
  $chapter  = {
                title   =>  'List of all sensors that are not configured',
                content =>  [],
              };

  foreach $sensor (sort keys %{$Report_ph->{invalid_ats_sensor_element_name}})
  {
    #Get the actuator according to the actuator name
    $temp    = {
                  type      =>  "TABLE",
                  colwidths =>  [38,58],
                  nobreak   =>  [0,1],
                  border    =>  0,
                  separator =>  ":",
                  content      =>  [
                                  ["Actuator Name", $sensor],
                                ],
                };
  

                foreach $temp1 (@{$Report_ph->{invalid_ats_sensor_element_name}->{$sensor}->{Reason}})
                {
                    push (@{$temp->{content}},["Reason", $temp1],);
                };



    push @{$chapter->{content}}, $temp;
  }
  $report->AddChapter($chapter);

  if($platform eq "PCP")
  {
#---------------------------------------------------------------------------------------------------
  ##################################################################################################
  #Build list of all not assignable freeze special data groups for sensors
  ##################################################################################################

    $chapter  = {
                title   =>  'List of all not assignable freeze special data groups for sensors',
                content =>  [],
              };
              

    if(defined $Report_ph->{freeze_sensor})
    {
	    foreach my $fr (@{$Report_ph->{freeze_sensor}})
	    {
	        my $fr_name = $fr->{ATS_FREEZE_SENSOR_ELEMENT_NAME}->{content};
	        my $found = 0;
	        foreach my $name (sort keys %{$Report_ph->{valid_ats_sensor_element_name}})
	        {
	            if($fr_name eq $name)
	            {
	                $found = 1;
	            }
	        }
	        
	        unless($found)
	        {
	            $temp    = {
	                  type      =>  'TABLE',
	                  colwidths =>  [38,58],
	                  nobreak   =>  [0,1],
	                  border    =>  0,
	                  separator =>  ':',
	                  content      =>  [
	                                  [$fr_name, $fr->{FileRef}],
	                                ],
	                };
	                push @{$chapter->{content}}, $temp;
	        }        
	    }
	    
    }
    $report->AddChapter($chapter);
              
#---------------------------------------------------------------------------------------------------
}


  #Copy report into report hash
  $Report_txt_ph->{report}->{content} = $report->GetReport();

}

####################################################################################################
# getFreezeSdNum
#   get number of freeze sd groups
# $_[0] Ref to freeze array
# $_[1] Freeze element name
# $_[2] Element tag
# Returns
#  number
####################################################################################################
sub getFreezeSdNum
{
    my $aref = shift;
    my $name = shift;
    my $tag = shift;
    
    my $num = 0;
    
    if(defined $aref)
    {       
        my $fr = getFreezeByName($aref, $name, $tag);
        if(defined $fr and exists $fr->{ATS_FREEZE_SDS})
        {
            return scalar @{$fr->{ATS_FREEZE_SDS}->{ATS_FREEZE_SD}};
        }
    
    }

    
    return 0;
}

####################################################################################################
# getFreezeByName
#   get freeze href from freeze array using name of freeze element
# $_[0] Ref to freeze array
# $_[1] Freeze element name
# $_[2] Element tag
# Returns
#  href to freeze element or undef
####################################################################################################
sub getFreezeByName
{
    my $aref = shift;
    my $name = shift;
    my $tag = shift;
    
    my $num = 0;
    
    foreach my $fr (@{$aref})
    {
        my $fr_name = $fr->{$tag}->{content};
        if($name eq $fr_name)
        {
            return $fr;
        }
    }
    
    return undef;
}

#---------------------------------------------------------------------------------------------------
# anonymous function
#---------------------------------------------------------------------------------------------------
{
    1;
}
