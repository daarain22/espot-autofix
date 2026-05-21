#
####################################################################################################
#
# (C) All rights reserved by ROBERT BOSCH GMBH, STUTTGART
#
####################################################################################################
#
#    __   __   ___  __
#   /_ / /  / /__  /    /__/
#  /__/ /__/ __ / /__  /  /
#
#  C O R E
#
####################################################################################################
#

#---------------------   I m p o r t a n t   I n f o r m a t i o n   ! ! ! ! !   -------------------

# It is only allowed to use the provided methodes!
# You can find a description of the availables methodes under ...



#--------------------------------------   S E C T I O N   1   --------------------------------------

# Package name
# ------------

package ats_std_process;

require Exporter;

use conf_process;

use strict;

use conf_msr_gen;  #for msr generator

use Data::Dumper;

#--------------------------------------   S E C T I O N   2   --------------------------------------

my $report = "";                            #text for reprot file

my $Report  =   {};

my $platform ;

my $Report_ph;

my $hfile;                                  #String to be filled with data for
                                            # ats_auto_conf.h
my $cfile;                                  #String to be filled with data for
                                            # ats_auto_conf.c
my $exportfile = "";                        #text for export file

$Report_ph->{date} = GetDate(3);


# Local variables
# ---------------

my $ats_typedef_struct_sint16_s = <<"ATS_TYPEDEF_STRUCT_0";

#ifndef _ATS_CfgData_s_DEF
#define _ATS_CfgData_s_DEF

typedef struct
{
    uint8 LimitTypeMsk_C;
    uint8 CnvNorm_C;
    sint16 LowLim_C;
    sint16 UpLim_C;
    sint32 CnvFac_C;
    sint16 CnvOfs_C;
    sint16 DfltVal_C;
} ATS_CfgData_s;

#endif

ATS_TYPEDEF_STRUCT_0

my $ats_typedef_struct_uint16_s .= <<"ATS_TYPEDEF_STRUCT_1";

#ifndef _ATS_CfgDataUint16_s_DEF
#define _ATS_CfgDataUint16_s_DEF

typedef struct
{
    uint8 LimitTypeMsk_C;
    uint8 CnvNorm_C;
    uint16 LowLim_C;
    uint16 UpLim_C;
    sint32 CnvFac_C;
    sint16 CnvOfs_C;
    uint16 DfltVal_C;
} ATS_CfgDataUint16_s;

#endif

ATS_TYPEDEF_STRUCT_1

my $ats_typedef_struct_SINT16TimerHeal_s = <<"ATS_TYPEDEF_STRUCT_2";

#ifndef _ATS_CfgDataSINT16TimerHeal_s_DEF
#define _ATS_CfgDataSINT16TimerHeal_s_DEF

typedef struct
{
	uint8 LimitTypeMsk_C;
    uint8 CnvNorm_C;
    sint16 LowLim_C;
    sint16 UpLim_C;
    sint32 CnvFac_C;
    sint16 CnvOfs_C;
    sint16 DfltVal_C;
	sint32 TmrThrshld_C;
    uint8 TmrBehvr_C;
    sint32 TmrHeal_C;
} ATS_CfgDataSINT16TimerHeal_s;

#endif

ATS_TYPEDEF_STRUCT_2

my $ats_typedef_struct_SINT16TimerNoHeal_s = <<"ATS_TYPEDEF_STRUCT_3";

#ifndef _ATS_CfgDataSINT16TimerNoHeal_s_DEF
#define _ATS_CfgDataSINT16TimerNoHeal_s_DEF

typedef struct
{
	uint8 LimitTypeMsk_C;
    uint8 CnvNorm_C;
    sint16 LowLim_C;
    sint16 UpLim_C;
    sint32 CnvFac_C;
    sint16 CnvOfs_C;
    sint16 DfltVal_C;
	sint32 TmrThrshld_C;
	uint8 TmrBehvr_C;
} ATS_CfgDataSINT16TimerNoHeal_s;

#endif

ATS_TYPEDEF_STRUCT_3

my $ats_typedef_struct_UINT16TimerHeal_s = <<"ATS_TYPEDEF_STRUCT_4";

#ifndef _ATS_CfgDataUINT16TimerHeal_s_DEF
#define _ATS_CfgDataUINT16TimerHeal_s_DEF

typedef struct
{
	uint8 LimitTypeMsk_C;
    uint8 CnvNorm_C;
    uint16 LowLim_C;
    uint16 UpLim_C;
    sint32 CnvFac_C;
    sint16 CnvOfs_C;
    uint16 DfltVal_C;
	sint32 TmrThrshld_C;
	uint8 TmrBehvr_C;
    sint32 TmrHeal_C;
} ATS_CfgDataUINT16TimerHeal_s;

#endif

ATS_TYPEDEF_STRUCT_4

my $ats_typedef_struct_UINT16TimerNoHeal_s = <<"ATS_TYPEDEF_STRUCT_5";

#ifndef _ATS_CfgDataUINT16TimerNoHeal_s_DEF
#define _ATS_CfgDataUINT16TimerNoHeal_s_DEF

typedef struct
{
	uint8 LimitTypeMsk_C;
    uint8 CnvNorm_C;
    uint16 LowLim_C;
    uint16 UpLim_C;
    sint32 CnvFac_C;
    sint16 CnvOfs_C;
    uint16 DfltVal_C;
	sint32 TmrThrshld_C;
	uint8 TmrBehvr_C;
} ATS_CfgDataUINT16TimerNoHeal_s;

#endif

ATS_TYPEDEF_STRUCT_5

# Local variables inerited by the main program.
# This variables contains the path of the to generated files.


#local variable for path of C-sources
#------------------------------------
my $gen_csources_target;

#local variable for path of header files
#---------------------------------------
my $gen_headers_target;

#local variable for path of assembler sources
#--------------------------------------------
#my $gen_asmsources_target;

#local variable for path of docu files
#-------------------------------------
#my $gen_docu_target;

#local variable for path of pavast files
#---------------------------------------
my $gen_pavastvariant_target;

#local variable for path of log files
#------------------------------------
#my $logfiles_target;

#local variable for path of report files
#---------------------------------------
my $gen_report_target;

#local variable for path of dump files
#-------------------------------------
my $gen_dumps_target;

#local variable for path of pacoin files
#---------------------------------------
my $gen_pacoin_target;

#local variable for path of hex files
#------------------------------------
#my $gen_hexfiles_target;

#local variable for path of export files
#---------------------------------------
my $gen_exports_target;

#local variable for path of message files
#----------------------------------------
#my $gen_msg_target;

#local variable for path of pavala files
#---------------------------------------
my $gen_pavala_target;


#--------------------------------------   S E C T I O N   3   --------------------------------------

# Variables for conf process
# --------------------------

#For C-sources
#-------------
my $flist_gen_csources;

#For header files
#----------------
my $flist_gen_headers;

#For assembler sources
#---------------------
#my $flist_gen_asmsources;

#For pavast files
#----------------
my $flist_gen_pavastvariant;

#   #For pacoin files
#   #----------------
#   my $flist_gen_pacoin;

#For hex files
#-------------
#my $flist_gen_hexfiles;

#For export files
#----------------
my $flist_gen_exports;

#For message files
#-----------------
#my $flist_gen_msg;

#For pavala files
#-----------------
my $flist_gen_pavala;

#storage location of the the perl module itself
#----------------------------------------------
my $self_store_dir;



#--------------------------------------   S E C T I O N   4   --------------------------------------

# Files to generate
# -----------------

my @hashGenerateFiles;


my %gen_files = (
                   "csources" => [
                                    "ats_auto_conf.c",
                                 ],
                   "headers"  => [
                                    "ats_auto_conf.h",
                                 ],
#                   "asmsources" => [
#                                    "ats_auto_conf.asm",
#                                 ],
                   "pavastvariant"  =>  [ "ats_auto_pavast.xml",
#                                    "ats_auto_pavast2.xml",
                                 ],
#                      "pacoin"  =>  [ "ats_auto_pacoin.xml"
#                                    ],
                   "pavala"  =>  [
                                    "ats_auto_de_pavala.xml",
                                    "ats_auto_en_pavala.xml",
                                    "ats_auto_it_pavala.xml",
                                    "ats_auto_fr_pavala.xml",
                                 ],
#                   "hexfiles" => [ "ats_auto_conf.hex"
#                                 ],
                   "exports"  => [ "ats_export.xml"
                                 ],
#                   "msg"     =>  [ "ats_auto_msg.xml"
#                                 ],
                );



#--------------------------------------   S E C T I O N   5   --------------------------------------

# Function WhoAmI
# ---------------


#---------------------------------------------------------------------------------------------------
# WhoAmI
#
#
#---------------------------------------------------------------------------------------------------
sub WhoAmI
{
    return "ATS";
}

####################################################################################################
# getFreezeActuatorSdCaption
#   Get data from freeze actuator hash using freeze element name
# $_[0] Ref to input hash
# $_[1] Freeze element name
# Returns
#  Ref to hash with value-caption pair
####################################################################################################
sub getFreezeActuatorSdCaption
{
    my $PtHash = shift;
    my $name = shift;

    my $hash = {};

    if(exists $PtHash->{ATS}->{ATS_FREEZE_ELEMENT})
    {
        my $fr = ats_report::getFreezeByName($PtHash->{ATS}->{ATS_FREEZE_ELEMENT}, $name, 'ATS_FREEZE_ELEMENT_NAME');
        if(defined $fr and exists $fr->{ATS_FREEZE_SDS})
        {
            foreach my $sd (@{$fr->{ATS_FREEZE_SDS}->{ATS_FREEZE_SD}})
            {
                my $key = $sd->{ATS_FREEZE_SD_CAPTION}->{content};
                my $value = $sd->{ATS_FREEZE_SD_VALUE}->{content};
                $hash->{$key} = $value;
            }

            return $hash;
        }
    }

    return undef;
}

####################################################################################################
# getFreezeSensorSdCaption
#   Get data from freeze sensor hash using freeze element name
# $_[0] Ref to input hash
# $_[1] Freeze element name
# Returns
#  Ref to hash with value-caption pair
####################################################################################################
sub getFreezeSensorSdCaption
{
    my $PtHash = shift;
    my $name = shift;

    my $hash = {};

    if(exists $PtHash->{ATS}->{ATS_FREEZE_SENSOR_ELEMENTS} and exists $PtHash->{ATS}->{ATS_FREEZE_SENSOR_ELEMENTS}->{ATS_FREEZE_SENSOR_ELEMENT})
    {
        my $fr = ats_report::getFreezeByName($PtHash->{ATS}->{ATS_FREEZE_SENSOR_ELEMENTS}->{ATS_FREEZE_SENSOR_ELEMENT}, $name, 'ATS_FREEZE_SENSOR_ELEMENT_NAME');
        if(defined $fr and exists $fr->{ATS_FREEZE_SDS})
        {
            foreach my $sd (@{$fr->{ATS_FREEZE_SDS}->{ATS_FREEZE_SD}})
            {
                my $key = $sd->{ATS_FREEZE_SD_CAPTION}->{content};
                my $value = $sd->{ATS_FREEZE_SD_VALUE}->{content};
                $hash->{$key} = $value;
            }

            return $hash;
        }
    }

    return undef;
}

####################################################################################################
# getSensorFreezeARef
#   get aref to array with all sensor freeze elements
# $_[0] Href to sensor array
# $_[1] Href to input hash
# Returns
#  aref to array with all sensor elements or undef
####################################################################################################
sub getSensorFreezeARef
{
    my $href_sensor = shift;
    my $href_in = shift;

    my $aref = [];
    foreach my $sensor (keys %{$href_sensor})
    {
        my $fr_sensor = {};
        $fr_sensor->{COMDIA_ATS_SENSOR_NAME} = $sensor;
        my $href = getFreezeSensorSdCaption($href_in, $sensor);
        if(defined $href)
        {
            $fr_sensor->{COMDIA_ATS_SENSOR_FREEZE} = $href;
            push @{$aref}, $fr_sensor;
        }
    }
    if(scalar @{$aref} == 0)
    {
        return undef;
    }

    return $aref;
}

####################################################################################################
# checkIncompleteSD
#   check if contents of SD element contain complete caption/value pair. Report found problem elements
# using conf_process::Exit interface
# $_[0] Aref to input hash
####################################################################################################
sub checkIncompleteSD
{
    my $aref = shift;

    foreach my $fr (@{$aref})
    {
        my $fr_name = undef;
        if(exists $fr->{ATS_FREEZE_ELEMENT_NAME})
        {
            $fr_name = $fr->{ATS_FREEZE_ELEMENT_NAME}->{content};
        }
        else
        {
            $fr_name = $fr->{ATS_FREEZE_SENSOR_ELEMENT_NAME}->{content};
        }

        if(exists $fr->{ATS_FREEZE_SDS} and exists $fr->{ATS_FREEZE_SDS}->{ATS_FREEZE_SD})
        {
            my @aSd = @{$fr->{ATS_FREEZE_SDS}->{ATS_FREEZE_SD}};

            foreach my $sd (@aSd)
            {
                my $cap = $sd->{ATS_FREEZE_SD_CAPTION}->{content};
                my $val = $sd->{ATS_FREEZE_SD_VALUE}->{content};

               if(!defined $cap or $cap eq q{} or
                  !defined $val or $val eq q{})
               {
                   conf_process::Exit("ATS : $fr_name : Incomplete freeze special data caption/value pairs in $fr->{FileRef}");
               }
            }

        }

    }

    return;
}

####################################################################################################
# anyDoubleSdCaption
#   check if double sd caption elements exists, use conf_process::Exit if found any.
# $_[0] Href to freeze array
####################################################################################################
sub anyDoubleSdCaption
{
    my $aref = shift;

    foreach my $fr (@{$aref})
    {
        my $fr_name = undef;
        if(exists $fr->{ATS_FREEZE_ELEMENT_NAME})
        {
            $fr_name = $fr->{ATS_FREEZE_ELEMENT_NAME}->{content};
        }
        else
        {
            $fr_name = $fr->{ATS_FREEZE_SENSOR_ELEMENT_NAME}->{content};
        }

        if(!defined $fr_name or $fr_name eq q{})
        {
            conf_process::Exit("ATS: (ATS_FREEZE_ACTUATOR_ELEMENT_NAME|ATS_FREEZE_SENSOR_ELEMENT_NAME) is missing in $fr->{FileRef}\n");
        }

        if(exists $fr->{ATS_FREEZE_SDS} and exists $fr->{ATS_FREEZE_SDS}->{ATS_FREEZE_SD})
        {
            my @af1 = @{$fr->{ATS_FREEZE_SDS}->{ATS_FREEZE_SD}};
            my @af2 = @{$fr->{ATS_FREEZE_SDS}->{ATS_FREEZE_SD}};

            foreach my $sd1 (@af1) {
                if(!exists $sd1->{ATS_FREEZE_SD_CAPTION}) { next; }    #be sure not to have crap..
                my $cap1 = $sd1->{ATS_FREEZE_SD_CAPTION}->{content};

                my $count = 0;
                foreach my $sd2 (@af2) {
                    if(!exists $sd2->{ATS_FREEZE_SD_CAPTION}) { next; }
                    my $cap2 = $sd2->{ATS_FREEZE_SD_CAPTION}->{content};

                    if($cap1 eq $cap2)
                    {
                        $count++;
                    }
               }
               if($count > 1)
               {
                   conf_process::Exit("ATS: $fr_name : Double definition of freeze special data caption in $fr->{FileRef}");
               }
            }

        }
    }

    return;
}

####################################################################################################
# CheckSdFreezeConfig
#   check if for a particular element,freeze configuration is present or just the special data is
#   configured.
# $_[0] Href to main hash
# $_[1] Href to valid ATS element/sensor hash
####################################################################################################

sub CheckSdFreezeConfig
{
  my $array = shift;
  my $valid_ats_ptr = shift;
  my $elcnt = 0;
  my $sensor_elcnt = 0;

 foreach my $elname(@$array)
  {

    if (exists $elname->{ATS_ELEMENT_NAME})
    {
      $elcnt = 0;
      if(defined($elname->{FileRef_Freeze}))
      {
       foreach my $loop (sort(keys(%{$elname})))
         {
          if( ($loop !~ /(FileRef_Freeze)|(FileRef)|(Module)/) and (ref($elname) eq "HASH"))
             {
				if ((defined($elname->{$loop}->{VT}->{overwritten}) and ($elname->{$loop}->{VT}->{overwritten} eq "1")) ||
					(defined($elname->{$loop}->{V}->{overwritten}) and ($elname->{$loop}->{V}->{overwritten} eq "1")))
                  {
                   $elcnt++;
                  }
             }

         }
      }

        if($elcnt == 0)
        {
           #no freeze configuration file available
           $valid_ats_ptr->{$elname->{ATS_ELEMENT_NAME}->{content}}->{Freeze_available} = "NO";
		   $valid_ats_ptr->{$elname->{ATS_ELEMENT_NAME}->{content}}->{Module_Freeze} = "---";
           $valid_ats_ptr->{$elname->{ATS_ELEMENT_NAME}->{content}}->{FileRef_Freeze} = "---";
        }
      }

    elsif (exists $elname->{ATS_SENSOR_ELEMENT_NAME})
    {
      $sensor_elcnt = 0;
      if(defined($elname->{FileRef_Freeze}))
      {
       foreach my $loop (sort(keys(%{$elname})))
        {

          if( ($loop !~ /(FileRef_Freeze)|(FileRef)|(Module)/) and (ref($elname) eq "HASH"))
             {
				 if ((defined($elname->{$loop}->{VT}->{overwritten}) and ($elname->{$loop}->{VT}->{overwritten} eq "1")) ||
					(defined($elname->{$loop}->{V}->{overwritten}) and ($elname->{$loop}->{V}->{overwritten} eq "1")))
                  {
                   $sensor_elcnt++;
                  }
             }
        }

        if($sensor_elcnt == 0)
        {
           #no freeze configuration file available
           $valid_ats_ptr->{$elname->{ATS_SENSOR_ELEMENT_NAME}->{content}}->{Freeze_available} = "NO";
		   $valid_ats_ptr->{$elname->{ATS_SENSOR_ELEMENT_NAME}->{content}}->{Module_Freeze} = "---";
           $valid_ats_ptr->{$elname->{ATS_SENSOR_ELEMENT_NAME}->{content}}->{FileRef_Freeze} = "---";
        }
      }
    }

  }

 return;
}

#--------------------------------------   S E C T I O N   6   --------------------------------------

# Function Register
# -----------------

#---------------------------------------------------------------------------------------------------
# Register
#
# Get the target paths of the different file types which can be created in this module;
# Append the files which will be created in this file in the corresponding filelists;
# List all push intentions here.
#---------------------------------------------------------------------------------------------------
sub Register
{
    #   $_[0] is self;
    my $target_path_arr = $_[1];
    my $genfilelists    = $_[3];
    my $flist_arr       = $_[4];

    my @additional_files = ();
    my $file    ;

    conf_process::Log("# start " . WhoAmI() . " configuration script!\n");

    #
    # The generation of the 'old' pavast files and the usage of the 'old' pavast list
    # is not allowed with interface version == 1.
    #
    if (conf_process::GetInterfaceVersion() == 1)
    {
        conf_process::Exit("This package requires interface version >= 2. " .
                           "Please check version of CORE_ENV")
    }

    $self_store_dir  = $_[2];

    ################################################################################################
    # Require used modules
    ################################################################################################
    require $self_store_dir . "ats_std_report.pm";
    require $self_store_dir . "ats_std_report_gen.pm";


#--------------------------------------   S E C T I O N   7   --------------------------------------

# File lists
# ----------

    $gen_csources_target  = $$target_path_arr[0];
    $gen_headers_target   = $$target_path_arr[1];
#    $gen_asmsources_target = $$target_path_arr[2];
#    $gen_docu_target      = $$target_path_arr[3];
#    $gen_pavast_target    = $$target_path_arr[4];
#    $logfiles_target      = $$target_path_arr[5];
    $gen_report_target    = $$target_path_arr[6];
    $gen_dumps_target     = $$target_path_arr[7];
#       $gen_pacoin_target    = $$target_path_arr[8];
#    $gen_hexfiles_target  = $$target_path_arr[9];
    $gen_exports_target   = $$target_path_arr[10];
#    $gen_msg_target       = $$target_path_arr[11];
    $gen_pavastvariant_target    = $$target_path_arr[14];
    $gen_pavala_target  = $$target_path_arr[15];




#--------------------------------------   S E C T I O N   8   --------------------------------------

# File lists
# ----------

    if ($genfilelists)
    {

        $flist_gen_csources = $$flist_arr[0];
        $flist_gen_headers  = $$flist_arr[1];
#        $flist_gen_asmsources = $$flist_arr[2];
#        $flist_gen_pavast   = $$flist_arr[3];
#           $flist_gen_pacoin   = $$flist_arr[4];
#        $flist_gen_hexfiles = $$flist_arr[5];
        $flist_gen_exports  = $$flist_arr[6];
#        $flist_gen_msg      = $$flist_arr[7];
        $flist_gen_pavastvariant   = $$flist_arr[10];
        $flist_gen_pavala   = $$flist_arr[11];



#--------------------------------------   S E C T I O N   9   --------------------------------------

# Here you append the files you will generate to the corresponding filelists.
# ---------------------------------------------------------------------------

        @additional_files = @{$gen_files{"csources"}};
        foreach $file (@additional_files)
        {
            $file =~ s/($file)/$gen_csources_target$1/;
        }
        push @{$flist_gen_csources}, @additional_files;

        @additional_files = @{$gen_files{"headers"}};
        foreach $file (@additional_files)
        {
            $file =~ s/($file)/$gen_headers_target$1/;
        }
        push @{$flist_gen_headers}, @additional_files;

#        @additional_files = @{$gen_files{"asmsources"}};
#        foreach $file (@additional_files)
#        {
#            $file =~ s/($file)/$gen_asmsources_target$1/;
#        }
#        push @{$flist_gen_asmsources}, @additional_files;

        @additional_files = @{$gen_files{"pavastvariant"}};
        foreach $file (@additional_files)
        {
            $file =~ s/($file)/$gen_pavastvariant_target$1/;
        }
        push @{$flist_gen_pavastvariant}, @additional_files;

#           @additional_files = @{$gen_files{"pacoin"}};
#           foreach $file (@additional_files)
#           {
#               $file =~ s/($file)/$gen_pacoin_target$1/;
#           }
#           push @{$flist_gen_pacoin}, @additional_files;

#        @additional_files = @{$gen_files{"hexfiles"}};
#        foreach $file (@additional_files)
#        {
#            $file =~ s/($file)/$gen_hexfiles_target$1/;
#        }
#        push @{$flist_gen_hexfiles}, @additional_files;

        @additional_files = @{$gen_files{"exports"}};
        foreach $file (@additional_files)
        {
            $file =~ s/($file)/$gen_exports_target$1/;
        }
        push @{$flist_gen_exports}, @additional_files;

#        @additional_files = @{$gen_files{"msg"}};
#        foreach $file (@additional_files)
#        {
#            $file =~ s/($file)/$gen_msg_target$1/;
#        }
#        push @{$flist_gen_msg}, @additional_files;

        @additional_files = @{$gen_files{"pavala"}};
        foreach $file (@additional_files)
        {
            $file =~ s/($file)/$gen_pavala_target$1/;
        }
        push @{$flist_gen_pavala}, @additional_files;

    }

    # Push intentions must be specified here

    # Push intention to OS for ATS process (only RCC-Support)
    conf_process::PushIntention( WhoAmI(), "OS");

    if (conf_process::IsModuleExistent('ComDia_ATS'))
    {
        conf_process::PushIntention( WhoAmI(), 'ComDia_ATS');
    }

}



#--------------------------------------   S E C T I O N   1 0   ------------------------------------

# Function SetGlobals
# -------------------


#---------------------------------------------------------------------------------------------------
# SetGlobals
#
# Export global data here.
#
#---------------------------------------------------------------------------------------------------
sub SetGlobals
{
#    conf_process::Log("# begin set globals phase for " . WhoAmI() . "\n");
}



#--------------------------------------   S E C T I O N   1 1   ------------------------------------

# Function Forward
# ----------------


#---------------------------------------------------------------------------------------------------
# Forward
#
# Compute data you want to 'Push' and apply all 'Push' operations here.
#---------------------------------------------------------------------------------------------------
sub Forward
{
    conf_process::Log("# begin forward phase for " . WhoAmI() . "\n");
#---------------------------------------------------------------------------------------------------
# STEP 1:
# - Define a hash, in which you store your module hash
# - Define variables to store the filenames of your template-files
#---------------------------------------------------------------------------------------------------

    my %hashNodeATS = ();                                       #hash which contains the complete
                                                                # parsing data
    my $ats_template_confh = "ats_std_template_conf.ht";            #file name of header template
    my $ats_template_confprivh = "ats_std_template_confpriv.ht";    #file name of header template
    my $ats_template_confc = "ats_std_template_conf.ct";            #file name of source template

    my $hprivfile;                          #String to be filled with data for
                                            # ats_auto_confpriv.h
    my $xmlfile;                            #String to be filled with data for
                                            # ats_auto_conf.xml
    my $ats_Empty_Pavast_s;                 #String to be filled with data for
                                            # ats_auto_pavast.xml
    my $ats_Empty_Pacoin_s;                 #String to be filled with data for
                                            # ats_auto_pacoin.xml
    my $ats_Empty_Pavala_s;					#String to be filled with data for
											# ats_auto_pavala.xml
#---------------------------------------------------------------------------------------------------
# STEP 2:
# - Get the part of the hash concerning your module by using the function "Pop" of conf_process
# - For developing purposes you can have a look at your hash by creating a dump file
#---------------------------------------------------------------------------------------------------

    $hashNodeATS{ATS} = conf_process::Pop(WhoAmI());
    conf_process::CreateDumpFile("$gen_dumps_target/parse.txt_ats", WhoAmI());

    if((exists $hashNodeATS{ATS}->{ATS_ELEMENT}) || (exists $hashNodeATS{ATS}->{ATS_SENSOR_ELEMENTS}->{ATS_SENSOR_ELEMENT}))
    {


        &processDefinitions(
            \%hashNodeATS,                      # Hash containing all definitions after analyse call
            \$gen_headers_target,               # path for generated header files
            \$gen_csources_target,              # path for generated source files
            \$gen_report_target,                # path for generated report files
            \$self_store_dir,                   # Path of template files
            \$ats_template_confh,               # Path of template file for ats_auto_conf.h
            \$ats_template_confc,               # Path of template file for ats_auto_conf.c
            \$gen_exports_target,
        );
    }
    else
    {
        ############################################################################################
        # generate empty but compilable ats_auto_conf-files
        ############################################################################################

        $hfile =  conf_process::GetFileContent(WhoAmI(), "$self_store_dir/$ats_template_confh");

        $cfile =  conf_process::GetFileContent(WhoAmI(), "$self_store_dir/$ats_template_confc");


$ats_Empty_Pacoin_s .= <<"ATS_EMPTY_PACOIN_0";
  <SW-INSTANCE-SPEC>
   <SW-INSTANCE-TREE>
      <SHORT-NAME>MEDC17</SHORT-NAME>
  <CATEGORY>PaCoIn</CATEGORY>

  <SW-INSTANCE>
  <SHORT-NAME>ATS_TstDemMaxEngN_C</SHORT-NAME>
  <CATEGORY>VALUE</CATEGORY>
  <SW-INSTANCE-PROPS-VARIANTS>
    <SW-INSTANCE-PROPS-VARIANT>
     <SW-AXIS-CONTS>
      <SW-AXIS-CONT>
        <SW-UNIT-REF>rpm</SW-UNIT-REF>
        <SW-AXIS-INDEX>0</SW-AXIS-INDEX>
        <SW-VALUES-PHYS>
         <V>1600</V>
        </SW-VALUES-PHYS>
      </SW-AXIS-CONT>
     </SW-AXIS-CONTS>
    </SW-INSTANCE-PROPS-VARIANT>
  </SW-INSTANCE-PROPS-VARIANTS>
  </SW-INSTANCE>
  <SW-INSTANCE>
  <SHORT-NAME>ATS_tiTstDemHeal_C</SHORT-NAME>
  <CATEGORY>VALUE</CATEGORY>
  <SW-INSTANCE-PROPS-VARIANTS>
    <SW-INSTANCE-PROPS-VARIANT>
     <SW-AXIS-CONTS>
      <SW-AXIS-CONT>
        <SW-UNIT-REF>s</SW-UNIT-REF>
        <SW-AXIS-INDEX>0</SW-AXIS-INDEX>
        <SW-VALUES-PHYS>
         <V>0</V>
        </SW-VALUES-PHYS>
      </SW-AXIS-CONT>
     </SW-AXIS-CONTS>
    </SW-INSTANCE-PROPS-VARIANT>
  </SW-INSTANCE-PROPS-VARIANTS>
  </SW-INSTANCE>
  <SW-INSTANCE>
  <SHORT-NAME>ATS_tiTstDemMax_C</SHORT-NAME>
  <CATEGORY>VALUE</CATEGORY>
  <SW-INSTANCE-PROPS-VARIANTS>
    <SW-INSTANCE-PROPS-VARIANT>
     <SW-AXIS-CONTS>
      <SW-AXIS-CONT>
        <SW-UNIT-REF>s</SW-UNIT-REF>
        <SW-AXIS-INDEX>0</SW-AXIS-INDEX>
        <SW-VALUES-PHYS>
         <V>30</V>
        </SW-VALUES-PHYS>
      </SW-AXIS-CONT>
     </SW-AXIS-CONTS>
    </SW-INSTANCE-PROPS-VARIANT>
  </SW-INSTANCE-PROPS-VARIANTS>
  </SW-INSTANCE>
  <SW-INSTANCE>
  <SHORT-NAME>ATS_TstDemMaxVSSCDV_C</SHORT-NAME>
  <CATEGORY>VALUE</CATEGORY>
  <SW-INSTANCE-PROPS-VARIANTS>
    <SW-INSTANCE-PROPS-VARIANT>
     <SW-AXIS-CONTS>
      <SW-AXIS-CONT>
        <SW-UNIT-REF>km_057h</SW-UNIT-REF>
        <SW-AXIS-INDEX>0</SW-AXIS-INDEX>
        <SW-VALUES-PHYS>
         <V>3</V>
        </SW-VALUES-PHYS>
      </SW-AXIS-CONT>
     </SW-AXIS-CONTS>
    </SW-INSTANCE-PROPS-VARIANT>
  </SW-INSTANCE-PROPS-VARIANTS>
  </SW-INSTANCE>
  <SW-INSTANCE>
  <SHORT-NAME>ATS_TmrBehaviour_C</SHORT-NAME>
  <CATEGORY>VALUE</CATEGORY>
  <SW-INSTANCE-PROPS-VARIANTS>
    <SW-INSTANCE-PROPS-VARIANT>
     <SW-AXIS-CONTS>
      <SW-AXIS-CONT>
        <SW-UNIT-REF>_055</SW-UNIT-REF>
        <SW-AXIS-INDEX>0</SW-AXIS-INDEX>
        <SW-VALUES-PHYS>
         <V>0</V>
        </SW-VALUES-PHYS>
      </SW-AXIS-CONT>
     </SW-AXIS-CONTS>
    </SW-INSTANCE-PROPS-VARIANT>
  </SW-INSTANCE-PROPS-VARIANTS>
  </SW-INSTANCE>
  <SW-INSTANCE>
  <SHORT-NAME>ATS_Standby_Disabled_C</SHORT-NAME>
  <CATEGORY>VALUE</CATEGORY>
  <SW-INSTANCE-PROPS-VARIANTS>
    <SW-INSTANCE-PROPS-VARIANT>
     <SW-AXIS-CONTS>
      <SW-AXIS-CONT>
        <SW-UNIT-REF>_055</SW-UNIT-REF>
        <SW-AXIS-INDEX>0</SW-AXIS-INDEX>
        <SW-VALUES-PHYS>
         <V>1</V>
        </SW-VALUES-PHYS>
      </SW-AXIS-CONT>
     </SW-AXIS-CONTS>
    </SW-INSTANCE-PROPS-VARIANT>
  </SW-INSTANCE-PROPS-VARIANTS>
  </SW-INSTANCE>
   </SW-INSTANCE-TREE>
  </SW-INSTANCE-SPEC>

ATS_EMPTY_PACOIN_0

$ats_Empty_Pavast_s .= <<"ATS_EMPTY_PAVAST_0";
<?xml version="1.0" encoding="ISO-8859-1"?>
    <!DOCTYPE MSRSW PUBLIC "-//MSR//DTD MSR SOFTWARE DTD:V2.2.2:RB17:LAI:IAI:XML:MSRSW.DTD//EN"
    "msrsw_v222_rb17.xml.dtd">
    <MSRSW>
      <SHORT-NAME>ats_auto</SHORT-NAME>
      <CATEGORY>PaVaSt</CATEGORY>
      <ADMIN-DATA>
        <LANGUAGE>en</LANGUAGE>
        <DOC-REVISIONS>
          <DOC-REVISION>
            <DATE>2004-12-01</DATE>
          </DOC-REVISION>
        </DOC-REVISIONS>
      </ADMIN-DATA>
      <SW-SYSTEMS>
      <SW-SYSTEM ID="ID48226248894364">
         <LONG-NAME>EDC/ME(D) 17</LONG-NAME>
         <SHORT-NAME>MEDC17</SHORT-NAME>
         <SW-DATA-DICTIONARY-SPEC>
           <SW-CALPRMS>
             <SW-CALPRM ID="ID05631911986383">
                <SHORT-NAME>ATS_TstDemMaxEngN_C</SHORT-NAME>
                <CATEGORY>VALUE</CATEGORY>
                <SW-DATA-DEF-PROPS>
                  <SW-ADDR-METHOD-REF>dir</SW-ADDR-METHOD-REF>
                  <SW-BASE-TYPE-REF>uint8</SW-BASE-TYPE-REF>
                  <SW-CALIBRATION-ACCESS>READ-WRITE</SW-CALIBRATION-ACCESS>
                  <SW-CODE-SYNTAX-REF>Val_Wu8</SW-CODE-SYNTAX-REF>
                  <SW-COMPU-METHOD-REF>EngN_LRes</SW-COMPU-METHOD-REF>
                  <SW-RECORD-LAYOUT-REF>Val_Wu8</SW-RECORD-LAYOUT-REF>
                </SW-DATA-DEF-PROPS>
             </SW-CALPRM>
             <SW-CALPRM ID="ID84573170893115">
                <SHORT-NAME>ATS_tiTstDemHeal_C</SHORT-NAME>
                <CATEGORY>VALUE</CATEGORY>
                <SW-DATA-DEF-PROPS>
                  <SW-ADDR-METHOD-REF>dir</SW-ADDR-METHOD-REF>
                  <SW-BASE-TYPE-REF>uint16</SW-BASE-TYPE-REF>
                  <SW-CALIBRATION-ACCESS>READ-WRITE</SW-CALIBRATION-ACCESS>
                  <SW-CODE-SYNTAX-REF>Val_Wu16</SW-CODE-SYNTAX-REF>
                  <SW-COMPU-METHOD-REF>Time_s</SW-COMPU-METHOD-REF>
                  <SW-RECORD-LAYOUT-REF>Val_Wu16</SW-RECORD-LAYOUT-REF>
                </SW-DATA-DEF-PROPS>
             </SW-CALPRM>
             <SW-CALPRM ID="ID25617042506958">
                <SHORT-NAME>ATS_tiTstDemMax_C</SHORT-NAME>
                <CATEGORY>VALUE</CATEGORY>
                <SW-DATA-DEF-PROPS>
                  <SW-ADDR-METHOD-REF>dir</SW-ADDR-METHOD-REF>
                  <SW-BASE-TYPE-REF>uint16</SW-BASE-TYPE-REF>
                  <SW-CALIBRATION-ACCESS>READ-WRITE</SW-CALIBRATION-ACCESS>
                  <SW-CODE-SYNTAX-REF>Val_Wu16</SW-CODE-SYNTAX-REF>
                  <SW-COMPU-METHOD-REF>Time_s</SW-COMPU-METHOD-REF>
                  <SW-RECORD-LAYOUT-REF>Val_Wu16</SW-RECORD-LAYOUT-REF>
                </SW-DATA-DEF-PROPS>
             </SW-CALPRM>
             <SW-CALPRM ID="ID95304806943647">
                <SHORT-NAME>ATS_TstDemMaxVSSCDV_C</SHORT-NAME>
                <CATEGORY>VALUE</CATEGORY>
                <SW-DATA-DEF-PROPS>
                  <SW-ADDR-METHOD-REF>dir</SW-ADDR-METHOD-REF>
                  <SW-BASE-TYPE-REF>sint16</SW-BASE-TYPE-REF>
                  <SW-CALIBRATION-ACCESS>READ-WRITE</SW-CALIBRATION-ACCESS>
                  <SW-CODE-SYNTAX-REF>Val_Ws16</SW-CODE-SYNTAX-REF>
                  <SW-COMPU-METHOD-REF>Vel</SW-COMPU-METHOD-REF>
                  <SW-RECORD-LAYOUT-REF>Val_Ws16</SW-RECORD-LAYOUT-REF>
                </SW-DATA-DEF-PROPS>
             </SW-CALPRM>
             <SW-CALPRM ID="ID78872813085402">
                <SHORT-NAME>ATS_TmrBehaviour_C</SHORT-NAME>
                <CATEGORY>VALUE</CATEGORY>
                <SW-DATA-DEF-PROPS>
                  <SW-ADDR-METHOD-REF>dir</SW-ADDR-METHOD-REF>
                  <SW-BASE-TYPE-REF>uint8</SW-BASE-TYPE-REF>
                  <SW-CALIBRATION-ACCESS>READ-WRITE</SW-CALIBRATION-ACCESS>
                  <SW-CODE-SYNTAX-REF>Val_Wu8</SW-CODE-SYNTAX-REF>
                  <SW-COMPU-METHOD-REF>OneToOne</SW-COMPU-METHOD-REF>
                  <SW-RECORD-LAYOUT-REF>Val_Wu8</SW-RECORD-LAYOUT-REF>
                </SW-DATA-DEF-PROPS>
             </SW-CALPRM>
             <SW-CALPRM ID="ID00285776477189">
                <SHORT-NAME>ATS_Standby_Disabled_C</SHORT-NAME>
                <CATEGORY>VALUE</CATEGORY>
                <SW-DATA-DEF-PROPS>
                  <SW-ADDR-METHOD-REF>dir</SW-ADDR-METHOD-REF>
                  <SW-BASE-TYPE-REF>uint8</SW-BASE-TYPE-REF>
                  <SW-CALIBRATION-ACCESS>READ-WRITE</SW-CALIBRATION-ACCESS>
                  <SW-CODE-SYNTAX-REF>Val_Wu8</SW-CODE-SYNTAX-REF>
                  <SW-COMPU-METHOD-REF>OneToOne</SW-COMPU-METHOD-REF>
                  <SW-RECORD-LAYOUT-REF>Val_Wu8</SW-RECORD-LAYOUT-REF>
                </SW-DATA-DEF-PROPS>
             </SW-CALPRM>
          </SW-CALPRMS>
		  <SW-SYSTEMCONSTS>
			 <SW-SYSTEMCONST>
			 <SHORT-NAME>ATS_SPCTMR_SC</SHORT-NAME>
				<CATEGORY>STABLE</CATEGORY>
				<SW-VALUES-CODED>
				  <V>0</V>
				</SW-VALUES-CODED>
				<SW-DATA-DEF-PROPS>
				  <SW-BASE-TYPE-REF>bool</SW-BASE-TYPE-REF>
				  <SW-CALIBRATION-ACCESS>READ-ONLY</SW-CALIBRATION-ACCESS>
				  <SW-COMPU-METHOD-REF>OneToOne</SW-COMPU-METHOD-REF>
				</SW-DATA-DEF-PROPS>
				</SW-SYSTEMCONST>

ATS_EMPTY_PAVAST_0
# if there are no ATS configurations by default PCP configuration is selected
$ats_Empty_Pavast_s .= <<"ATS_EMPTY_PAVAST_2";
			 <SW-SYSTEMCONST>
			 <SHORT-NAME>ATS_RCCACT_SC</SHORT-NAME>
				<CATEGORY>STABLE</CATEGORY>
				<SW-VALUES-CODED>
				  <V>0</V>
				</SW-VALUES-CODED>
				<SW-DATA-DEF-PROPS>
				  <SW-BASE-TYPE-REF>bool</SW-BASE-TYPE-REF>
				  <SW-CALIBRATION-ACCESS>READ-ONLY</SW-CALIBRATION-ACCESS>
				  <SW-COMPU-METHOD-REF>OneToOne</SW-COMPU-METHOD-REF>
				</SW-DATA-DEF-PROPS>
			 </SW-SYSTEMCONST>


ATS_EMPTY_PAVAST_2

# If there are no ATS configurations by defaut RCC is disabled

$ats_Empty_Pavast_s .= <<"ATS_EMPTY_PAVAST_3";
			<SW-SYSTEMCONST>
			<SHORT-NAME>ATS_RCCSUPPORT</SHORT-NAME> 
				<CATEGORY>STABLE</CATEGORY> 
				<SW-VALUES-CODED>
				  <V>0</V>
				</SW-VALUES-CODED>  
				<SW-DATA-DEF-PROPS> 
				  <SW-BASE-TYPE-REF>bool</SW-BASE-TYPE-REF> 
				  <SW-CALIBRATION-ACCESS>READ-ONLY</SW-CALIBRATION-ACCESS> 
				  <SW-COMPU-METHOD-REF>OneToOne</SW-COMPU-METHOD-REF> 
				</SW-DATA-DEF-PROPS> 
			</SW-SYSTEMCONST>
						</SW-SYSTEMCONSTS>
ATS_EMPTY_PAVAST_3
			 


$ats_Empty_Pavast_s .= <<"ATS_EMPTY_PAVAST_3";
        </SW-DATA-DICTIONARY-SPEC>
        <SW-COMPONENT-SPEC>
          <SW-COMPONENTS>
             <SW-FEATURE ID="ID_SW-FEATURE">
                <LONG-NAME>ats</LONG-NAME>
        <SHORT-NAME>ATS_Std</SHORT-NAME>
        <CATEGORY>FCT</CATEGORY>
        <SW-FEATURE-VARIANT>
          <SHORT-NAME>ATS_Std</SHORT-NAME>
        </SW-FEATURE-VARIANT>
        <SW-FEATURE-DEF>
          <CHAPTER SI="ARCH-DESC">
           <LONG-NAME>Architecture specification (static view)</LONG-NAME>
           <SHORT-NAME>arch-desc</SHORT-NAME>
           <TOPIC-1 SI="ARCH-DATA" VIEW="INTERNAL">
            <LONG-NAME>Meta data of the architecture</LONG-NAME>
            <TABLE SI="ARCH-ATT">
              <TABLE-CAPTION>
               <LONG-NAME>Meta data of the atomic SW-component (FCT)</LONG-NAME>
              </TABLE-CAPTION>
              <TGROUP COLS="2"> <COLSPEC COLNUM="1" COLNAME="col1" COLWIDTH="1.50*"/> <COLSPEC COLNUM="2" COLNAME="col2" COLWIDTH="3.50*"/>
               <THEAD>
                <ROW>
                  <ENTRY COLNAME="col1">
                   <P>Attributes</P>
                  </ENTRY>
                  <ENTRY COLNAME="col2">
                   <P>Values</P>
                  </ENTRY>
                </ROW>
               </THEAD>
               <TBODY>
                <ROW>
                  <ENTRY COLNAME="col1">
                   <P>EDC16-Name</P>
                  </ENTRY>
                  <ENTRY COLNAME="col2" SI="NAME-EDC16">
                   <P>signals tester demand</P>
                  </ENTRY>
                </ROW>
                <ROW>
                  <ENTRY COLNAME="col1">
                   <P>ME(D)7/9-Name</P>
                  </ENTRY>
                  <ENTRY COLNAME="col2" SI="NAME-MED7-9"></ENTRY>
                </ROW>
                <ROW>
                  <ENTRY COLNAME="col1">
                   <P>Manufacturer</P>
                  </ENTRY>
                  <ENTRY COLNAME="col2" SI="COMPANY">
                   <P>Robert Bosch GmbH</P>
                  </ENTRY>
                </ROW>
                <ROW>
                  <ENTRY COLNAME="col1">
                   <P>Author</P>
                  </ENTRY>
                  <ENTRY COLNAME="col2" SI="AUTHOR"></ENTRY>
                </ROW>
                <ROW>
                  <ENTRY COLNAME="col1">
                   <P>Deputy</P>
                  </ENTRY>
                  <ENTRY COLNAME="col2" SI="DEPUTY-NAME"></ENTRY>
                </ROW>
                <ROW>
                  <ENTRY COLNAME="col1">
                   <P>Platform</P>
                  </ENTRY>
                  <ENTRY COLNAME="col2" SI="PLATFORM">
                   <P>X</P>
                  </ENTRY>
                </ROW>
                <ROW>
                  <ENTRY COLNAME="col1">
                   <P>Generation</P>
                  </ENTRY>
                  <ENTRY COLNAME="col2" SI="GENERATION">
                   <P>ME(D)17, EDC17</P>
                  </ENTRY>
                </ROW>
                <ROW>
                  <ENTRY COLNAME="col1">
                   <P>Package</P>
                  </ENTRY>
                  <ENTRY COLNAME="col2" SI="PACKAGE">
                   <P>P</P>
                  </ENTRY>
                </ROW>
               </TBODY>
              </TGROUP>
            </TABLE>
           </TOPIC-1>
          </CHAPTER>
        </SW-FEATURE-DEF>
                <SW-FEATURE-OWNED-ELEMENTS>
                  <SW-FEATURE-ELEMENTS>
                     <SW-CALPRM-REFS>
                        <SW-CALPRM-REF>ATS_TstDemMaxEngN_C</SW-CALPRM-REF>
                        <SW-CALPRM-REF>ATS_tiTstDemHeal_C</SW-CALPRM-REF>
                        <SW-CALPRM-REF>ATS_tiTstDemMax_C</SW-CALPRM-REF>
                        <SW-CALPRM-REF>ATS_TstDemMaxVSSCDV_C</SW-CALPRM-REF>
                        <SW-CALPRM-REF>ATS_TmrBehaviour_C</SW-CALPRM-REF>
                        <SW-CALPRM-REF>ATS_Standby_Disabled_C</SW-CALPRM-REF>
                     </SW-CALPRM-REFS>
					<SW-SYSTEMCONST-REFS>
						<SW-SYSTEMCONST-REF>ATS_SPCTMR_SC</SW-SYSTEMCONST-REF>
						<SW-SYSTEMCONST-REF>ATS_RCCACT_SC</SW-SYSTEMCONST-REF>
						<SW-SYSTEMCONST-REF>ATS_RCCSUPPORT</SW-SYSTEMCONST-REF>			
					 </SW-SYSTEMCONST-REFS>

                  </SW-FEATURE-ELEMENTS>
                </SW-FEATURE-OWNED-ELEMENTS>
                <SW-FEATURE-INTERFACES>
                  <SW-FEATURE-INTERFACE ID="ID42967575793009">
             <SHORT-NAME>ATS_Std_Ex</SHORT-NAME>
           <CATEGORY>EXPORT</CATEGORY>
                     <SW-INTERFACE-EXPORTS>
                        <SW-INTERFACE-EXPORT>
                          <SW-INTERFACE-EXPORT-SCOPE>
                             <SW-INTERFACE-EXPORT-LEVEL>Global</SW-INTERFACE-EXPORT-LEVEL>
                          </SW-INTERFACE-EXPORT-SCOPE>
                          <SW-FEATURE-ELEMENTS>
                     <SW-CALPRM-REFS>
                        <SW-CALPRM-REF>ATS_TstDemMaxEngN_C</SW-CALPRM-REF>
                        <SW-CALPRM-REF>ATS_tiTstDemHeal_C</SW-CALPRM-REF>
                        <SW-CALPRM-REF>ATS_tiTstDemMax_C</SW-CALPRM-REF>
                        <SW-CALPRM-REF>ATS_TstDemMaxVSSCDV_C</SW-CALPRM-REF>
                        <SW-CALPRM-REF>ATS_TmrBehaviour_C</SW-CALPRM-REF>
                        <SW-CALPRM-REF>ATS_Standby_Disabled_C</SW-CALPRM-REF>
                     </SW-CALPRM-REFS>
					  <SW-SYSTEMCONST-REFS>
						<SW-SYSTEMCONST-REF>ATS_SPCTMR_SC</SW-SYSTEMCONST-REF>
						<SW-SYSTEMCONST-REF>ATS_RCCACT_SC</SW-SYSTEMCONST-REF>
						<SW-SYSTEMCONST-REF>ATS_RCCSUPPORT</SW-SYSTEMCONST-REF>
					 </SW-SYSTEMCONST-REFS>
                          </SW-FEATURE-ELEMENTS>
                        </SW-INTERFACE-EXPORT>
                     </SW-INTERFACE-EXPORTS>
                  </SW-FEATURE-INTERFACE>
                </SW-FEATURE-INTERFACES>
             </SW-FEATURE>
          </SW-COMPONENTS>
        </SW-COMPONENT-SPEC>
       ##SW-INSTANCE-TREE-EMPTY##
     </SW-SYSTEM>
  </SW-SYSTEMS>
</MSRSW>
ATS_EMPTY_PAVAST_3


$ats_Empty_Pavast_s =~ s/##SW-INSTANCE-TREE-EMPTY##/$ats_Empty_Pacoin_s/g;

$ats_Empty_Pavala_s.= <<"ATS_EMPTY_PAVALA_0";
<?xml version="1.0" encoding="ISO-8859-1"?>
    <!DOCTYPE MSRSW PUBLIC "-//MSR//DTD MSR SOFTWARE DTD:V2.2.2:RB17:LAI:IAI:XML:MSRSW.DTD//EN"
    "msrsw_v222_rb17.xml.dtd">
    <MSRSW>
      <CATEGORY>PaVaLa</CATEGORY>
      <SW-SYSTEMS>
      <SW-SYSTEM ID="ID48226248894364">
         <LONG-NAME>EDC/ME(D) 17</LONG-NAME>
         <SHORT-NAME>MEDC17</SHORT-NAME>
         <SW-DATA-DICTIONARY-SPEC>
          </SW-DATA-DICTIONARY-SPEC>
     </SW-SYSTEM>
  </SW-SYSTEMS>
</MSRSW>
ATS_EMPTY_PAVALA_0


my $Ats_no_config_Variables_s =<<"ATS_NO_CONFIG_VARIABLES_IN_C";
const uint8 ATS_Max_Tst_Num = 0;

uint8  ATS_EnaCond_u8[1];
uint8  ATS_TstStatus[1];
#if ATS_RCCACT_SC > 0
uint8  ATS_TstStatusRCC[1];
#endif

uint8  ATS_tmpTstStatus[1];

sint16 ATS_IntvVal[1];
sint16 ATS_ActrVal[1];
ATS_NO_CONFIG_VARIABLES_IN_C

my $Ats_no_config_Switch_Case .= <<"ATS_NO_CONFIG_SWITCH_CASE_0";
const ATS_CfgDataSINT16TimerHeal_s  * ATS_GetConfigByID(uint8 numId)
{
    /* use PARAM_UNUSED to avoid compiler warnings */
    PARAM_UNUSED(numId);

    return NULL;
}
ATS_NO_CONFIG_SWITCH_CASE_0


my $Ats_no_config_Callback_s .= <<"ATS_NO_CONFIG_CALLBACK_0";
/* Configuration array for all callback functions */
const CbkFunc_pfn  ATS_CfgCbkArray_p[1] =
{
    NULL,
};
ATS_NO_CONFIG_CALLBACK_0

        #remove replacement tags in h-file
        $hfile =~ s/ATS_H_DEFINES/#define ATS_U16_SUPPORT 0\n#define ATS_RCC_SUPPORT 0\n/g;
        $hfile =~ s/ATS_H_TYPE_DEFINITIONS//g;
        $hfile =~ s/ATS_H_EXTERN_DECLARATIONS/$ats_typedef_struct_sint16_s/g;
        $hfile =~ s/ATS_H_EXTERN_APP_DECLARATIONS//g;
        $hfile =~ s/ATS_H_EXTERN_U16_DECLARATIONS//g;
        $hfile =~ s/ATS_H_EXTERN_SYSCONST_DECLARATIONS//g;
        $hfile =~ s/ATS_H_EXTERN_CALLBACK_DECLARATIONS//g;

        #remove replacement tags in c-file
        $cfile =~ s/ATS_C_DEFINES//g;
        $cfile =~ s/ATS_DEFINITIONS//g;
		$cfile =~ s/ATS_ARRAY_DEFINITION//g;
        $cfile =~ s/ATS_NOT_PAVAST//g;
        $cfile =~ s/ATS_VARIABLES/$Ats_no_config_Variables_s/g;
        $cfile =~ s/ATS_SWITCH_CASE0/$Ats_no_config_Switch_Case/g;
        $cfile =~ s/ATS_CALLBACK/$Ats_no_config_Callback_s/g;

        #text for empty reprot file
        $report .="No configuration file found.";


my $Ats_no_config_Export_s .= <<"ATS_NO_CONFIG_EXPORT_0";
<?xml version="1.0" encoding="ISO-8859-1" standalone="no"?>

<!DOCTYPE CONF PUBLIC "-//Robert Bosch GmbH//DTD CONF V 1.0//EN" "medc17_auto_export.dtd">
<CONF>
  <CFGEXP>
    <CFGEXP_ACTUATORS>
    </CFGEXP_ACTUATORS>
  </CFGEXP>
</CONF>
ATS_NO_CONFIG_EXPORT_0


        @hashGenerateFiles = (
        {
           FILENAME => $gen_headers_target . $gen_files{"headers"}[0],       #generate ats_auto_conf.h
           CONTENT => "$hfile",
        },
        {
           FILENAME => $gen_csources_target . $gen_files{"csources"}[0],      #generate ats_auto_conf.c
           CONTENT => "$cfile",
        },
        {
           FILENAME => $gen_exports_target . $gen_files{"exports"}[0],      #generate ats_auto_conf.c
           CONTENT => "$Ats_no_config_Export_s",
        },
        {
           FILENAME => $gen_pavastvariant_target . $gen_files{"pavastvariant"}[0], #generate ats_auto_pavast.xml
           CONTENT => "$ats_Empty_Pavast_s",
        },
#         {
#            FILENAME => $gen_pacoin_target . $gen_files{"pacoin"}[0],        #generate ats_auto_pacoin.xml
#            CONTENT => "$ats_Empty_Pacoin_s",
#         },
		{
           FILENAME => $gen_report_target . "/ats_report.txt",           #generate ats_report.txt
           CONTENT => "$report",
        },

     	{
           FILENAME => $gen_pavala_target . $gen_files{"pavala"}[0],        #generate ats_auto_de_pavala.xml
           CONTENT => "$ats_Empty_Pavala_s",
        },

		{
           FILENAME => $gen_pavala_target . $gen_files{"pavala"}[1],        #generate ats_auto_en_pavala.xml
           CONTENT => "$ats_Empty_Pavala_s",
        },

		{
           FILENAME => $gen_pavala_target . $gen_files{"pavala"}[2],        #generate ats_auto_it_pavala.xml
           CONTENT => "$ats_Empty_Pavala_s",
        },

		{
           FILENAME => $gen_pavala_target . $gen_files{"pavala"}[3],        #generate ats_auto_fr_pavala.xml
           CONTENT => "$ats_Empty_Pavala_s",
        },

		);

    }

#---------------------------------------------------------------------------------------------------
# STEP 3:
# - Hand over all variables needed to create some files to the function processDefinitions in this
#   module (this function is not part of the template, so it has to be created)
#---------------------------------------------------------------------------------------------------

#sub TwoDigits{ return "0" x (2 - length($_[0])) . $_[0]; }

####################################################################################################
# Process data
####################################################################################################

sub processDefinitions
{

#Parameter passing:
    my $PtHash       =  $_[0];              # Hash containing all definitions after analyse call
    my $PtIncDir     =  $_[1];              # Include path for generated h-files
    my $PtSrcDir     =  $_[2];              # Include path for generated c-files
    my $PtReportDir  =  $_[3];              # Include path for generated report-files
    my $PtSelfDir    =  $_[4];              # Directory where this pm module itself is stored
    my $PtConfH      =  $_[5];              # Path to template file for ats_auto_conf.h
    my $PtConfC      =  $_[6];              # Path to template file for ats_auto_conf.c
    my $PtExportDir  =  $_[7];              # Include path for generated ats_export.xml-files


#   A T S   v a r i a b l e s
#----------------------------

    #hashes
    #------

    my %hashAtsCfg = ();
    my %hashAtsSensorCfg = ();
    my %hashAtsFrzCfg = ();
    my %hashAtsFrzSensorCfg = ();
    my $hashAtsCfg_s;
	my $hashPlatform_s;
    my %valid_ats_element_name;
    my %invalid_ats_element_name;
    my %referenz_list_h;
    my %ats_config_h;
	my %ats_commbrk_h = ();			# Hash to store the information on whether to stop an intervention on communication break
									# between the tester and ECU
									# key	=>	ATS id asssigned
									# value	=>  Do not stop(0) or Stop(1)
    my $defaultHash =   {
                            ATS_LOWER_LIMIT => -1,
                            ATS_UPPER_LIMIT => -1,
                            ATS_CONV_FACTOR => -1,
                            ATS_CONV_OFFSET => -1,
                            ATS_CONV_NORM => -1,
                            ATS_TEST_DEACTIVATED => "FALSE",
                            ATS_LIMIT_TYPE_MASK => 0,
                            ATS_CONV_LIMIT => -1,
                            ATS_STANDBY_DEFAULT_VALUE => "0",
							ATS_SPCTMR_THD_TIME => undef,
							ATS_SPCTMR_HEALING_TIME => undef,
                        };

    #arrays
    #------

    my @hashAtsCfg = ();                     # Hash to select all ATS elements
    my @arAtsFrzCfg = ();                    # Array to select all ATS freeze elements
    my @arAtsFrzSensorCfg = ();              # Array to select all ATS freeze elements
    my @hashAtsSensorCfg = ();               # Hash to select all ATS Sensor elements
    our @hashAtsReplace = ();                # Hash to select all ATS replacements
	my @platform_array = ();
    my @ats_element_name_array = ();
    my @ats_callback_func_array = ();
	my @ats_spctmr_array = ();               #array of actuators having specific timer
    my @ats_callback_define_array = ();
    my @ats_config_array = ();
    my @ats_config_elements_array = ();

	 my @ats_v_vt_array = qw/ATS_LOWER_LIMIT
                            ATS_UPPER_LIMIT
                            ATS_CONV_FACTOR
                            ATS_CONV_OFFSET
                            ATS_CONV_NORM
                            ATS_TEST_DEACTIVATED
                            ATS_LIMIT_TYPE_MASK
                            ATS_CONV_LIMIT
                            ATS_STANDBY_DEFAULT_VALUE
                            ATS_SPCTMR_THD_TIME
                            ATS_SPCTMR_HEALING_TIME
                           /;

    my @ats_v_vt_sensor_array = qw/ATS_LOWER_LIMIT
                                   ATS_UPPER_LIMIT
                                   ATS_CONV_FACTOR
                                   ATS_CONV_OFFSET
                                   ATS_CONV_NORM
                                   ATS_LIMIT_TYPE_MASK
                                   ATS_STANDBY_DEFAULT_VALUE
                                   ATS_SPCTMR_THD_TIME
                                   ATS_SPCTMR_HEALING_TIME
                                  /;

    my @ats_config_a = qw/ATS_TIMER_BEHAVIOUR
                          ATS_MAX_INTERVENTION_TIME
                          ATS_STANDBY_DISABLED
                          ATS_MAX_VEHICLE_SPEED
                          ATS_HEALING_TIME
                          ATS_MAX_ENGINE_SPEED
                         /;

    # array of possible data types
    my @ats_datatpye_a = qw/SINT16
                            UINT16
                           /;

    #strings
    #-------
    my $name = "";
    my $frzname = "";
    my $ats_element_name = "";
    my $ats_sensor_element_name = "";
    my $ats_callback_func = "";
    my $ats_callback_func_tmp = "";
    my $ats_config = "";
    my $ats_limit_type_mask = "";
    my $ats_lower_limit = "";
    my $ats_upper_limit = "";
    my $ats_conv_factor = "";
    my $ats_conf_offset = "";
    my $ats_conf_norm = "";

    my $ats_config_elements = "";

    #String Variables for inserting into the template
    my $Ats_H_Defines = "";
    my $Ats_H_Type_Definitions = "";
    my $Ats_H_Extern_Declarations = "";
    my $Ats_H_Extern_Declarations_tmp = "";
    my $Ats_H_Extern_App_Declarations = "";
    my $Ats_H_Extern_u16_Declarations = "";
    my $Ats_H_Extern_SpcTmr_Declarations = "";
    my $Ats_H_Extern_sysconst_Declarations = "";
    my $Ats_H_Extern_Callback_Declarations = "";
    my $Ats_Definitions = "";
	my $Ats_Definitions_Array = "";
    my $Ats_not_pavast = "";
    my $Ats_Variables = "";
    my $Ats_Switch_Case = "";
    my $Ats_C_Defines = "";
    my $Ats_Callback = "";
    my $Ats_rcc = "";
    my $ats_st_define_available = "";


    my $loop;
    my $loop1;
    my $loop2;
    my $lang;
    my $tmp;
    my $tmp1;
    my $tmp2;
    my $dblcnt;
    my $i;
    my $n;
    my $number = 1;
    my $number_hex;
    my $ats_numOfElements_s;
    my $ats_numOfElementsPlusOne_s;
    my $ats_num_sysconst_s = 0;
    my $ats_U16_s = "FALSE";              #uint16 flag for enabling structures
    my $ats_S16_s = "FALSE";              #sint16 flag for enabling structures
	my $ats_U16_SpcHeal_s = "FALSE";      #uint16 with specific timer flag for enabling structures
	my $ats_U16_SpcNoHeal_s = "FALSE";    #uint16 with specific timer flag for enabling structures
	my $ats_S16_SpcHeal_s = "FALSE";      #sint16 with specific timer flag for enabling structures
	my $ats_S16_SpcNoHeal_s = "FALSE";    #sint16 with specific timer flag for enabling structures
	my $SpcTmrEleCount =0; 			   #count of no of elements configured specific timer
	my $borderSensorNoHeal=0;
	my $borderSensorHeal=0;
	my $borderSensorGenTmr =0;
	my $borderSint16SpcTmrNoHeal = 0;
	my $borderSint16SpcTmrHeal = 0;
	my $borderSint16GenTmr = 0;
	my $borderUint16SpcTmrNoHeal = 0;
	my $borderUint16SpcTmrHeal = 0;
	my $borderUint16GenTmr =0;
	my $SpcTmrArrSize = 0;
    my $ats_RCC_s = "FALSE";
    my $ats_Sw_Class_Instance;
    my %ats_PaVaLa_Instance = ();
    my $ats_pacoin;
    my $ats_sw_collection;

    my $ats_no_VT_found_UINT16_s = "NO_VT_FOUND";
    my $ats_no_VT_found_SINT16_s = "NO_VT_FOUND";
    my $ats_no_VT_found_RCC_s = "NO_VT_FOUND";

    my $ats_ctnum_s;
    my $ats_dig_act_ph;
    my $ats_temp_dig_act_s;
    my $ats_datatype_right_s;
    my $ats_dig_act_already_exists_s;
    my $ats_onvalues_pa = [];
    my $ats_warning = [];
    my $ats_sensor_warning = [];
    my $ats_rcc_enable_s;
	my $ats_mcop_enable_s = "TRUE";

    #anonymer hash
    #-------------
    my $v_vt_hash = {};


####################################################################################################
# Initialize hashes with configuration template files
#
# Initialize file handles for .h- and .c-files
####################################################################################################

    $hfile = conf_process::GetFileContent(WhoAmI, "$$PtSelfDir/$$PtConfH");

    $cfile = conf_process::GetFileContent(WhoAmI, "$$PtSelfDir/$$PtConfC");

####################################################################################################
# Put all ATS elements configured in ATS_conf.xml-files into an array.
####################################################################################################


    if(exists $$PtHash{ATS}->{ATS_ELEMENT})
    {
        @hashAtsCfg  = @{$$PtHash{ATS}->{ATS_ELEMENT}};                                       #get all ATS elements
    }

    if(exists $$PtHash{ATS}->{ATS_SENSOR_ELEMENTS}->{ATS_SENSOR_ELEMENT})
    {
        @hashAtsSensorCfg  = @{$$PtHash{ATS}->{ATS_SENSOR_ELEMENTS}->{ATS_SENSOR_ELEMENT}};   #get all ATS Sensor elements
    }

	if(exists $$PtHash{ATS}->{ATS_MCOP_CALL_TREE})
	{
		if(uc($$PtHash{ATS}->{ATS_MCOP_CALL_TREE}->{content} eq 'DISABLE'))
		{
			$ats_mcop_enable_s = "FALSE" ;
		}
		else
		{
			$ats_mcop_enable_s = "TRUE";
		}
	}
	else
	{
		$ats_mcop_enable_s = "TRUE";
	}

	$hashPlatform_s = $$PtHash{ATS}{ATS_PLATFORM_SELECT};
	if(defined ($hashPlatform_s))
	{
        @platform_array = @{$$PtHash{ATS}->{ATS_PLATFORM_SELECT}};
		foreach $name (@platform_array)
		{
		    if($name->{FileRef} =~ /atsextd_std_platformsel_confdata.xml$/i)
			{
				if(uc($name->{ATS_PLATFORM}->{content}) eq "CVP")
				{
					$platform = "CVP";
					if(exists $$PtHash{ATS}->{ATS_ELEMENT_REPLACE})
					{
						@hashAtsReplace  = @{$$PtHash{ATS}->{ATS_ELEMENT_REPLACE}};                #get all ATS element replacements
					}
					if(exists $$PtHash{ATS}->{ATS_FREEZE_ELEMENT})                            #Freeze elements in CVP!
					{
						conf_process::Exit("Freeze elements cannot be configured in CVP projects");
					}
				}
				elsif(uc($name->{ATS_PLATFORM}->{content}) eq "PCP")
				{
					$platform = "PCP";
					if(exists $$PtHash{ATS}->{ATS_ELEMENT_REPLACE})
					{
						conf_process::Exit("Replace elements cannot be configured in Passenger car projects");
					}
					if(exists $PtHash->{ATS}->{ATS_FREEZE_ELEMENT}) #get all ATS freeze elements
					{
						@arAtsFrzCfg  = @{$$PtHash{ATS}->{ATS_FREEZE_ELEMENT}};
						anyDoubleSdCaption($PtHash->{ATS}->{ATS_FREEZE_ELEMENT});
						checkIncompleteSD($PtHash->{ATS}->{ATS_FREEZE_ELEMENT});
					}

					if(exists $$PtHash{ATS}->{ATS_FREEZE_SENSOR_ELEMENTS}->{ATS_FREEZE_SENSOR_ELEMENT})  #get all ATS freeze Sensor elements
					{
						@arAtsFrzSensorCfg  = @{$$PtHash{ATS}->{ATS_FREEZE_SENSOR_ELEMENTS}->{ATS_FREEZE_SENSOR_ELEMENT}};
						anyDoubleSdCaption($PtHash->{ATS}->{ATS_FREEZE_SENSOR_ELEMENTS}->{ATS_FREEZE_SENSOR_ELEMENT});
						checkIncompleteSD($PtHash->{ATS}->{ATS_FREEZE_SENSOR_ELEMENTS}->{ATS_FREEZE_SENSOR_ELEMENT});
					}
				}
				else
				{
					conf_process::Exit("ATS_PLATFORM configuration is not existing. Contact PRes of DiaBas Package !!");
				}
			}
			else
			{
				conf_process::Exit("ATS_PLATFORM configuration should not be defined in $name->{FileRef}!!");
			}
		}
	}
	else
	{
		conf_process::Exit("ATS_PLATFORM configuration is not existing. Contact PRes of DiaBas Package !!");
	}


if($platform eq "PCP")
{
####################################################################################################
# clean freeze-array
####################################################################################################

    @arAtsFrzCfg = CleanArray(@arAtsFrzCfg);
    @arAtsFrzSensorCfg = CleanArray(@arAtsFrzSensorCfg);


####################################################################################################
# create hash with ATS elements
####################################################################################################
    foreach my $elm (@hashAtsCfg)
    {
      $hashAtsCfg{$elm->{ATS_ELEMENT_NAME}{content}} = $elm;
    }


####################################################################################################
# create hash with ATS freeze elements
####################################################################################################

    foreach my $elm (@arAtsFrzCfg)
    {
        if(defined $hashAtsFrzCfg{$elm->{ATS_FREEZE_ELEMENT_NAME}->{content}} )
        {
            conf_process::Exit('ATS : ' . $elm->{ATS_FREEZE_ELEMENT_NAME}->{content} . ": Multiple freeze configuration of actuator element in $elm->{FileRef}");
        }
        else
        {
            $hashAtsFrzCfg{$elm->{ATS_FREEZE_ELEMENT_NAME}->{content}} = $elm;
        }

    }


    ####################################################################################################
    # create hash with ATS sensor elements
    ####################################################################################################
    foreach my $elm (@hashAtsSensorCfg)
    {
      $hashAtsSensorCfg{$elm->{ATS_SENSOR_ELEMENT_NAME}{content}} = $elm;
    }


    ####################################################################################################
    # create hash with ATS freeze sensor elements
    ####################################################################################################


    foreach my $elm (@arAtsFrzSensorCfg)
    {

        if( defined $hashAtsFrzSensorCfg{$elm->{ATS_FREEZE_SENSOR_ELEMENT_NAME}->{content}} )
        {
            conf_process::Exit('ATS : ' . $elm->{ATS_FREEZE_SENSOR_ELEMENT_NAME}->{content} . ": Multiple freeze configuration of sensor element in $elm->{FileRef}");

        }
        else
        {
            $hashAtsFrzSensorCfg{$elm->{ATS_FREEZE_SENSOR_ELEMENT_NAME}->{content}} = $elm;
        }
    }


####################################################################################################
# check whether actuator and sensor of freeze configuration exists in base configuration
####################################################################################################

    foreach $name (sort(keys(%hashAtsFrzCfg)))
    {
        my $name1;
        $dblcnt = 0;
        foreach $name1 (sort(keys(%hashAtsCfg)))
        {
            if ($name eq $name1)
            {
                # increment counter if element exists in freeze and base configuration
                $dblcnt = $dblcnt+1;
            }
        }
    }


    foreach $name (sort(keys(%hashAtsFrzSensorCfg)))
    {
        my $name1;
        $dblcnt = 0;
        foreach $name1 (sort(keys(%hashAtsSensorCfg)))
        {
            if ($name eq $name1)
            {
                # increment counter if element exists in freeze and base configuration
                $dblcnt = $dblcnt+1;
            }
        }
    }


    ####################################################################################################
    # only V or VT TAGs are allowed in one freeze configuration
    ####################################################################################################

    # check all sensors with freeze configuration
    foreach $name (sort(keys(%hashAtsFrzSensorCfg)))
    {
        my $calvalue = 0;
        my $sens = $hashAtsFrzSensorCfg{$name};

        # prepare hash to use functions of package freezesensor
        bless $sens, "freezesensor";

        # demand calibration state of sensor hash
        $calvalue = $sens->IsCalibrateable();
        $sens->{calibrateable} = $calvalue;

        # mix of V and VT tags within one sensor configuration
        if ($calvalue == 2)
        {
            conf_process::Exit(WhoAmI() . ": prohibited mix of V and VT tags within freeze sensor configuration of sensor: ".$name);
        }
    }


    # check all actuators with freeze configuration
    foreach $name (sort(keys(%hashAtsFrzCfg)))
    {
        my $calvalue = 0;
        my $act = $hashAtsFrzCfg{$name};

        # prepare hash to use functions of package freezeactuator
        bless $act, "freezeactuator";

        # demand calibration state of actuator hash
        $calvalue = $act->IsCalibrateable();
        $act->{calibrateable} = $calvalue;

        # mix of V and VT tags within one actuator actuator configuration
        if ($calvalue == 2)
        {
            conf_process::Exit(WhoAmI() . ": prohibited mix of V and VT tags within freeze actuator configuration of actuator: ".$name);
        }

    }

    #Loop all actuators in the orignal hash and check if the same actuator exists in the freeze config
    #overwrite the original hash elements with freeze elements if exists
    foreach my $elmName  (sort(keys(%hashAtsCfg)))
    {
		if(defined($hashAtsFrzCfg{$elmName}))
        {
        	# To make equal no of tags when specific timer is configured
			if(defined ($hashAtsFrzCfg{$elmName}->{ATS_FREEZE_SPC_TMR}->{content}))
			{
				if($hashAtsFrzCfg{$elmName}->{ATS_FREEZE_SPC_TMR}->{content} eq "ENABLE")		#Timer enabled in Freeze configuration
				{
					MakTagsEql($hashAtsFrzCfg{$elmName}, $hashAtsCfg{$elmName});
				}
			}
            #Actuator is in both configuration, copy the freeze configuration to the original one
            CopyHash($hashAtsFrzCfg{$elmName}, $hashAtsCfg{$elmName});
        }
    }
}

    conf_process::Log("...Done initializing. \n");

 #   $ats_numOfElements_s = $#hashAtsCfg;

    my $valid_ats_element_name_ptr = {};
    my $valid_ats_element_name_report_ptr = {};
    my %valid_ats_element_name_report_hash;
    my %valid_ats_sensor_element_name_report_hash;
    my $invalid_ats_element_name = {};
    my $warning_ats_element_name = {};

    my $valid_ats_sensor_element_name_ptr = {};
    my $invalid_ats_sensor_element_name = {};
    my $warning_ats_sensor_element_name = {};

    $hashAtsCfg_s  = $$PtHash{ATS}{ATS_CONFIG};                        #get all ATS config elements

#-------------   A T S   E L E M E N T   N A M E   -------------------------------------------------


    foreach $name (@hashAtsCfg)
    {

        #---   A T S _ E L E M E N T _ N A M E    -------------

        #read out all necessary values from *ats_conf.xml

        if(!defined($name->{ATS_ELEMENT_NAME}->{content}) || $name->{ATS_ELEMENT_NAME}->{content} eq "")
        {
            conf_process::Exit("Element Name not existing" . $name->{FileRef});
        }

        #remove whitespaces in front of and after the text
        $name->{ATS_ELEMENT_NAME}->{content} =~ s/\s*(\w+)\s*/$1/g;


        $ats_element_name = $name->{ATS_ELEMENT_NAME}->{content};

        unless(exists $valid_ats_element_name_ptr->{$ats_element_name})
        {
            my $v_vt_tmp;

            $v_vt_hash = {};

            #delete array for this cycle
            $ats_warning = ();

            if(length($ats_element_name) >= 28)
            {
                push @{$ats_warning}, "Number of character greater than 28!";
            }

			if($platform eq "CVP")
			{
			    Replace_Limits($name);
			}

            #check if lower limit is lower as upper limit otherwise swap the limits.
            if(exists ($name->{ATS_LOWER_LIMIT}->{V}))
            {
                if($name->{ATS_UPPER_LIMIT}->{V}->{content} < $name->{ATS_LOWER_LIMIT}->{V}->{content})
                {

                    $tmp = $name->{ATS_LOWER_LIMIT}->{V}->{content};
                    $name->{ATS_LOWER_LIMIT}->{V}->{content} = $name->{ATS_UPPER_LIMIT}->{V}->{content};
                    $name->{ATS_UPPER_LIMIT}->{V}->{content} = $tmp;
                    if($platform eq "PCP")
			        {
                        # check whether limits are configured in freeze configuration
                        if(exists ($hashAtsFrzCfg{$ats_element_name}->{ATS_FREEZE_LOWER_LIMIT}->{V}))
                        {
                            # limit is configured in freeze configuration
                            push @{$ats_warning}, "Limits in freeze configuration were mixed up. Limits are corrected by the script!";
                        }
                        else
                        {
                            # limit is configured in base configuration
                            push @{$ats_warning}, "Limits were mixed up. Limits are corrected by the script!";
                        }
                    }
				}
            }
            elsif(exists ($name->{ATS_LOWER_LIMIT}->{VT}))
            {
                if($name->{ATS_UPPER_LIMIT}->{VT}->{content} < $name->{ATS_LOWER_LIMIT}->{VT}->{content})
                {
                    $tmp = $name->{ATS_LOWER_LIMIT}->{VT}->{content};
                    $name->{ATS_LOWER_LIMIT}->{VT}->{content} = $name->{ATS_UPPER_LIMIT}->{VT}->{content};
                    $name->{ATS_UPPER_LIMIT}->{VT}->{content} = $tmp;
                    push @{$ats_warning}, "Limits were mixed up. Limits are corrected by the script!";
                    if($platform eq "PCP")
					{
                        # check whether limits are configured in freeze configuration
                        if(exists ($hashAtsFrzCfg{$name}->{ATS_LOWER_LIMIT}->{VT}))
                        {
                            # limit is configured in freeze configuration
                            push @{$ats_warning}, "Limits in freeze configuration were mixed up. Limits are corrected by the script!";
                        }
                        else
                        {
                            # limit is configured in base configuration
                            push @{$ats_warning}, "Limits were mixed up. Limits are corrected by the script!";
                        }
					}
                }
            }
            else
            {
                ;
            }

            #--- Check if ATS_DATA_TYPE is defined ---
            if(defined($name->{ATS_DATA_TYPE}->{content}))
            {
                $ats_datatype_right_s = "FALSE";

                foreach $loop1 (@ats_datatpye_a)
                {
                    if($loop1 eq uc($name->{ATS_DATA_TYPE}->{content}))
                    {
                        $ats_datatype_right_s = "TRUE";
                    }
                }

                if($ats_datatype_right_s eq "TRUE")
                {
                    $v_vt_hash->{ATS_DATA_TYPE} = $name->{ATS_DATA_TYPE}->{content};
                }
                else
                {
                    $invalid_ats_element_name->{$ats_element_name}->{ATS_DATA_TYPE} = "ATS_DATA_TYPE is not the right data type";
                    push (@{$invalid_ats_element_name->{$ats_element_name}->{Reason}}, "ATS_DATA_TYPE is not the right data type");
                    conf_process::Log("\n# ATS " . $ats_element_name . " wrong data type.");
                }

            }
            else
            {
                #default value for ATS_DATA_TYPE
                $v_vt_hash->{ATS_DATA_TYPE} = "SINT16";
            }

            foreach $loop (@ats_v_vt_array)
            {
                if(exists($name->{$loop}))
                {
                    ($v_vt_tmp, $v_vt_hash->{$loop}) = Get_Value_of_tags($name,$loop,$ats_warning);

                    if(uc($v_vt_hash->{ATS_DATA_TYPE}) eq "UINT16")
                    {
                        if($v_vt_tmp eq "VT")
                        {
                            $ats_no_VT_found_UINT16_s = "VT_FOUND";
                        }
                    }
                    elsif(uc($v_vt_hash->{ATS_DATA_TYPE}) eq "SINT16")
                    {
                        if($v_vt_tmp eq "VT")
                        {
                            $ats_no_VT_found_SINT16_s = "VT_FOUND";
                        }
                    }
                    else
                    {
                        ;
                    }


                    unless(defined($v_vt_hash->{type}))
                    {
                        $v_vt_hash->{type} = $v_vt_tmp;
                    }
                    else
                    {
                        if($v_vt_hash->{type} ne $v_vt_tmp)
                        {
                            #save type
                            $v_vt_hash->{type} = "V_VT_MIXED";
                            conf_process::Log("\n# ATS " . $ats_element_name . ": V and VT are mixed.");
                        }
                        else
                        {
                            #save type
                            $v_vt_hash->{type} = $v_vt_tmp;
                        }
                    }

					if($platform eq "CVP")
					{
                        # replace parameter type
                        $v_vt_hash->{type} = Replace_Type($name->{ATS_ELEMENT_NAME}->{content},$v_vt_hash->{type});
					}

                    #write warnings to warninghash
                    if(($#{$ats_warning})>-1)
                    {
                        $warning_ats_element_name->{$ats_element_name} = {
                                                                            Reason  =>  [],
                                                                         };
                        foreach $tmp (@{$ats_warning})
                        {
                            push (@{$warning_ats_element_name->{$ats_element_name}->{Reason}}, $tmp);
                        }
                    }

                }
                else
                {
                   #set defaul values
                   $v_vt_hash->{$loop} = $defaultHash->{$loop};
                }
            }

           #Save pointer of hash form aktual actuator
           $valid_ats_element_name_ptr->{$ats_element_name} = $v_vt_hash;


           #--- Check if DESC is defined ---
           if(defined($name->{DESC}->{content}))
           {
               #Description of actuator test for export file
               $valid_ats_element_name_ptr->{$ats_element_name}->{ATS_DESC} = $name->{DESC}->{content};
           }
           else
           {
               #default description
               $valid_ats_element_name_ptr->{$ats_element_name}->{ATS_DESC} = "No description available";
           }

           #--- Check if ATS_CLASS is defined ---
           if(defined($name->{ATS_CLASS}->{content}))
           {
               #Class of actuator test for export file
               $valid_ats_element_name_ptr->{$ats_element_name}->{ATS_CLASS} = $name->{ATS_CLASS}->{content};
           }
           else
           {
               #default value for ATS_CLASS
               $valid_ats_element_name_ptr->{$ats_element_name}->{ATS_CLASS} = "digital";
           }


           #--- Check if ATS_COMPU_METHOD is defined ---
           if(defined($name->{ATS_COMPU_METHOD}->{content}))
           {
               #compu method of actuator test
               $valid_ats_element_name_ptr->{$ats_element_name}->{ATS_COMPU_METHOD} = $name->{ATS_COMPU_METHOD}->{content};
           }
           else
           {
               #default value for ATS_COMPU_METHOD
               $valid_ats_element_name_ptr->{$ats_element_name}->{ATS_COMPU_METHOD} = "Compu Method not defined";
           }

           #--- Check if ATS_SPC_TMR is defined ---
		    if(exists($name->{ATS_SPC_TMR}))
		    {
			    if(uc($name->{ATS_SPC_TMR}->{content}) eq "ENABLE")
			    {
			        #specific timer for the actuator test
                    $valid_ats_element_name_ptr->{$ats_element_name}->{ATS_SPC_TMR} = $name->{ATS_SPC_TMR}->{content};
			        $SpcTmrEleCount++;
					push(@ats_spctmr_array,$name);                                          #get all ATS elements with specific timer
			        if(exists($name->{ATS_SPCTMR_THD_TIME}->{VT}))
			        {
				    	if($name->{ATS_SPCTMR_THD_TIME}->{VT}->{content} eq "")
					    {
				     		conf_process::Exit("Actuator Element has configured Specific timer but threshold value is not given" . $name->{FileRef});
					    }
			        }
				    elsif(exists($name->{ATS_SPCTMR_THD_TIME}->{V}))
			        {
					    if($name->{ATS_SPCTMR_THD_TIME}->{V}->{content} eq "")
					    {
					    	conf_process::Exit("Actuator Element has configured Specific timer but threshold value is not given" . $name->{FileRef});
					    }
			        }
					else
					{
					    conf_process::Exit("Actuator Element has configured Specific timer but threshold value is not given" . $name->{FileRef});
					}
			        if(defined($name->{ATS_SPCTMR_TMRBEHVR}->{content}))
			        {
						if(($name->{ATS_SPCTMR_TMRBEHVR}->{content} eq "0")||($name->{ATS_SPCTMR_TMRBEHVR}->{content} eq "1"))
						{
    			            #timer behaviour of specific timer for the actuator test
                            $valid_ats_element_name_ptr->{$ats_element_name}->{ATS_SPCTMR_TMRBEHVR} = $name->{ATS_SPCTMR_TMRBEHVR}->{content};
						}
						else
						{
						    conf_process::Exit("Actuator Element has given an invalid Timer Behaviour value" . $name->{FileRef});
						}
			        }
			        else
			        {
			            #default value for ATS_SPCTMR_TMRBEHVR
                        $valid_ats_element_name_ptr->{$ats_element_name}->{ATS_SPCTMR_TMRBEHVR} = "0";
			        }
					if(defined ($name->{ATS_SPCTMR_HEALING}->{content}))
					{
						if($name->{ATS_SPCTMR_HEALING}->{content} eq "ENABLE")
						{
							#Healing of specific timer for the actuator test
							$valid_ats_element_name_ptr->{$ats_element_name}->{ATS_SPCTMR_HEALING} = $name->{ATS_SPCTMR_HEALING}->{content};
							if(exists($name->{ATS_SPCTMR_HEALING_TIME}->{VT}))
							{
								if($name->{ATS_SPCTMR_HEALING_TIME}->{VT}->{content} ne "")
								{
									#Healing of specific timer for the actuator test
									$valid_ats_element_name_ptr->{$ats_element_name}->{ATS_SPCTMR_HEALING_TIME} = $name->{ATS_SPCTMR_HEALING_TIME}->{VT}->{content};
								}
								else
								{
								conf_process::Exit("Actuator Element has configured Specific timer healing but healing value is not given" . $name->{FileRef});
								}
							}
							elsif(exists($name->{ATS_SPCTMR_HEALING_TIME}->{V}))
							{
								if($name->{ATS_SPCTMR_HEALING_TIME}->{V}->{content} ne "")
								{
									#Healing of specific timer for the actuator test
									$valid_ats_element_name_ptr->{$ats_element_name}->{ATS_SPCTMR_HEALING_TIME} = $name->{ATS_SPCTMR_HEALING_TIME}->{V}->{content};
								}
								else
								{
									conf_process::Exit("Actuator Element has configured Specific timer healing but healing value is not given" . $name->{FileRef});
								}
							}
							else
							{
								 conf_process::Exit("Actuator Element has configured Specific timer healing but healing value is not given" . $name->{FileRef});
							}
						}
						else
						{
						   #default value for ATS_SPCTMR_HEALING
						   $valid_ats_element_name_ptr->{$ats_element_name}->{ATS_SPCTMR_HEALING} = "DISABLE";
						}
					}
					else
					{
						#default value for ATS_SPCTMR_HEALING
						$valid_ats_element_name_ptr->{$ats_element_name}->{ATS_SPCTMR_HEALING} = "DISABLE";
					}
                }
                else
                {
                   #default value for ATS_SPC_TMR
                   $valid_ats_element_name_ptr->{$ats_element_name}->{ATS_SPC_TMR} = "DISABLE";
                }
			}
			else
			{
				#default value for ATS_SPC_TMR
                $valid_ats_element_name_ptr->{$ats_element_name}->{ATS_SPC_TMR} = "DISABLE";
			}

		 if($platform eq "CVP")
			{
		        #replace computation method if availabe
                $valid_ats_element_name_ptr->{$ats_element_name}->{ATS_COMPU_METHOD} = Replace_Compu_Name($ats_element_name, $valid_ats_element_name_ptr->{$ats_element_name});
            }


          #--- Check if ATS_POS_SIGNUM is defined ---
           if(defined($name->{ATS_POS_SIGNUM}->{content}))
           {
               #position of actuator test
               $valid_ats_element_name_ptr->{$ats_element_name}->{ATS_POS_SIGNUM} = $name->{ATS_POS_SIGNUM}->{content};
           }
           else
           {
               #default value for ATS_POS_SIGNUM
               $valid_ats_element_name_ptr->{$ats_element_name}->{ATS_POS_SIGNUM} = "No Signal number configured";
           }

 		   #--- Check if Module name  is defined ---
           if($name->{Module}=~//)
		   {
               $valid_ats_element_name_ptr->{$ats_element_name}->{Module} = $name->{Module};
			}
           else
           {
               $valid_ats_element_name_ptr->{$ats_element_name}->{Module} = "The Module name ( <SW FEATURE REF> tag ) is empty in the configured file";
			}
           #--- Check if FileRef is defined ---
           if(defined($name->{FileRef}))
           {
               #file ref of actuator element
               $valid_ats_element_name_ptr->{$ats_element_name}->{FileRef} = $name->{FileRef};
           }

		    if($platform eq "PCP")
		    {
                #--- Check if FileRef of freeze configuration is defined ---
                if(defined($name->{FileRef_Freeze}))
                {
                    #freeze configuration file available
                    $valid_ats_element_name_ptr->{$ats_element_name}->{Freeze_available} = "YES";
					if($name->{Module_Freeze}=~//)
					{
						$valid_ats_element_name_ptr->{$ats_element_name}->{Module_Freeze} = $name->{Module_Freeze};
                    }
					else
					{
						$valid_ats_element_name_ptr->{$ats_element_name}->{Module_Freeze} = "The Module name ( <SW FEATURE REF> tag ) is empty in the configured file";
					}
					$valid_ats_element_name_ptr->{$ats_element_name}->{FileRef_Freeze} = $name->{FileRef_Freeze};
                }
                else
                {
                    #no freeze configuration file available
                    $valid_ats_element_name_ptr->{$ats_element_name}->{Freeze_available} = "NO";
					$valid_ats_element_name_ptr->{$ats_element_name}->{Module_Freeze} = "---";
                    $valid_ats_element_name_ptr->{$ats_element_name}->{FileRef_Freeze} = "---";
                }
			}

           #--- Check if ATS_OFF_VALUE is defined (only necessary for digital actuators!!!) ---

           if($valid_ats_element_name_ptr->{$ats_element_name}->{ATS_CLASS} eq "digital")
           {
               if(exists($name->{ATS_DIGITAL_ACTUATOR}->{ATS_OFF_VALUE}))
               {
                   if(defined($name->{ATS_DIGITAL_ACTUATOR}->{ATS_OFF_VALUE}->{content}))
                   {
                       #copy ATS_ON_VALUEs to anonymous array
                       $ats_onvalues_pa = $name->{ATS_DIGITAL_ACTUATOR}->{ATS_ON_VALUES}->{ATS_ON_VALUE};

                       if($#{$ats_onvalues_pa}>-1)
                       {
                           #init hash
                           $ats_dig_act_ph = {};
                           $ats_dig_act_ph->{$name->{ATS_DIGITAL_ACTUATOR}->{ATS_OFF_VALUE}->{content}} = "";

                           #go over all ATS_ON_VALUEs
                           foreach $loop (@$ats_onvalues_pa)
                           {
                               $ats_temp_dig_act_s = $loop->{content};

                               $ats_dig_act_already_exists_s = "FALSE";

                               if(exists($ats_dig_act_ph->{$ats_temp_dig_act_s}))
                               {
                                   $ats_dig_act_already_exists_s = "TRUE";
                                   last;
                               }
                               else
                               {
                                   $ats_dig_act_already_exists_s = "FALSE";
                                   $ats_dig_act_ph->{$ats_temp_dig_act_s} = "";
                               }
                           }

                           #delete ats_ctnum_s for the next actuator
                           $ats_ctnum_s = 0;

                           if($ats_dig_act_already_exists_s eq "FALSE")
                           {
                               $valid_ats_element_name_ptr->{$ats_element_name}->{ATS_DIGITAL_ACTUATOR}->{ATS_OFF_VALUE} = $name->{ATS_DIGITAL_ACTUATOR}->{ATS_OFF_VALUE}->{content};

                               foreach $loop (sort @$ats_onvalues_pa)
                               {
                                   $valid_ats_element_name_ptr->{$ats_element_name}->{ATS_DIGITAL_ACTUATOR}->{ATS_ON_VALUE}->[$ats_ctnum_s] = $loop->{content};
                                   $ats_ctnum_s++;
                               }
                           }
                           else
                           {
                               $invalid_ats_element_name->{$ats_element_name}->{ATS_DIGITAL_ACTUATOR}->{ATS_OFF_VALUE} = $name->{ATS_DIGITAL_ACTUATOR}->{ATS_OFF_VALUE}->{content};

                               push (@{$invalid_ats_element_name->{$ats_element_name}->{Reason}=[]}, "ATS_ON_VALUE multiple configured");
                               foreach $loop (sort @$ats_onvalues_pa)
                               {
                                   $invalid_ats_element_name->{$ats_element_name}->{ATS_DIGITAL_ACTUATOR}->{ATS_ON_VALUE}->[$ats_ctnum_s] = $loop->{content};
                                   $ats_ctnum_s++;
                               }
                           }
                       }
                       else
                       {
                           #no ATS_ON_VALUE defined

                           #write ATS_OFF_VALUE to valid hash
                           $valid_ats_element_name_ptr->{$ats_element_name}->{ATS_DIGITAL_ACTUATOR}->{ATS_OFF_VALUE} = $name->{ATS_DIGITAL_ACTUATOR}->{ATS_OFF_VALUE}->{content};

                           #default value for ATS_OFF_VALUE
                           $valid_ats_element_name_ptr->{$ats_element_name}->{ATS_DIGITAL_ACTUATOR}->{ATS_ON_VALUE}->[0] = -1;

                           push (@{$warning_ats_element_name->{$ats_element_name}->{Reason}}, "ATS_ON_VALUE not defined");
                       }
                   }
                }
                else
                {
                    #default value for ATS_OFF_VALUE
                    $valid_ats_element_name_ptr->{$ats_element_name}->{ATS_DIGITAL_ACTUATOR}->{ATS_OFF_VALUE} = -1;

                    push (@{$warning_ats_element_name->{$ats_element_name}->{Reason}}, "ATS_OFF_VALUE not defined");
                }
            }

            if(($valid_ats_element_name_ptr->{$ats_element_name}->{ATS_CLASS} eq "analogue") &&
               (defined($name->{ATS_DIGITAL_ACTUATOR}->{ATS_OFF_VALUE}->{content}))
              )
            {
                $invalid_ats_element_name->{$ats_element_name}->{ATS_ELEMENT_NAME} = $ats_element_name;

                push (@{$invalid_ats_element_name->{$ats_element_name}->{Reason}}, "ATS_DIGITAL_ACTUATOR is not allowed for analogue actuators");
            }


        }
        else
        {
            $invalid_ats_element_name->{$ats_element_name}->{ATS_ELEMENT_NAME} = "ATS name is multiple configured";
            push (@{$invalid_ats_element_name->{$ats_element_name}->{Reason}}, "Actuator is multiple configured");
            conf_process::Log("\n# ATS " . $ats_element_name . " is multiple configured.");
        }

        #---   A T S _ C A L L B A C K _ F U N C   -------------

        if(defined($name->{ATS_CALLBACK_FUNC}->{content}))
        {
            #remove whitespaces in front of and after the text
            $name->{ATS_CALLBACK_FUNC}->{content} =~ s/\s*(\w+)\s*/$1/g;
            #$ats_callback_func = $name->{ATS_CALLBACK_FUNC}->{content};
            #push (@ats_callback_func_array, $ats_callback_func);
            $valid_ats_element_name_ptr->{$ats_element_name}->{ATS_CALLBACK_FUNC} = $name->{ATS_CALLBACK_FUNC}->{content};
        }
		else
        {
            #push (@ats_callback_func_array, "NULL");
            $valid_ats_element_name_ptr->{$ats_element_name}->{ATS_CALLBACK_FUNC} = "NULL";
        }

		# if an global callback function for remote control is defined then use it instead of NULL

		if(defined($hashAtsCfg_s))    #if global configurations are defined
		{
			if(defined($hashAtsCfg_s->{ATS_RCC_CALLBACK}->{content}))   # tag is having some content
			{
				if($platform eq "CVP")  #cvp projects
				{
					if($hashAtsCfg_s->{ATS_RCC_ENABLED}->{content} eq "TRUE")  #RCC enabled
					{
						if($hashAtsCfg_s->{ATS_RCC_CALLBACK}->{content} ne "")
						{
							if($valid_ats_element_name_ptr->{$ats_element_name}->{ATS_CALLBACK_FUNC} eq "NULL")
							{
								my $ATS_conv_tmp_s = $hashAtsCfg_s->{ATS_RCC_CALLBACK}->{content};
								#remove whitespaces in front of and after the text
								$ATS_conv_tmp_s =~ s/\s*(\w+)\s*/$1/g;
								$valid_ats_element_name_ptr->{$ats_element_name}->{ATS_CALLBACK_FUNC} = $ATS_conv_tmp_s;
							}
							else
							{
								# element specific callback function is already configured #
							}
						}
						else   #cvp rcc enabled and left empty
						{
							conf_process::Exit("ATS_RCC_CALLBACK is left empty. Check ATS global configuration in ats_std_confdata.xml");
						}
					}
					else   #cvp without RCC
					{
						conf_process::Exit("ATS_RCC_CALLBACK is not supported if RCC is disabled. Check ATS global configuration in ats_std_confdata.xml");
					}
				}
				else  #pcp projects
				{
					conf_process::Exit("ATS_RCC_CALLBACK can be configured only in CVP Projects. Check ATS global configuration in ats_std_confdata.xml");
				}
			}
			else
			{
				#if the tag is not configured at all do nothing
			}
		}
		else
		{
			#do nothing global configuration missing#
		}


		#----Behavioiur on Communication broken---------------
		if(defined($name->{ATS_TSTCOMBRKN}))
        {
			$valid_ats_element_name_ptr->{$ats_element_name}->{ATS_TSTCOMBRKN} = $name->{ATS_TSTCOMBRKN}->{content};

		}
		else
		{
			# Default value if not configured
			# Non - Torque increasing intervention
			# Stop the intervention on communication break between the tester and ECU
			$valid_ats_element_name_ptr->{$ats_element_name}->{ATS_TSTCOMBRKN} = '1';

		}





        #---   A T S _ S Y S _ C O N S T _ G E N   -------------


        if(defined($name->{ATS_SYS_CONST_GEN}->{content}))
        {
            #generating of systemconstants
            $valid_ats_element_name_ptr->{$ats_element_name}->{ATS_SYS_CONST_GEN} = $name->{ATS_SYS_CONST_GEN}->{content};
        }
        else
        {
            #default value for ATS_SYS_CONST_GEN
            $valid_ats_element_name_ptr->{$ats_element_name}->{ATS_SYS_CONST_GEN} = "FALSE";
        }

        if(($valid_ats_element_name_ptr->{$ats_element_name}->{type} eq "VT")&&
           ($valid_ats_element_name_ptr->{$ats_element_name}->{ATS_SYS_CONST_GEN} eq "TRUE")
          )
        {
            #Warining: ATS_CLASS = VT and ATS_SYS_CONST_GEN = TRUE not meaningful
            push (@{$warning_ats_element_name->{$ats_element_name}->{Reason}}, "ATS_CLASS = VT and ATS_SYS_CONST_GEN = TRUE not meaningful");

            #use default value for ATS_SYS_CONST_GEN
            $valid_ats_element_name_ptr->{$ats_element_name}->{ATS_SYS_CONST_GEN} = "FALSE";
        }

    }# end foreach loop

	if($platform eq "PCP")
	{
		 #call the subroutine to check if only sd is configured or there is a freeze configuration available
   		 CheckSdFreezeConfig(\@hashAtsCfg,$valid_ats_element_name_ptr);

      	 #Loop all sensors in the orignal hash and check if the same actuator exists in the freeze config
         #mark hash elements as overwritten
        foreach my $elmName  (sort(keys(%hashAtsSensorCfg)))
        {
			if(defined($hashAtsFrzSensorCfg{$elmName}))
			{
				# To make equal no of tags when specific timer is configured
				if(defined ($hashAtsFrzSensorCfg{$elmName}->{ATS_FREEZE_SPC_TMR}->{content}))
				{
					if($hashAtsFrzSensorCfg{$elmName}->{ATS_FREEZE_SPC_TMR}->{content} eq "ENABLE")		#Timer enabled in Freeze configuration
					{
						MakTagsEql($hashAtsFrzSensorCfg{$elmName}, $hashAtsSensorCfg{$elmName});
					}
				}
				# Sensor is in both configuration, copy the freeze configuration to the original one
				CopyHash($hashAtsFrzSensorCfg{$elmName}, $hashAtsSensorCfg{$elmName});
			}
        }
    }


    foreach $name (@hashAtsSensorCfg)
    {

        #---   A T S _ S E N S _ V A L   -------------

        #read out all necessary values from *ats_conf.xml

        if(!defined($name->{ATS_SENSOR_ELEMENT_NAME}->{content}) || $name->{ATS_SENSOR_ELEMENT_NAME}->{content} eq "")
        {
            conf_process::Exit("Element Name not existing" . $name->{FileRef});
        }

        #remove whitespaces in front of and after the text
        $name->{ATS_SENSOR_ELEMENT_NAME}->{content} =~ s/\s*(\w+)\s*/$1/g;

        $ats_sensor_element_name = $name->{ATS_SENSOR_ELEMENT_NAME}->{content};

        unless(exists $valid_ats_sensor_element_name_ptr->{$ats_sensor_element_name})
        {
            my $v_vt_tmp;

            $v_vt_hash = {};

            #delete array for this cycle
            $ats_sensor_warning = ();

            if(length($ats_sensor_element_name) >= 28)
            {
                push @{$ats_warning}, "Number of character greater than 28!";
            }

            #check if lower limit is lower as upper limit otherwise swap the limits.
            if(exists ($name->{ATS_LOWER_LIMIT}->{V}))
            {
                if($name->{ATS_UPPER_LIMIT}->{V}->{content} < $name->{ATS_LOWER_LIMIT}->{V}->{content})
                {
                    $tmp = $name->{ATS_LOWER_LIMIT}->{V}->{content};
                    $name->{ATS_LOWER_LIMIT}->{V}->{content} = $name->{ATS_UPPER_LIMIT}->{V}->{content};
                    $name->{ATS_UPPER_LIMIT}->{V}->{content} = $tmp;
                    push @{$ats_warning}, "Limits were mixed up. Limits are corrected by the script!";
                }
            }
            elsif(exists ($name->{ATS_LOWER_LIMIT}->{VT}))
            {
                if($name->{ATS_UPPER_LIMIT}->{VT}->{content} < $name->{ATS_LOWER_LIMIT}->{VT}->{content})
                {
                    $tmp = $name->{ATS_LOWER_LIMIT}->{VT}->{content};
                    $name->{ATS_LOWER_LIMIT}->{VT}->{content} = $name->{ATS_UPPER_LIMIT}->{VT}->{content};
                    $name->{ATS_UPPER_LIMIT}->{VT}->{content} = $tmp;
                    push @{$ats_warning}, "Limits were mixed up. Limits are corrected by the script!";
                }
            }
            else
            {
                ;
            }

            foreach $loop (@ats_v_vt_sensor_array)
            {
                if(exists($name->{$loop}))
                {
                    ($v_vt_tmp, $v_vt_hash->{$loop}) = Get_Value_of_sensor_tags($name,$loop,$ats_sensor_warning);

                    if($v_vt_tmp eq "VT")
                    {
                        $ats_no_VT_found_RCC_s = "VT_FOUND";
                    }
                    unless(defined($v_vt_hash->{type}))
                    {
                        $v_vt_hash->{type} = $v_vt_tmp;
                    }
                    else
                    {
                        if($v_vt_hash->{type} ne $v_vt_tmp)
                        {
                            #save type
                            $v_vt_hash->{type} = "V_VT_MIXED";
                            conf_process::Log("\n# ATS " . $ats_sensor_element_name . ": V and VT are mixed.");
                        }
                        else
                        {
                            #save type
                            $v_vt_hash->{type} = $v_vt_tmp;
                        }
                    }

                    #write warnings to warninghash
                    if(($#{$ats_sensor_warning})>-1)
                    {
                        $warning_ats_sensor_element_name->{$ats_sensor_element_name} = {
                                                                            Reason  =>  [],
                                                                         };
                        foreach $tmp (@{$ats_sensor_warning})
                        {
                            push (@{$warning_ats_sensor_element_name->{$ats_sensor_element_name}->{Reason}}, $tmp);
                        }
                    }

                }
                else
                {
                   #set defaul values
                   $v_vt_hash->{$loop} = $defaultHash->{$loop};
                }
            }

            #Save pointer of hash form aktual sensor
            $valid_ats_sensor_element_name_ptr->{$ats_sensor_element_name} = $v_vt_hash;

            #--- Check if DESC is defined ---
            if(defined($name->{DESC}->{content}))
            {
                #Description of sensor test for export file
                $valid_ats_sensor_element_name_ptr->{$ats_sensor_element_name}->{ATS_DESC} = $name->{DESC}->{content};
            }
            else
            {
                #default description
                $valid_ats_sensor_element_name_ptr->{$ats_sensor_element_name}->{ATS_DESC} = "No description available";
            }


			#--- Check if Module name  is defined ---
           	if($name->{Module}=~//)
           {
               #Name of the module in which the element is defined
              $valid_ats_sensor_element_name_ptr->{$ats_sensor_element_name}->{Module} = $name->{Module};
           }
           else
           {
               # if module name not defined
               $valid_ats_sensor_element_name_ptr->{$ats_sensor_element_name}->{Module} = "The Module name ( <SW FEATURE REF> tag ) is empty in the configured file";
           }


		      #--- Check if FileRef of sensor is defined ---
           if(defined($name->{FileRef}))
           {
               #file ref of actuator element
               $valid_ats_sensor_element_name_ptr->{$ats_sensor_element_name}->{FileRef} = $name->{FileRef};
           }

		    if($platform eq "PCP")
	        {
                #--- Check if FileRef of sensor freeze configuration is defined ---
                if(defined($name->{FileRef_Freeze}))
               {
                   #freeze configuration file available
                   $valid_ats_sensor_element_name_ptr->{$ats_sensor_element_name}->{Freeze_available} = "YES";

				   if($name->{Module_Freeze}=~//)
				   {
				   	$valid_ats_sensor_element_name_ptr->{$ats_sensor_element_name}->{Module_Freeze} = $name->{Module_Freeze};
                   }
				   else
				   {
				  	 $valid_ats_sensor_element_name_ptr->{$ats_sensor_element_name}->{Module_Freeze} ="The Module name ( <SW FEATURE REF> tag ) is empty in the configured file";
				   }

				   $valid_ats_sensor_element_name_ptr->{$ats_sensor_element_name}->{FileRef_Freeze} = $name->{FileRef_Freeze};
               }
               else
               {
                   #no freeze configuration file available
                   $valid_ats_sensor_element_name_ptr->{$ats_sensor_element_name}->{Freeze_available} = "NO";
				   $valid_ats_sensor_element_name_ptr->{$ats_sensor_element_name}->{Module_Freeze} = "---";
                   $valid_ats_sensor_element_name_ptr->{$ats_sensor_element_name}->{FileRef_Freeze} = "---";
               }
			}
        }
        else
        {
            $invalid_ats_sensor_element_name->{$ats_sensor_element_name}->{ATS_SENSOR_ELEMENT_NAME} = "ATS name is multiple configured";
            push (@{$invalid_ats_sensor_element_name->{$ats_sensor_element_name}->{Reason}}, "Sensor is multiple configured");
            conf_process::Log("\n# ATS " . $ats_sensor_element_name . " is multiple configured.");
        }


        #---   A T S _ C A L L B A C K _ F U N C   -------------

        if(defined($name->{ATS_CALLBACK_FUNC}->{content}))
        {
            #remove whitespaces in front of and after the text
            $name->{ATS_CALLBACK_FUNC}->{content} =~ s/\s*(\w+)\s*/$1/g;
            #$ats_callback_func = $name->{ATS_CALLBACK_FUNC}->{content};
            #push (@ats_callback_func_array, $ats_callback_func);
            $valid_ats_sensor_element_name_ptr->{$ats_sensor_element_name}->{ATS_CALLBACK_FUNC} = $name->{ATS_CALLBACK_FUNC}->{content};
        }
		else
        {
            #push (@ats_callback_func_array, "NULL");
            $valid_ats_sensor_element_name_ptr->{$ats_sensor_element_name}->{ATS_CALLBACK_FUNC} = "NULL";
        }

		# if an global callback function for remote control is defined then use it instead of NULL

		if(defined($hashAtsCfg_s))    #if global configurations are defined
		{
			if(defined($hashAtsCfg_s->{ATS_RCC_CALLBACK}->{content}))   # tag is having some content
			{
				if($platform eq "CVP")  #cvp projects
				{
					if($hashAtsCfg_s->{ATS_RCC_ENABLED}->{content} eq "TRUE")  #RCC enabled
					{
						if($hashAtsCfg_s->{ATS_RCC_CALLBACK}->{content} ne "")
						{
							if($valid_ats_sensor_element_name_ptr->{$ats_sensor_element_name}->{ATS_CALLBACK_FUNC} eq "NULL")
							{
								my $ATS_conv_tmp_s = $hashAtsCfg_s->{ATS_RCC_CALLBACK}->{content};
								#remove whitespaces in front of and after the text
								$ATS_conv_tmp_s =~ s/\s*(\w+)\s*/$1/g;
								$valid_ats_sensor_element_name_ptr->{$ats_sensor_element_name}->{ATS_CALLBACK_FUNC} = $ATS_conv_tmp_s;
							}
							else
							{
								# element specific callback function is already configured #
							}
						}
						else   #cvp rcc enabled and left empty
						{
							conf_process::Exit("ATS_RCC_CALLBACK is left empty. Check ATS global configuration in ats_std_confdata.xml");
						}
					}
					else   #cvp without RCC
					{
						conf_process::Exit("ATS_RCC_CALLBACK is not supported if RCC is disabled. Check ATS global configuration in ats_std_confdata.xml");
					}
				}
				else  #pcp projects
				{
					conf_process::Exit("ATS_RCC_CALLBACK can be configured only in CVP Projects. Check ATS global configuration in ats_std_confdata.xml");
				}
			}
			else
			{
				#if the tag is not configured at all do nothing
			}
		}
		else
		{
			#do nothing global configuration missing
		}

        #--- Check if ATS_SPC_TMR is defined ---
		if(exists($name->{ATS_SPC_TMR}->{content}))
		{
            if(uc($name->{ATS_SPC_TMR}->{content}) eq "ENABLE")
            {
			    #specific timer for the sensor test
                $valid_ats_sensor_element_name_ptr->{$ats_sensor_element_name}->{ATS_SPC_TMR} = $name->{ATS_SPC_TMR}->{content};
			    $SpcTmrEleCount++;
				push(@ats_spctmr_array,$name);                                          #get all ATS elements with specific timer
				if(exists($name->{ATS_SPCTMR_THD_TIME}->{VT}))
			    {
					if($name->{ATS_SPCTMR_THD_TIME}->{VT}->{content} eq "")
					{
						conf_process::Exit("Sensor Element has configured Specific timer but threshold value is not given" . $name->{FileRef});
					}
			    }
				elsif(exists($name->{ATS_SPCTMR_THD_TIME}->{V}))
			    {
					if($name->{ATS_SPCTMR_THD_TIME}->{V}->{content} eq "")
					{
						conf_process::Exit("Sensor Element has configured Specific timer but threshold value is not given" . $name->{FileRef});
					}
			    }
				else
				{
				    conf_process::Exit("Sensor Element has configured Specific timer but threshold value is not given" . $name->{FileRef});
				}
			    if(defined($name->{ATS_SPCTMR_TMRBEHVR}->{content}))
			    {
			            if(($name->{ATS_SPCTMR_TMRBEHVR}->{content} eq "0")||($name->{ATS_SPCTMR_TMRBEHVR}->{content} eq "1"))
						{
    			            #timer behaviour of specific timer for the sensor test
                            $valid_ats_sensor_element_name_ptr->{$ats_sensor_element_name}->{ATS_SPCTMR_TMRBEHVR} = $name->{ATS_SPCTMR_TMRBEHVR}->{content};
						}
						else
						{
						    conf_process::Exit("Sensor Element has given an invalid Timer Behaviour value" . $name->{FileRef});
						}
			    }
			    else
			    {
			        #default value for ATS_SPCTMR_TMRBEHVR
                    $valid_ats_sensor_element_name_ptr->{$ats_sensor_element_name}->{ATS_SPCTMR_TMRBEHVR} = "0";
			    }
				if(defined ($name->{ATS_SPCTMR_HEALING}->{content}))
				{
					if(uc($name->{ATS_SPCTMR_HEALING}->{content}) eq "ENABLE")
					{
						#Healing of specific timer for the Sensor test
						$valid_ats_sensor_element_name_ptr->{$ats_sensor_element_name}->{ATS_SPCTMR_HEALING} = $name->{ATS_SPCTMR_HEALING}->{content};
						if(exists($name->{ATS_SPCTMR_HEALING_TIME}->{VT}))
						{
							if($name->{ATS_SPCTMR_HEALING_TIME}->{VT}->{content} ne "")
							{
								#threshold value of specific timer for the Sensor test
								$valid_ats_sensor_element_name_ptr->{$ats_sensor_element_name}->{ATS_SPCTMR_HEALING_TIME} = $name->{ATS_SPCTMR_HEALING_TIME}->{VT}->{content};
							}
							else
							{
								conf_process::Exit("Sensor Element has configured Specific timer Healing but Healing time value is not given" . $name->{FileRef});
							}
						}
						elsif(exists($name->{ATS_SPCTMR_HEALING_TIME}->{V}))
						{
							if($name->{ATS_SPCTMR_HEALING_TIME}->{V}->{content} ne "")
							{
								#threshold value of specific timer for the Sensor test
								$valid_ats_sensor_element_name_ptr->{$ats_sensor_element_name}->{ATS_SPCTMR_HEALING_TIME} = $name->{ATS_SPCTMR_HEALING_TIME}->{V}->{content};
							}
							else
							{
								conf_process::Exit("Sensor Element has configured Specific timer Healing but Healing time value is not given" . $name->{FileRef});
							}
						}
						else
						{
							conf_process::Exit("Sensor Element has configured Specific timer Healing but Healing time value is not given" . $name->{FileRef});
						}
					}
					else
					{
					   #default value for ATS_SPCTMR_HEALING
					   $valid_ats_sensor_element_name_ptr->{$ats_sensor_element_name}->{ATS_SPCTMR_HEALING} = "DISABLE";
					}
				}
				else
				{
			       #default value for ATS_SPCTMR_HEALING
                   $valid_ats_sensor_element_name_ptr->{$ats_sensor_element_name}->{ATS_SPCTMR_HEALING} = "DISABLE";
			    }
            }
            else
            {
               #default value for ATS_SPC_TMR
               $valid_ats_sensor_element_name_ptr->{$ats_sensor_element_name}->{ATS_SPC_TMR} = "DISABLE";
            }
		}
		else
		{
			#default value for ATS_SPC_TMR
			$valid_ats_sensor_element_name_ptr->{$ats_sensor_element_name}->{ATS_SPC_TMR} = "DISABLE";
		}

		#----Behavioiur on Communication broken---------------
		if(defined($name->{ATS_TSTCOMBRKN}))
        {
			$valid_ats_sensor_element_name_ptr->{$ats_sensor_element_name}->{ATS_TSTCOMBRKN} = $name->{ATS_TSTCOMBRKN}->{content};

		}
		else
		{
			# Default value if not configured
			# Non - Torque increasing intervention
			# Stop the intervention on communication break between the tester and ECU
			$valid_ats_sensor_element_name_ptr->{$ats_sensor_element_name}->{ATS_TSTCOMBRKN} = '1';

		}



        #--- Check if ATS_COMPU_METHOD is defined ---
        if(defined($name->{ATS_COMPU_METHOD}->{content}))
        {
            #compu method of actuator test
            $valid_ats_sensor_element_name_ptr->{$ats_sensor_element_name}->{ATS_COMPU_METHOD} = $name->{ATS_COMPU_METHOD}->{content};
        }
        else
        {
            #default value for ATS_COMPU_METHOD
            $valid_ats_sensor_element_name_ptr->{$ats_sensor_element_name}->{ATS_COMPU_METHOD} = "OneToOne";
        }

        #replace computation method if availabe
        $valid_ats_sensor_element_name_ptr->{$ats_sensor_element_name}->{ATS_COMPU_METHOD} = Replace_Compu_Name($ats_sensor_element_name, $valid_ats_sensor_element_name_ptr->{$ats_sensor_element_name});

       #--- Check if FileRef is defined ---
       if(defined($name->{FileRef}))
       {
           #position of actuator test
           $valid_ats_sensor_element_name_ptr->{$ats_sensor_element_name}->{FileRef} = $name->{FileRef};
       }



    }# end foreach loop
if($platform eq "PCP")
	{


#call the subroutine to check if only sd is configured or there is a freeze configuration available
CheckSdFreezeConfig(\@hashAtsSensorCfg,$valid_ats_sensor_element_name_ptr);
	}
    #delete wrong configured ATS names
    foreach $loop (keys %{$invalid_ats_element_name})
    {
        delete $valid_ats_element_name_ptr->{$loop};
    }

    #count number of actuators with configured system const
    foreach $loop (sort keys %{$valid_ats_element_name_ptr})
    {
        if($valid_ats_element_name_ptr->{$loop}->{ATS_SYS_CONST_GEN} eq "TRUE")
        {
            $ats_num_sysconst_s++;
        }
    }


    #delete wrong configured ATS Sensor names
    foreach $loop (keys %{$invalid_ats_sensor_element_name})
    {
        delete $valid_ats_sensor_element_name_ptr->{$loop};
    }

    $ats_numOfElements_s = keys %{$valid_ats_element_name_ptr};

    $ats_numOfElements_s += keys %{$valid_ats_sensor_element_name_ptr};

    $ats_numOfElementsPlusOne_s = $ats_numOfElements_s+1;

#-------------   A T S   c o n f i g   e l e m e n t s   -------------------------------------------


if (defined ($hashAtsCfg_s))
{
    foreach $ats_config_elements (@ats_config_a)
    {
        my $ats_tmp_s;

        if(exists $hashAtsCfg_s->{$ats_config_elements}->{V})
        {
            $ats_tmp_s = "V";
        }
        elsif(exists $hashAtsCfg_s->{$ats_config_elements}->{VT})
        {
            $ats_tmp_s = "VT";
        }
        else
        {
            ;
        }

        unless(defined($ats_config_h{type}))
        {
            $ats_config_h{type} = $ats_tmp_s;
        }

        if($ats_config_h{type} ne $ats_tmp_s)
        {
            $ats_tmp_s = "V_VT_MIXED";
        }

        $ats_config_h{$ats_config_elements} = $hashAtsCfg_s->{$ats_config_elements}->{$ats_tmp_s}->{content}

    }# end foreach loop
}
else
{
    $ats_config_h{type} = "VT";
    $ats_config_h{"ATS_TIMER_BEHAVIOUR"} = 0;
    $ats_config_h{"ATS_MAX_INTERVENTION_TIME"} = 30 ;
    $ats_config_h{"ATS_HEALING_TIME"} = 0;
    $ats_config_h{"ATS_MAX_VEHICLE_SPEED"} = 3;
    $ats_config_h{"ATS_MAX_ENGINE_SPEED"} = 1600;
    $ats_config_h{"ATS_STANDBY_DISABLED"} = 1;
}

    #--- Check if ATS_RCC_ENABLED is defined ---
    if(defined($hashAtsCfg_s->{ATS_RCC_ENABLED}->{content}))
    {
        my $ATS_conv_tmp_s =  $hashAtsCfg_s->{ATS_RCC_ENABLED}->{content};

        #remove whitespaces
        $ATS_conv_tmp_s =~ s/\s//g;

        #convert to uppercase
        $ATS_conv_tmp_s = uc($ATS_conv_tmp_s);

        if($ATS_conv_tmp_s eq "TRUE")
        {
            $ats_config_h{ATS_RCC_ENABLED} = "TRUE";
        }
        elsif($ATS_conv_tmp_s eq "FALSE")
        {
            $ats_config_h{ATS_RCC_ENABLED} = "FALSE";
        }
        else
        {
            $ats_config_h{ATS_RCC_ENABLED} = "FALSE";
        }
    }
    else
    {
        $ats_config_h{ATS_RCC_ENABLED} = "FALSE";
    }

    if($ats_config_h{ATS_RCC_ENABLED} eq "TRUE")
    {
        $ats_rcc_enable_s = "TRUE";
		if($platform eq "CVP")
		{
		    conf_process::Push( WhoAmI(), ["OS", "OS_PROCESS_REQUIRE"], [{content => "ATS_RCC_Proc_Ini"}]);
            conf_process::Log(WhoAmI() . " has pushed OS_REQUIRE to OS\n");
		}
        conf_process::Push( WhoAmI(), ["OS", "OS_PROCESS_REQUIRE"], [{content => "ATS_RCC_Proc"}]);
        conf_process::Log(WhoAmI() . " has pushed OS_REQUIRE to OS\n");
    }
    else
    {
        $ats_rcc_enable_s = "FALSE";
    }

#-------------   generate h-files and c-files   ----------------------------------------------------

$Ats_Switch_Case.= <<"ATS_SWITCH_CASE_0";

const ATS_CfgDataSINT16TimerHeal_s  * ATS_GetConfigByID(uint8 numId)
{
    const ATS_CfgDataSINT16TimerHeal_s  *RetPtr = NULL;

    switch (numId)
    {
ATS_SWITCH_CASE_0



# first loop for sensors values with specific timer without healing
#==================================================================

	$borderSensorNoHeal = $number;    #border where sensors without healing starts

    foreach $loop (sort keys %{$valid_ats_sensor_element_name_ptr})
    {
    	if(exists($valid_ats_sensor_element_name_ptr->{$loop}->{ATS_SPCTMR_HEALING}))
    	{
	    if(uc($valid_ats_sensor_element_name_ptr->{$loop}->{ATS_SPCTMR_HEALING} eq "DISABLE")||($valid_ats_sensor_element_name_ptr->{$loop}->{ATS_SPCTMR_HEALING} eq ""))
		{
			my $tmp_loop = Convert_Name($loop,$platform);
        	my $tmp_rcc_loop = Convert_RCC_Name($loop,$platform);

			if($platform eq "CVP")
       		 {
            	# store the renamed paraeter in the hash
            	$valid_ats_sensor_element_name_ptr->{$loop}->{ATS_ATS_PARAMETERNAME} = $tmp_loop;
           		$valid_ats_sensor_element_name_ptr->{$loop}->{ATS_RCC_PARAMETERNAME} = $tmp_rcc_loop;
			}

			$ats_S16_SpcNoHeal_s="TRUE";

			$valid_ats_sensor_element_name_ptr->{$loop}->{ATS_NUMBER} = $number;

			$number_hex = Dez2Hex($number);

			$valid_ats_sensor_element_name_ptr->{$loop}->{ATS_NUMBER_HEX} = $number_hex;

			$Ats_Definitions .= "const uint8 " . $loop . " = $number;\n";

			$Ats_H_Extern_Declarations .= "extern const uint8 " . $loop . ";\n";

			$Ats_Switch_Case.= " " x 8 . "case " . $number . ":\n" .
										  " " x 8 . "{\n" .
										  " " x 12 . "RetPtr = (ATS_CfgDataSINT16TimerHeal_s*)(uint32)&" . $tmp_loop . ";\n" .
										  " " x 8 . "}\n" .
										  " " x 8 . "break;\n";
			$number++;
			if(($valid_ats_sensor_element_name_ptr->{$loop}->{type}) eq "V")
			{
				$Ats_H_Extern_Declarations_tmp .= "extern const ATS_CfgDataSINT16TimerNoHeal_s " . $tmp_loop . ";\n";

				$Ats_not_pavast.="/* ----- " . $tmp_loop . " ----- */" . "\n".
				"const ATS_CfgDataSINT16TimerNoHeal_s " . $tmp_loop . " = \n{\n".
				" " x 4 . $valid_ats_sensor_element_name_ptr->{$loop}->{ATS_LIMIT_TYPE_MASK} . ",\n".
				" " x 4 . $valid_ats_sensor_element_name_ptr->{$loop}->{ATS_CONV_NORM} . ",\n".
				" " x 4 . $valid_ats_sensor_element_name_ptr->{$loop}->{ATS_LOWER_LIMIT} . ",\n".
				" " x 4 . $valid_ats_sensor_element_name_ptr->{$loop}->{ATS_UPPER_LIMIT} . ",\n".
				" " x 4 . $valid_ats_sensor_element_name_ptr->{$loop}->{ATS_CONV_FACTOR} . ",\n".
				" " x 4 . $valid_ats_sensor_element_name_ptr->{$loop}->{ATS_CONV_OFFSET} . ",\n".
				" " x 4 . $valid_ats_sensor_element_name_ptr->{$loop}->{ATS_STANDBY_DEFAULT_VALUE} . ",\n".
				" " x 4 . $valid_ats_sensor_element_name_ptr->{$loop}->{ATS_SPCTMR_THD_TIME} . ",\n".
				" " x 4 . $valid_ats_sensor_element_name_ptr->{$loop}->{ATS_SPCTMR_TMRBEHVR} . ",\n"."};\n\n";

				if(($platform eq "CVP")&&($ats_rcc_enable_s eq "TRUE"))
            	{
			    #do not generate RCC structures when RCC is disabled

	                $Ats_H_Extern_Declarations_tmp .= "extern const ATS_RCCData_s " . $tmp_rcc_loop . ";\n";

	                $Ats_not_pavast.="/* ----- " . $tmp_rcc_loop . " ----- */" . "\n".
	                "const ATS_RCCData_s " . $tmp_rcc_loop . " = \n{\n".
	                " " x 4 . "0,\n".
	                " " x 4 . "0,\n"."};\n\n";

				}
			}
        }
       }
    }



	# second loop for sint16 actuators without healing
    #==================================================

	$borderSint16SpcTmrNoHeal = $number;    #border where SINT16 actuators without healing starts

    foreach $loop (sort keys %{$valid_ats_element_name_ptr})
    {
		#additional check for standby default value outside limits assign lower limit as default value
		if(($valid_ats_element_name_ptr->{$loop}->{ATS_STANDBY_DEFAULT_VALUE} > $valid_ats_element_name_ptr->{$loop}->{ATS_UPPER_LIMIT})||
		    ($valid_ats_element_name_ptr->{$loop}->{ATS_STANDBY_DEFAULT_VALUE} < $valid_ats_element_name_ptr->{$loop}->{ATS_LOWER_LIMIT}))
		{
			$valid_ats_element_name_ptr->{$loop}->{ATS_STANDBY_DEFAULT_VALUE} = $valid_ats_element_name_ptr->{$loop}->{ATS_LOWER_LIMIT};
			push (@{$warning_ats_element_name->{$loop}->{Reason}}, "Default value outside the limits. Default value set to the lower limit by the script!");
		}

        if(exists($valid_ats_element_name_ptr->{$loop}->{ATS_SPCTMR_HEALING})&&(uc($valid_ats_element_name_ptr->{$loop}->{ATS_DATA_TYPE}) eq "SINT16"))
    	{
	    if(uc($valid_ats_element_name_ptr->{$loop}->{ATS_SPCTMR_HEALING} eq "DISABLE")||($valid_ats_element_name_ptr->{$loop}->{ATS_SPCTMR_HEALING} eq ""))
		{
           	my $tmp_loop = Convert_Name($loop,$platform);
        	my $tmp_rcc_loop = Convert_RCC_Name($loop,$platform);

			if($platform eq "CVP")
       		 {
            	# store the renamed paraeter in the hash
          	 	 $valid_ats_element_name_ptr->{$loop}->{ATS_ATS_PARAMETERNAME} = $tmp_loop;
          	 	 $valid_ats_element_name_ptr->{$loop}->{ATS_RCC_PARAMETERNAME} = $tmp_rcc_loop;
			}
				$ats_S16_SpcNoHeal_s="TRUE";

			$valid_ats_element_name_ptr->{$loop}->{ATS_NUMBER} = $number;

			$number_hex = Dez2Hex($number);

			$valid_ats_element_name_ptr->{$loop}->{ATS_NUMBER_HEX} = $number_hex;

			$Ats_Definitions .= "const uint8 " . $loop . " = $number;\n";

            $Ats_H_Extern_Declarations .= "extern const uint8 " . $loop . ";\n";

			$Ats_Switch_Case.= " " x 8 . "case " . $number . ":\n" .
										  " " x 8 . "{\n" .
										  " " x 12 . "RetPtr = (ATS_CfgDataSINT16TimerHeal_s*)(uint32)&" . $tmp_loop . ";\n" .
										  " " x 8 . "}\n" .
										  " " x 8 . "break;\n";
			$number++;

            if(($valid_ats_element_name_ptr->{$loop}->{type}) eq "V")
            {
                if($valid_ats_element_name_ptr->{$loop}->{ATS_SYS_CONST_GEN} eq "FALSE")
                {
                    $Ats_H_Extern_Declarations_tmp .= "extern const ATS_CfgDataSINT16TimerNoHeal_s " . $tmp_loop . ";\n";

                    $Ats_not_pavast.="/* ----- " . $tmp_loop . " ----- */" . "\n".
                    "const ATS_CfgDataSINT16TimerNoHeal_s " . $tmp_loop . " = \n{\n".
					" " x 4 . $valid_ats_element_name_ptr->{$loop}->{ATS_LIMIT_TYPE_MASK} . ",\n".
					" " x 4 . $valid_ats_element_name_ptr->{$loop}->{ATS_CONV_NORM} . ",\n".
					" " x 4 . $valid_ats_element_name_ptr->{$loop}->{ATS_LOWER_LIMIT} . ",\n".
					" " x 4 . $valid_ats_element_name_ptr->{$loop}->{ATS_UPPER_LIMIT} . ",\n".
					" " x 4 . $valid_ats_element_name_ptr->{$loop}->{ATS_CONV_FACTOR} . ",\n".
					" " x 4 . $valid_ats_element_name_ptr->{$loop}->{ATS_CONV_OFFSET} . ",\n".
					" " x 4 . $valid_ats_element_name_ptr->{$loop}->{ATS_STANDBY_DEFAULT_VALUE} . ",\n".
					" " x 4 . $valid_ats_element_name_ptr->{$loop}->{ATS_SPCTMR_THD_TIME} . ",\n".
					" " x 4 . $valid_ats_element_name_ptr->{$loop}->{ATS_SPCTMR_TMRBEHVR} . ",\n"."};\n\n";
                }
                else
                {
                    $Ats_not_pavast.="/* ----- " . $tmp_loop . " ----- */" . "\n".
                    "ATS_CfgDataSINT16TimerNoHeal_s " . $tmp_loop . " = \n{\n".
                    " " x 4 . $loop. "_LimTypeMsk" . ",\n".
                    " " x 4 . $loop. "_CnvNorm" . ",\n".
                    " " x 4 . $loop. "_LowLim" . ",\n".
                    " " x 4 . $loop. "_UpLim" . ",\n".
                    " " x 4 . $loop. "_CnvFac" . ",\n".
                    " " x 4 . $loop. "_CnvOfs" . ",\n".
                    " " x 4 . $loop. "_StByDflt" . ",\n".
					" " x 4 . $loop. "_SpcThdTme" . ",\n".
					" " x 4 . $loop. "_SpcTmrBehvr" . ",\n"."};\n\n";

                    $Ats_H_Extern_sysconst_Declarations.="extern ATS_CfgDataSINT16TimerNoHeal_s " . $tmp_loop .";" . "\n";
                }

				if(($platform eq "CVP")&&($ats_rcc_enable_s eq "TRUE"))
            	{
			   		 #do not generate RCC structures when RCC is disabled

	                $Ats_H_Extern_Declarations_tmp .= "extern const ATS_RCCData_s " . $tmp_rcc_loop . ";\n";

	                $Ats_not_pavast.="/* ----- " . $tmp_rcc_loop . " ----- */" . "\n".
	                "const ATS_RCCData_s " . $tmp_rcc_loop . " = \n{\n".
	                " " x 4 . "0,\n".
	                " " x 4 . "0,\n"."};\n\n";

				}
            }
        }
    	}
    }


	$borderUint16SpcTmrNoHeal = $number;    #border where UINT16 actuators without healing starts

	# third loop for uint16 actuators without healing
    #=================================================

	foreach $loop (sort keys %{$valid_ats_element_name_ptr})
    {
		if(exists($valid_ats_element_name_ptr->{$loop}->{ATS_SPCTMR_HEALING})&&(uc($valid_ats_element_name_ptr->{$loop}->{ATS_DATA_TYPE}) eq "UINT16"))
    	{
			if(uc($valid_ats_element_name_ptr->{$loop}->{ATS_SPCTMR_HEALING} eq "DISABLE")||($valid_ats_element_name_ptr->{$loop}->{ATS_SPCTMR_HEALING} eq ""))
			{

				my $tmp_loop = Convert_Name($loop,$platform);
        		my $tmp_rcc_loop = Convert_RCC_Name($loop,$platform);

				if($platform eq "CVP")
       			 {
            		# store the renamed paraeter in the hash
            		$valid_ats_element_name_ptr->{$loop}->{ATS_ATS_PARAMETERNAME} = $tmp_loop;
            		$valid_ats_element_name_ptr->{$loop}->{ATS_RCC_PARAMETERNAME} = $tmp_rcc_loop;
				 }

				$ats_U16_SpcNoHeal_s="TRUE";

				$ats_U16_s = "TRUE";

				$valid_ats_element_name_ptr->{$loop}->{ATS_NUMBER} = $number;

				$number_hex = Dez2Hex($number);

				$valid_ats_element_name_ptr->{$loop}->{ATS_NUMBER_HEX} = $number_hex;

				$Ats_Definitions .= "const uint8 " . $loop . " = $number;\n";

				$Ats_H_Extern_Declarations .= "extern const uint8 " . $loop . ";\n";

				$Ats_Switch_Case.= " " x 8 . "case " . $number . ":\n" .
											" " x 8 . "{\n" .
											" " x 12 . "/*  MISRA RULE 45 VIOLATION: */\n" .
											" " x 12 . "RetPtr = (ATS_CfgDataSINT16TimerHeal_s*)(uint32)&" . $tmp_loop . ";\n" .
											" " x 8 . "}\n" .
											" " x 8 . "break;\n";
				$number++;

				if(($valid_ats_element_name_ptr->{$loop}->{type}) eq "V")
				{
					if($valid_ats_element_name_ptr->{$loop}->{ATS_SYS_CONST_GEN} eq "FALSE")
					{
						$Ats_H_Extern_Declarations_tmp .= "extern const ATS_CfgDataUINT16TimerNoHeal_s " . $tmp_loop . ";\n";

						$Ats_not_pavast .= "const ATS_CfgDataUINT16TimerNoHeal_s " . $tmp_loop . " = \n{\n".
						" " x 4 . $valid_ats_element_name_ptr->{$loop}->{ATS_LIMIT_TYPE_MASK} . ",\n".
						" " x 4 . $valid_ats_element_name_ptr->{$loop}->{ATS_CONV_NORM} . ",\n".
						" " x 4 . $valid_ats_element_name_ptr->{$loop}->{ATS_LOWER_LIMIT} . ",\n".
						" " x 4 . $valid_ats_element_name_ptr->{$loop}->{ATS_UPPER_LIMIT} . ",\n".
						" " x 4 . $valid_ats_element_name_ptr->{$loop}->{ATS_CONV_FACTOR} . ",\n".
						" " x 4 . $valid_ats_element_name_ptr->{$loop}->{ATS_CONV_OFFSET} . ",\n".
						" " x 4 . $valid_ats_element_name_ptr->{$loop}->{ATS_STANDBY_DEFAULT_VALUE} . ",\n".
						" " x 4 . $valid_ats_element_name_ptr->{$loop}->{ATS_SPCTMR_THD_TIME} . ",\n".
						" " x 4 . $valid_ats_element_name_ptr->{$loop}->{ATS_SPCTMR_TMRBEHVR} . ",\n"."};\n\n";
					}
					else
					{
						$Ats_not_pavast.="/* ----- " . $tmp_loop . " ----- */" . "\n".
						"ATS_CfgDataSINT16TimerNoHeal_s " . $tmp_loop . " = \n{\n".
						" " x 4 . $loop. "_LimTypeMsk" . ",\n".
						" " x 4 . $loop. "_CnvNorm" . ",\n".
						" " x 4 . $loop. "_LowLim" . ",\n".
						" " x 4 . $loop. "_UpLim" . ",\n".
						" " x 4 . $loop. "_CnvFac" . ",\n".
						" " x 4 . $loop. "_CnvOfs" . ",\n".
						" " x 4 . $loop. "_StByDflt" . ",\n".
						" " x 4 . $loop. "_SpcThdTme" . ",\n".
						" " x 4 . $loop. "_SpcTmrBehvr" . ",\n"."};\n\n";

						$Ats_H_Extern_sysconst_Declarations.="extern ATS_CfgDataSINT16TimerNoHeal_s " . $tmp_loop .";" . "\n";

					}

				if(($platform eq "CVP")&&($ats_rcc_enable_s eq "TRUE"))
            		{
			    		#do not generate RCC structures when RCC is disabled

	            	    $Ats_H_Extern_Declarations_tmp .= "extern const ATS_RCCData_s " . $tmp_rcc_loop . ";\n";

	            	    $Ats_not_pavast.="/* ----- " . $tmp_rcc_loop . " ----- */" . "\n".
	            	    "const ATS_RCCData_s " . $tmp_rcc_loop . " = \n{\n".
	            	    " " x 4 . "0,\n".
	            	    " " x 4 . "0,\n"."};\n\n";

					}
				}
			}
    	}
    }

	$borderSensorHeal = $number;    #border where sensors with healing starts

	# fourth loop for sensors values with specific timer with healing
	#=================================================================
    foreach $loop (sort keys %{$valid_ats_sensor_element_name_ptr})
    {
       	if(uc($valid_ats_sensor_element_name_ptr->{$loop}->{ATS_SPCTMR_HEALING}) eq "ENABLE")
    	{
	    		my $tmp_loop = Convert_Name($loop,$platform);
        		my $tmp_rcc_loop = Convert_RCC_Name($loop,$platform);

				if($platform eq "CVP")
       			 {
           			 # store the renamed paraeter in the hash
          			 $valid_ats_sensor_element_name_ptr->{$loop}->{ATS_ATS_PARAMETERNAME} = $tmp_loop;
            		 $valid_ats_sensor_element_name_ptr->{$loop}->{ATS_RCC_PARAMETERNAME} = $tmp_rcc_loop;
				}

			$ats_S16_SpcHeal_s = "TRUE";

			$valid_ats_sensor_element_name_ptr->{$loop}->{ATS_NUMBER} = $number;

			$number_hex = Dez2Hex($number);

			$valid_ats_sensor_element_name_ptr->{$loop}->{ATS_NUMBER_HEX} = $number_hex;

			$Ats_Definitions .= "const uint8 " . $loop . " = $number;\n";

			$Ats_H_Extern_Declarations .= "extern const uint8 " . $loop . ";\n";

			$Ats_Switch_Case.= " " x 8 . "case " . $number . ":\n" .
										  " " x 8 . "{\n" .
										  " " x 12 . "RetPtr = &" . $tmp_loop . ";\n" .
										  " " x 8 . "}\n" .
										  " " x 8 . "break;\n";
			$number++;
			if(($valid_ats_sensor_element_name_ptr->{$loop}->{type}) eq "V")
			{
				$Ats_H_Extern_Declarations_tmp .= "extern const ATS_CfgDataSINT16TimerHeal_s " . $tmp_loop . ";\n";

				$Ats_not_pavast.="/* ----- " . $tmp_loop . " ----- */" . "\n".
				"const ATS_CfgDataSINT16TimerHeal_s " . $tmp_loop . " = \n{\n".
				" " x 4 . $valid_ats_sensor_element_name_ptr->{$loop}->{ATS_LIMIT_TYPE_MASK} . ",\n".
				" " x 4 . $valid_ats_sensor_element_name_ptr->{$loop}->{ATS_CONV_NORM} . ",\n".
				" " x 4 . $valid_ats_sensor_element_name_ptr->{$loop}->{ATS_LOWER_LIMIT} . ",\n".
				" " x 4 . $valid_ats_sensor_element_name_ptr->{$loop}->{ATS_UPPER_LIMIT} . ",\n".
				" " x 4 . $valid_ats_sensor_element_name_ptr->{$loop}->{ATS_CONV_FACTOR} . ",\n".
				" " x 4 . $valid_ats_sensor_element_name_ptr->{$loop}->{ATS_CONV_OFFSET} . ",\n".
				" " x 4 . $valid_ats_sensor_element_name_ptr->{$loop}->{ATS_STANDBY_DEFAULT_VALUE} . ",\n".
				" " x 4 . $valid_ats_sensor_element_name_ptr->{$loop}->{ATS_SPCTMR_THD_TIME} . ",\n".
				" " x 4 . $valid_ats_sensor_element_name_ptr->{$loop}->{ATS_SPCTMR_HEALING_TIME} . ",\n".
				" " x 4 . $valid_ats_sensor_element_name_ptr->{$loop}->{ATS_SPCTMR_TMRBEHVR} .",\n"."};\n\n";

				if(($platform eq "CVP")&&($ats_rcc_enable_s eq "TRUE"))
           		 {
			   		 #do not generate RCC structures when RCC is disabled

	                $Ats_H_Extern_Declarations_tmp .= "extern const ATS_RCCData_s " . $tmp_rcc_loop . ";\n";

	                $Ats_not_pavast.="/* ----- " . $tmp_rcc_loop . " ----- */" . "\n".
	                "const ATS_RCCData_s " . $tmp_rcc_loop . " = \n{\n".
	                " " x 4 . "0,\n".
	                " " x 4 . "0,\n"."};\n\n";

				}
			}
        }

    }

	$borderSint16SpcTmrHeal = $number;    #border where SINT16 actuators with healing starts

	# fifth loop for sint16 actuators with healing
    #===============================================

    foreach $loop (sort keys %{$valid_ats_element_name_ptr})
    {
    	if((uc($valid_ats_element_name_ptr->{$loop}->{ATS_DATA_TYPE}) eq "SINT16")&&(uc($valid_ats_element_name_ptr->{$loop}->{ATS_SPCTMR_HEALING}) eq "ENABLE"))
    	{
			my $tmp_loop = Convert_Name($loop,$platform);
           	my $tmp_rcc_loop = Convert_RCC_Name($loop,$platform);

			if($platform eq "CVP")
       		 {
            	# store the renamed paraeter in the hash
            	$valid_ats_element_name_ptr->{$loop}->{ATS_ATS_PARAMETERNAME} = $tmp_loop;
            	$valid_ats_element_name_ptr->{$loop}->{ATS_RCC_PARAMETERNAME} = $tmp_rcc_loop;
			}

			$ats_S16_SpcHeal_s = "TRUE";

			$valid_ats_element_name_ptr->{$loop}->{ATS_NUMBER} = $number;

			$number_hex = Dez2Hex($number);

			$valid_ats_element_name_ptr->{$loop}->{ATS_NUMBER_HEX} = $number_hex;

			$Ats_Definitions .= "const uint8 " . $loop . " = $number;\n";

            $Ats_H_Extern_Declarations .= "extern const uint8 " . $loop . ";\n";

			$Ats_Switch_Case.= " " x 8 . "case " . $number . ":\n" .
										  " " x 8 . "{\n" .
										  " " x 12 . "RetPtr = &" . $tmp_loop . ";\n" .
										  " " x 8 . "}\n" .
										  " " x 8 . "break;\n";
			$number++;

            if(($valid_ats_element_name_ptr->{$loop}->{type}) eq "V")
            {
                if($valid_ats_element_name_ptr->{$loop}->{ATS_SYS_CONST_GEN} eq "FALSE")
                {
                    $Ats_H_Extern_Declarations_tmp .= "extern const ATS_CfgDataSINT16TimerHeal_s " . $tmp_loop . ";\n";

                    $Ats_not_pavast.="/* ----- " . $tmp_loop . " ----- */" . "\n".
                    "const ATS_CfgDataSINT16TimerHeal_s " . $tmp_loop . " = \n{\n".
					" " x 4 . $valid_ats_element_name_ptr->{$loop}->{ATS_LIMIT_TYPE_MASK} . ",\n".
					" " x 4 . $valid_ats_element_name_ptr->{$loop}->{ATS_CONV_NORM} . ",\n".
					" " x 4 . $valid_ats_element_name_ptr->{$loop}->{ATS_LOWER_LIMIT} . ",\n".
					" " x 4 . $valid_ats_element_name_ptr->{$loop}->{ATS_UPPER_LIMIT} . ",\n".
					" " x 4 . $valid_ats_element_name_ptr->{$loop}->{ATS_CONV_FACTOR} . ",\n".
					" " x 4 . $valid_ats_element_name_ptr->{$loop}->{ATS_CONV_OFFSET} . ",\n".
					" " x 4 . $valid_ats_element_name_ptr->{$loop}->{ATS_STANDBY_DEFAULT_VALUE} . ",\n".
					" " x 4 . $valid_ats_element_name_ptr->{$loop}->{ATS_SPCTMR_THD_TIME} . ",\n".
					" " x 4 . $valid_ats_element_name_ptr->{$loop}->{ATS_SPCTMR_HEALING_TIME} . ",\n".
					" " x 4 . $valid_ats_element_name_ptr->{$loop}->{ATS_SPCTMR_TMRBEHVR} . ",\n"."};\n\n";
                }
                else
                {
                    $Ats_not_pavast.="/* ----- " . $tmp_loop . " ----- */" . "\n".
                    "ATS_CfgDataSINT16TimerHeal_s " . $tmp_loop . " = \n{\n".
                    " " x 4 . $loop. "_LimTypeMsk" . ",\n".
                    " " x 4 . $loop. "_CnvNorm" . ",\n".
                    " " x 4 . $loop. "_LowLim" . ",\n".
                    " " x 4 . $loop. "_UpLim" . ",\n".
                    " " x 4 . $loop. "_CnvFac" . ",\n".
                    " " x 4 . $loop. "_CnvOfs" . ",\n".
                    " " x 4 . $loop. "_StByDflt" . ",\n".
					" " x 4 . $loop. "_SpcThdTme" . ",\n".
					" " x 4 . $loop. "_SpcTmrBehvr" . ",\n".				# variables has been interchanged according to the structure order
					" " x 4 . $loop. "_SpcHealTme" . ",\n"."};\n\n";

                    $Ats_H_Extern_sysconst_Declarations.="extern ATS_CfgDataSINT16TimerHeal_s " . $tmp_loop .";" . "\n";
                }

				if(($platform eq "CVP")&&($ats_rcc_enable_s eq "TRUE"))
            	{
			    	#do not generate RCC structures when RCC is disabled

	                $Ats_H_Extern_Declarations_tmp .= "extern const ATS_RCCData_s " . $tmp_rcc_loop . ";\n";

	                $Ats_not_pavast.="/* ----- " . $tmp_rcc_loop . " ----- */" . "\n".
	                "const ATS_RCCData_s " . $tmp_rcc_loop . " = \n{\n".
	                " " x 4 . "0,\n".
	                " " x 4 . "0,\n"."};\n\n";

				}
            }
        }
    }

	$borderUint16SpcTmrHeal = $number;    #border where UINT16 actuators with healing starts

	# sixth loop for uint16 actuators with healing
    #==============================================

	foreach $loop (sort keys %{$valid_ats_element_name_ptr})
    {
		if((uc($valid_ats_element_name_ptr->{$loop}->{ATS_DATA_TYPE}) eq "UINT16")&&(uc($valid_ats_element_name_ptr->{$loop}->{ATS_SPCTMR_HEALING}) eq "ENABLE"))
    	{
				my $tmp_loop = Convert_Name($loop,$platform);
				my $tmp_rcc_loop = Convert_RCC_Name($loop,$platform);

				if($platform eq "CVP")
       			 {
           			 # store the renamed paraeter in the hash
           			 $valid_ats_element_name_ptr->{$loop}->{ATS_ATS_PARAMETERNAME} = $tmp_loop;
           			 $valid_ats_element_name_ptr->{$loop}->{ATS_RCC_PARAMETERNAME} = $tmp_rcc_loop;
				 }

			$ats_U16_SpcHeal_s = "TRUE";

			$ats_U16_s = "TRUE";

			$valid_ats_element_name_ptr->{$loop}->{ATS_NUMBER} = $number;

			$number_hex = Dez2Hex($number);

			$valid_ats_element_name_ptr->{$loop}->{ATS_NUMBER_HEX} = $number_hex;

			$Ats_Definitions .= "const uint8 " . $loop . " = $number;\n";

			$Ats_H_Extern_Declarations .= "extern const uint8 " . $loop . ";\n";

			$Ats_Switch_Case.= " " x 8 . "case " . $number . ":\n" .
										" " x 8 . "{\n" .
										" " x 12 . "/*  MISRA RULE 45 VIOLATION: */\n" .
										" " x 12 . "RetPtr = (ATS_CfgDataSINT16TimerHeal_s*)(uint32)&" . $tmp_loop . ";\n" .
										" " x 8 . "}\n" .
										" " x 8 . "break;\n";
			$number++;

            if(($valid_ats_element_name_ptr->{$loop}->{type}) eq "V")
            {
                if($valid_ats_element_name_ptr->{$loop}->{ATS_SYS_CONST_GEN} eq "FALSE")
                {
					$Ats_H_Extern_Declarations_tmp .= "extern const ATS_CfgDataUINT16TimerHeal_s " . $tmp_loop . ";\n";

					$Ats_not_pavast .= "const ATS_CfgDataUINT16TimerHeal_s " . $tmp_loop . " = \n{\n".
					" " x 4 . $valid_ats_element_name_ptr->{$loop}->{ATS_LIMIT_TYPE_MASK} . ",\n".
					" " x 4 . $valid_ats_element_name_ptr->{$loop}->{ATS_CONV_NORM} . ",\n".
					" " x 4 . $valid_ats_element_name_ptr->{$loop}->{ATS_LOWER_LIMIT} . ",\n".
					" " x 4 . $valid_ats_element_name_ptr->{$loop}->{ATS_UPPER_LIMIT} . ",\n".
					" " x 4 . $valid_ats_element_name_ptr->{$loop}->{ATS_CONV_FACTOR} . ",\n".
					" " x 4 . $valid_ats_element_name_ptr->{$loop}->{ATS_CONV_OFFSET} . ",\n".
					" " x 4 . $valid_ats_element_name_ptr->{$loop}->{ATS_STANDBY_DEFAULT_VALUE} . ",\n".
					" " x 4 . $valid_ats_element_name_ptr->{$loop}->{ATS_SPCTMR_THD_TIME} . ",\n".
					" " x 4 . $valid_ats_element_name_ptr->{$loop}->{ATS_SPCTMR_HEALING_TIME} . ",\n".
					" " x 4 . $valid_ats_element_name_ptr->{$loop}->{ATS_SPCTMR_TMRBEHVR} . ",\n"."};\n\n";
				}
                else
                {

                    $Ats_not_pavast.="/* ----- " . $tmp_loop . " ----- */" . "\n".
                    "ATS_CfgDataUINT16TimerHeal_s " . $tmp_loop . " = \n{\n".
                    " " x 4 . $loop. "_LimTypeMsk" . ",\n".
                    " " x 4 . $loop. "_CnvNorm" . ",\n".
                    " " x 4 . $loop. "_LowLim" . ",\n".
                    " " x 4 . $loop. "_UpLim" . ",\n".
                    " " x 4 . $loop. "_CnvFac" . ",\n".
                    " " x 4 . $loop. "_CnvOfs" . ",\n".
                    " " x 4 . $loop. "_StByDflt" . ",\n".
					" " x 4 . $loop. "_SpcThdTme" . ",\n".
					" " x 4 . $loop. "_SpcTmrBehvr" . ",\n".					# variables has been interchanged according to the structure order
					" " x 4 . $loop. "_SpcHealTme" . ",\n"."};\n\n";

                    $Ats_H_Extern_sysconst_Declarations.="extern ATS_CfgDataUINT16TimerHeal_s " . $tmp_loop .";" . "\n";

                }

				if(($platform eq "CVP")&&($ats_rcc_enable_s eq "TRUE"))
            	{
			  		  #do not generate RCC structures when RCC is disabled

	                $Ats_H_Extern_Declarations_tmp .= "extern const ATS_RCCData_s " . $tmp_rcc_loop . ";\n";

	                $Ats_not_pavast.="/* ----- " . $tmp_rcc_loop . " ----- */" . "\n".
	                "const ATS_RCCData_s " . $tmp_rcc_loop . " = \n{\n".
	                " " x 4 . "0,\n".
	                " " x 4 . "0,\n"."};\n\n";

				}
            }
        }
    }

	$borderSensorGenTmr = $number;    #border where sensors with generic timer starts

	# seventh loop for RCC of sensors values
    #=======================================
    foreach $loop (sort keys %{$valid_ats_sensor_element_name_ptr})
    {
    	if(uc($valid_ats_sensor_element_name_ptr->{$loop}->{ATS_SPC_TMR} eq "DISABLE")||($valid_ats_sensor_element_name_ptr->{$loop}->{ATS_SPC_TMR} eq ""))
		{
			my $tmp_loop = Convert_Name($loop,$platform);
			my $tmp_rcc_loop = Convert_RCC_Name($loop,$platform);

			if($platform eq "CVP")
       		 {
            	# store the renamed paraeter in the hash
            	$valid_ats_sensor_element_name_ptr->{$loop}->{ATS_ATS_PARAMETERNAME} = $tmp_loop;
           		$valid_ats_sensor_element_name_ptr->{$loop}->{ATS_RCC_PARAMETERNAME} = $tmp_rcc_loop;
			}

			$ats_RCC_s = "TRUE";

			$valid_ats_sensor_element_name_ptr->{$loop}->{ATS_NUMBER} = $number;

			$number_hex = Dez2Hex($number);

			$valid_ats_sensor_element_name_ptr->{$loop}->{ATS_NUMBER_HEX} = $number_hex;

			$Ats_Definitions .= "const uint8 " . $loop . " = $number;\n";

            $Ats_H_Extern_Declarations .= "extern const uint8 " . $loop . ";\n";

			$Ats_Switch_Case.= " " x 8 . "case " . $number . ":\n" .
										  " " x 8 . "{\n" .
										  " " x 12 . "RetPtr = (ATS_CfgDataSINT16TimerHeal_s*)(uint32)&" . $tmp_loop . ";\n" .
										  " " x 8 . "}\n" .
										  " " x 8 . "break;\n";
			$number++;

			if(($valid_ats_sensor_element_name_ptr->{$loop}->{type}) eq "V")
			{
				$Ats_H_Extern_Declarations_tmp .= "extern const ATS_CfgData_s " . $tmp_loop . ";\n";

				$Ats_not_pavast.="/* ----- " . $tmp_loop . " ----- */" . "\n".
				"const ATS_CfgData_s " . $tmp_loop . " = \n{\n".
				" " x 4 . $valid_ats_sensor_element_name_ptr->{$loop}->{ATS_LIMIT_TYPE_MASK} . ",\n".
				" " x 4 . $valid_ats_sensor_element_name_ptr->{$loop}->{ATS_CONV_NORM} . ",\n".
				" " x 4 . $valid_ats_sensor_element_name_ptr->{$loop}->{ATS_LOWER_LIMIT} . ",\n".
				" " x 4 . $valid_ats_sensor_element_name_ptr->{$loop}->{ATS_UPPER_LIMIT} . ",\n".
				" " x 4 . $valid_ats_sensor_element_name_ptr->{$loop}->{ATS_CONV_FACTOR} . ",\n".
				" " x 4 . $valid_ats_sensor_element_name_ptr->{$loop}->{ATS_CONV_OFFSET} . ",\n".
				" " x 4 . $valid_ats_sensor_element_name_ptr->{$loop}->{ATS_STANDBY_DEFAULT_VALUE} . ",\n". "};\n\n";

				if(($platform eq "CVP")&&($ats_rcc_enable_s eq "TRUE"))
            	{
				    #do not generate RCC structures when RCC is disabled

	                $Ats_H_Extern_Declarations_tmp .= "extern const ATS_RCCData_s " . $tmp_rcc_loop . ";\n";

	                $Ats_not_pavast.="/* ----- " . $tmp_rcc_loop . " ----- */" . "\n".
	                "const ATS_RCCData_s " . $tmp_rcc_loop . " = \n{\n".
	                " " x 4 . "0,\n".
	                " " x 4 . "0,\n"."};\n\n";

				}
			}
		}
    }

	$borderSint16GenTmr = $number;    #border where sint16 elements with generic timer starts

    # eighth loop for sint16 actuators
    #=================================

    foreach $loop (sort keys %{$valid_ats_element_name_ptr})
    {
        if((uc($valid_ats_element_name_ptr->{$loop}->{ATS_DATA_TYPE}) eq "SINT16")&&
		((uc($valid_ats_element_name_ptr->{$loop}->{ATS_SPC_TMR}) eq "DISABLE")||(uc($valid_ats_element_name_ptr->{$loop}->{ATS_SPC_TMR}) eq "")))
        {
            	my $tmp_loop = Convert_Name($loop,$platform);
				my $tmp_rcc_loop = Convert_RCC_Name($loop,$platform);

				if($platform eq "CVP")
       			 {
           			 # store the renamed paraeter in the hash
           			 $valid_ats_element_name_ptr->{$loop}->{ATS_ATS_PARAMETERNAME} = $tmp_loop;
           			 $valid_ats_element_name_ptr->{$loop}->{ATS_RCC_PARAMETERNAME} = $tmp_rcc_loop;
				}

			$ats_S16_s = "TRUE";

            $valid_ats_element_name_ptr->{$loop}->{ATS_NUMBER} = $number;

            $number_hex = Dez2Hex($number);

            $valid_ats_element_name_ptr->{$loop}->{ATS_NUMBER_HEX} = $number_hex;

            $Ats_Definitions .= "const uint8 " . $loop . " = $number;\n";

            $Ats_H_Extern_Declarations .= "extern const uint8 " . $loop . ";\n";

			$Ats_Switch_Case.= " " x 8 . "case " . $number . ":\n" .
										  " " x 8 . "{\n" .
										  " " x 12 . "RetPtr = (ATS_CfgDataSINT16TimerHeal_s*)(uint32)&" . $tmp_loop . ";\n" .
										  " " x 8 . "}\n" .
										  " " x 8 . "break;\n";
            $number++;

            if(($valid_ats_element_name_ptr->{$loop}->{type}) eq "V")
            {
                if($valid_ats_element_name_ptr->{$loop}->{ATS_SYS_CONST_GEN} eq "FALSE")
                {
                    $Ats_H_Extern_Declarations_tmp .= "extern const ATS_CfgData_s " . $tmp_loop . ";\n";

                    $Ats_not_pavast.="/* ----- " . $tmp_loop . " ----- */" . "\n".
                    "const ATS_CfgData_s " . $tmp_loop . " = \n{\n".
					" " x 4 . $valid_ats_element_name_ptr->{$loop}->{ATS_LIMIT_TYPE_MASK} . ",\n".
					" " x 4 . $valid_ats_element_name_ptr->{$loop}->{ATS_CONV_NORM} . ",\n".
					" " x 4 . $valid_ats_element_name_ptr->{$loop}->{ATS_LOWER_LIMIT} . ",\n".
					" " x 4 . $valid_ats_element_name_ptr->{$loop}->{ATS_UPPER_LIMIT} . ",\n".
					" " x 4 . $valid_ats_element_name_ptr->{$loop}->{ATS_CONV_FACTOR} . ",\n".
					" " x 4 . $valid_ats_element_name_ptr->{$loop}->{ATS_CONV_OFFSET} . ",\n".
					" " x 4 . $valid_ats_element_name_ptr->{$loop}->{ATS_STANDBY_DEFAULT_VALUE} . ",\n". "};\n\n";
                }
                else
                {

                    $Ats_not_pavast.="/* ----- " . $tmp_loop . " ----- */" . "\n".
                    "ATS_CfgData_s " . $tmp_loop . " = \n{\n".
                    " " x 4 . $loop. "_LimTypeMsk" . ",\n".
                    " " x 4 . $loop. "_CnvNorm" . ",\n".
                    " " x 4 . $loop. "_LowLim" . ",\n".
                    " " x 4 . $loop. "_UpLim" . ",\n".
                    " " x 4 . $loop. "_CnvFac" . ",\n".
                    " " x 4 . $loop. "_CnvOfs" . ",\n".
                    " " x 4 . $loop. "_StByDflt" . ",\n". "};\n\n";

                    $Ats_H_Extern_sysconst_Declarations.="extern ATS_CfgData_s " . $tmp_loop .";" . "\n";
                }

				if(($platform eq "CVP")&&($ats_rcc_enable_s eq "TRUE"))
            	{
			  	  #do not generate RCC structures when RCC is disabled

	                $Ats_H_Extern_Declarations_tmp .= "extern const ATS_RCCData_s " . $tmp_rcc_loop . ";\n";

	                $Ats_not_pavast.="/* ----- " . $tmp_rcc_loop . " ----- */" . "\n".
	                "const ATS_RCCData_s " . $tmp_rcc_loop . " = \n{\n".
	                " " x 4 . "0,\n".
	                " " x 4 . "0,\n"."};\n\n";

				}
            }
        }
    }

	$borderUint16GenTmr = $number;    #border where uint16 elements with generic timer starts

	# ninth loop for uint16 actuators
    #=================================

    foreach $loop (sort keys %{$valid_ats_element_name_ptr})
    {
        if((uc($valid_ats_element_name_ptr->{$loop}->{ATS_DATA_TYPE}) eq "UINT16")&&
		((uc($valid_ats_element_name_ptr->{$loop}->{ATS_SPC_TMR}) eq "DISABLE")||(uc($valid_ats_element_name_ptr->{$loop}->{ATS_SPC_TMR}) eq "")))
        {
            	my $tmp_loop = Convert_Name($loop,$platform);
				my $tmp_rcc_loop = Convert_RCC_Name($loop,$platform);

				if($platform eq "CVP")
       			 {
           			 # store the renamed paraeter in the hash
          			 $valid_ats_element_name_ptr->{$loop}->{ATS_ATS_PARAMETERNAME} = $tmp_loop;
           			 $valid_ats_element_name_ptr->{$loop}->{ATS_RCC_PARAMETERNAME} = $tmp_rcc_loop;
				 }

			$ats_U16_s = "TRUE";

            $valid_ats_element_name_ptr->{$loop}->{ATS_NUMBER} = $number;

            $number_hex = Dez2Hex($number);

            $valid_ats_element_name_ptr->{$loop}->{ATS_NUMBER_HEX} = $number_hex;

            $Ats_Definitions .= "const uint8 " . $loop . " = $number;\n";

            $Ats_H_Extern_Declarations .= "extern const uint8 " . $loop . ";\n";

            $Ats_Switch_Case.= " " x 8 . "case " . $number . ":\n" .
										" " x 8 . "{\n" .
										" " x 12 . "RetPtr = (ATS_CfgDataSINT16TimerHeal_s*)(uint32)&" . $tmp_loop . ";\n" .
										" " x 8 . "}\n" .
										" " x 8 . "break;\n";
            $number++;

            if(($valid_ats_element_name_ptr->{$loop}->{type}) eq "V")
            {
                if($valid_ats_element_name_ptr->{$loop}->{ATS_SYS_CONST_GEN} eq "FALSE")
                {
                    $Ats_H_Extern_Declarations_tmp .= "extern const ATS_CfgDataUint16_s " . $tmp_loop . ";\n";

                    $Ats_not_pavast.="/* ----- " . $tmp_loop . " ----- */" . "\n".
                    "const ATS_CfgDataUint16_s " . $tmp_loop . " = \n{\n".
					" " x 4 . $valid_ats_element_name_ptr->{$loop}->{ATS_LIMIT_TYPE_MASK} . ",\n".
					" " x 4 . $valid_ats_element_name_ptr->{$loop}->{ATS_CONV_NORM} . ",\n".
					" " x 4 . $valid_ats_element_name_ptr->{$loop}->{ATS_LOWER_LIMIT} . ",\n".
					" " x 4 . $valid_ats_element_name_ptr->{$loop}->{ATS_UPPER_LIMIT} . ",\n".
					" " x 4 . $valid_ats_element_name_ptr->{$loop}->{ATS_CONV_FACTOR} . ",\n".
					" " x 4 . $valid_ats_element_name_ptr->{$loop}->{ATS_CONV_OFFSET} . ",\n".
					" " x 4 . $valid_ats_element_name_ptr->{$loop}->{ATS_STANDBY_DEFAULT_VALUE} . ",\n". "};\n\n";
                }
                else
                {

                    $Ats_not_pavast.="/* ----- " . $tmp_loop . " ----- */" . "\n".
                    "ATS_CfgDataUint16_s " . $tmp_loop . " = \n{\n".
                    " " x 4 . $loop. "_LimTypeMsk" . ",\n".
                    " " x 4 . $loop. "_CnvNorm" . ",\n".
                    " " x 4 . $loop. "_LowLim" . ",\n".
                    " " x 4 . $loop. "_UpLim" . ",\n".
                    " " x 4 . $loop. "_CnvFac" . ",\n".
                    " " x 4 . $loop. "_CnvOfs" . ",\n".
                    " " x 4 . $loop. "_StByDflt" . ",\n". "};\n\n";

                    $Ats_H_Extern_sysconst_Declarations.="extern ATS_CfgDataUint16_s " . $tmp_loop .";" . "\n";
                }

			if(($platform eq "CVP")&&($ats_rcc_enable_s eq "TRUE"))
        		{
				    #do not generate RCC structures when RCC is disabled

	                $Ats_H_Extern_Declarations_tmp .= "extern const ATS_RCCData_s " . $tmp_rcc_loop . ";\n";

	                $Ats_not_pavast.="/* ----- " . $tmp_rcc_loop . " ----- */" . "\n".
	                "const ATS_RCCData_s " . $tmp_rcc_loop . " = \n{\n".
	                " " x 4 . "0,\n".
	                " " x 4 . "0,\n"."};\n\n";

				}
            }
        }
    }

    #default to subress Misra-Warning
    $Ats_Switch_Case .= " " x 8 . "default:\n" .
								" " x 8 . "{\n" .
								" " x 12 . ";\n" .
								" " x 8 . "}\n" .
								" " x 8 . "break;\n";


	#generate struct ATS_CfgDataUINT16TimerNoHeal_s into the h-file
   if(($ats_no_VT_found_UINT16_s eq "NO_VT_FOUND")||($ats_U16_SpcNoHeal_s eq "FALSE"))
	{
		$Ats_H_Type_Definitions .= $ats_typedef_struct_UINT16TimerNoHeal_s . "\n\n";
	}

	#generate struct ATS_CfgDataUINT16TimerHeal_s into the h-file
   if(($ats_no_VT_found_UINT16_s eq "NO_VT_FOUND")||($ats_U16_SpcHeal_s eq "FALSE"))
	{
		$Ats_H_Type_Definitions .= $ats_typedef_struct_UINT16TimerHeal_s . "\n\n";
	}

	#generate struct ATS_CfgDataSINT16TimerNoHeal_s into the h-file
   if(($ats_no_VT_found_SINT16_s eq "NO_VT_FOUND")||($ats_S16_SpcNoHeal_s eq "FALSE"))
	{
		$Ats_H_Type_Definitions .= $ats_typedef_struct_SINT16TimerNoHeal_s . "\n\n";
	}

	#generate struct ATS_CfgDataSINT16TimerHeal_s into the h-file
   if(($ats_no_VT_found_SINT16_s eq "NO_VT_FOUND")||($ats_S16_SpcHeal_s eq "FALSE"))
	{
		$Ats_H_Type_Definitions .= $ats_typedef_struct_SINT16TimerHeal_s . "\n\n";
	}

    #generate struct ATS_CfgData_s into the h-file if no VT available
    if((($ats_no_VT_found_SINT16_s eq "NO_VT_FOUND")||($ats_S16_s eq "FALSE"))&&
       (($ats_no_VT_found_RCC_s eq "NO_VT_FOUND")||($ats_RCC_s eq "FALSE")))
    {
        $Ats_H_Type_Definitions .= $ats_typedef_struct_sint16_s . "\n\n";
    }

    #generate struct ATS_CfgDataUINT16_s into the h-file if no VT available
    if(($ats_no_VT_found_UINT16_s eq "NO_VT_FOUND")||($ats_U16_s eq "FALSE"))
    {
	    if(($platform eq "CVP")&&(($ats_no_VT_found_RCC_s eq "NO_VT_FOUND")||($ats_RCC_s eq "FALSE")))
		{
			$Ats_H_Type_Definitions .= $ats_typedef_struct_uint16_s;
		}
		if($platform eq "PCP")
		{
			$Ats_H_Type_Definitions .= $ats_typedef_struct_uint16_s;
		}

    }


	# Check if the intervention has to be stopped on communication break

	foreach $loop (sort keys %{$valid_ats_element_name_ptr})
	{
		if(($valid_ats_element_name_ptr->{$loop}->{ATS_TSTCOMBRKN} == 0)||($valid_ats_element_name_ptr->{$loop}->{ATS_TSTCOMBRKN} == 1))
		{
			# Intervention has to be stopped on communication break
			$ats_commbrk_h{$valid_ats_element_name_ptr->{$loop }->{ATS_NUMBER}} =  '1';
			if($valid_ats_element_name_ptr->{$loop}->{ATS_TSTCOMBRKN} == 0)
			{
				$valid_ats_element_name_ptr->{$loop}->{Behavior} = "Torque increasing,Stop Intervention";
			}
			else
			{
				$valid_ats_element_name_ptr->{$loop}->{Behavior} = "Non Torque increasing,Stop Intervention";
			}
		}
		else
		{
			if($valid_ats_element_name_ptr->{$loop}->{ATS_TSTCOMBRKN} == 2)
			{
				# Do not stop the intervention on communication break
				$ats_commbrk_h{$valid_ats_element_name_ptr->{$loop }->{ATS_NUMBER}} =  '0';
				$valid_ats_element_name_ptr->{$loop}->{Behavior} = "Non Torque increasing,Do not Stop Intervention";
			}
			else
			{
				# if a wrong value is configured
				conf_process::Exit("The tag ATS_TSTCOMBRKN is configured with a wrong value , Refer Diabas programmers guide for configurable values".$valid_ats_element_name_ptr->{$loop}->{FileRef});
			}
		}
	}



	foreach $loop (sort keys %{$valid_ats_sensor_element_name_ptr})
	{
		if(($valid_ats_sensor_element_name_ptr->{$loop}->{ATS_TSTCOMBRKN} == 0)||($valid_ats_sensor_element_name_ptr->{$loop}->{ATS_TSTCOMBRKN} ==1))
		{
			# Intervention has to be stopped on communication break
			$ats_commbrk_h{$valid_ats_sensor_element_name_ptr->{$loop }->{ATS_NUMBER}} =  '1';
			if($valid_ats_sensor_element_name_ptr->{$loop}->{ATS_TSTCOMBRKN} == 0)
			{
				$valid_ats_sensor_element_name_ptr->{$loop}->{Behavior} = "Torque increasing,Stop Intervention";
			}
			else
			{
				$valid_ats_sensor_element_name_ptr->{$loop}->{Behavior} = "Non Torque increasing,Stop Intervention";
			}
		}
		else
		{
			if($valid_ats_sensor_element_name_ptr->{$loop}->{ATS_TSTCOMBRKN} == 2)
			{
				# Do not stop the intervention on communication break
				$ats_commbrk_h{$valid_ats_sensor_element_name_ptr->{$loop }->{ATS_NUMBER}} ='0';
				$valid_ats_sensor_element_name_ptr->{$loop}->{Behavior} = "Non Torque increasing,Do not Stop Intervention";
			}
			else
			{
				# if a wrong value is configured
				conf_process::Exit("The tag ATS_TSTCOMBRKN is configured with a wrong value , Refer Diabas programmers guide for configurable values".$valid_ats_sensor_element_name_ptr->{$loop}->{FileRef});
			}
		}
	}




    my @array_store=();		# Array to take store the data bitwise on whether intervention is to be stopped or not
    my $ats_numOfArrayElem;	# Number of array elements required to store the information for all the ATS elements bitwise
    my $size = $ats_numOfElements_s % 8;

	if($size!=0)
	{
		# if Number of the elements is not divisible by 8
	    $ats_numOfArrayElem =  int($ats_numOfElements_s / 8) + 1;
	}
	else
	{
		# if Number of the elements is divisible by 8
	    $ats_numOfArrayElem =  int($ats_numOfElements_s / 8);
	}

	# To store the information regarding to stop/not stop  for each ATS element bitwise in the hash
	foreach $loop (sort keys(%ats_commbrk_h))
	{
		my $indexval	= 	($loop - 1) / 8;	# Index number of the  array
		my $bitpos		=	($loop -1) % 8;		# Bit position of the array

		if($ats_commbrk_h{$loop} == 1)
		{
				$array_store[$indexval]|= (01 << $bitpos);
		}
		else
		{
				$array_store[$indexval] &= ~(01 << $bitpos);
		}
	}


	$Ats_Definitions_Array .= "\n/* -----  Array that stores information on whether to stop an intervention on a communication break b/w tester and ECU  ----- */" . "\n";
	$Ats_Definitions_Array .= "const uint8 ATS_TstComBrkn_a [] = \n{ \n";
	my $i_TstComBrkn=0;	# Local variable to loop the number of array elements

	for ($i_TstComBrkn =0; $i_TstComBrkn < ($ats_numOfArrayElem-1); $i_TstComBrkn++)
	{
		$Ats_Definitions_Array .=" " x 4 . $array_store[$i_TstComBrkn].",\n";
	}

	$Ats_Definitions_Array .=" " x 4 . $array_store[$ats_numOfArrayElem-1]."\n};";

	if($ats_config_h{type} eq "V")
    {
        $Ats_Definitions .= "\n\n";
        $Ats_Definitions .= "const uint16 ATS_TstDemMaxEngN_C = " . $ats_config_h{"ATS_MAX_ENGINE_SPEED"} . ";\n";
        $Ats_Definitions .= "const uint16 ATS_tiTstDemHeal_C = " . $ats_config_h{"ATS_HEALING_TIME"} . ";\n";
        $Ats_Definitions .= "const uint16 ATS_tiTstDemMax_C = " .$ats_config_h{"ATS_MAX_INTERVENTION_TIME"} . ";\n";
        $Ats_Definitions .= "const sint16 ATS_TstDemMaxVSSCDV_C = " . $ats_config_h{"ATS_MAX_VEHICLE_SPEED"} .";\n";
        $Ats_Definitions .= "const uint8 ATS_TmrBehaviour_C = " .$ats_config_h{"ATS_TIMER_BEHAVIOUR"} . ";\n";
        $Ats_Definitions .= "const uint8 ATS_Standby_Disabled_C = " . $ats_config_h{"ATS_STANDBY_DISABLED"} . ";\n";

        $Ats_H_Extern_App_Declarations .= "extern const uint16 ATS_TstDemMaxEngN_C;" . "\n";
        $Ats_H_Extern_App_Declarations .= "extern const uint16 ATS_tiTstDemHeal_C;" . "\n";
        $Ats_H_Extern_App_Declarations .= "extern const uint16 ATS_tiTstDemMax_C;" . "\n";
        $Ats_H_Extern_App_Declarations .= "extern const sint16 ATS_TstDemMaxVSSCDV_C;" . "\n";
        $Ats_H_Extern_App_Declarations .= "extern const uint8 ATS_TmrBehaviour_C;" . "\n";
        $Ats_H_Extern_App_Declarations .= "extern const uint8 ATS_Standby_Disabled_C;" . "\n";
    }

    $Ats_H_Extern_App_Declarations .= "\n\n" . $Ats_H_Extern_Declarations_tmp;

    $Ats_H_Extern_u16_Declarations .= "extern const uint8 ATS_borderU16Gen;\n";

	$SpcTmrArrSize = $SpcTmrEleCount+1;

$Ats_H_Extern_SpcTmr_Declarations .=<<"ATS_EXTERN_DECLARATIONS_IN_H";
extern const uint8 ATS_borderSensorNoHeal;
extern const uint8 ATS_borderS16NoHeal;
extern const uint8 ATS_borderU16NoHeal;
extern const uint8 ATS_borderSensorHeal;
extern const uint8 ATS_borderS16Heal;
extern const uint8 ATS_borderU16Heal;
extern const uint8 ATS_borderSensorGen;
extern const uint8 ATS_borderS16Gen;
extern const uint8 ATS_numSpcTmr;
ATS_EXTERN_DECLARATIONS_IN_H



    # generate define in ats_auto_conf.h-file

    #Define for "number of elements"
    $Ats_H_Defines .= "#define ATS_MAX_TST_NUM  $ats_numOfElements_s" . "\n";
    $Ats_H_Defines .= "#define ATS_SPCTMR_SIZE  $SpcTmrArrSize" . "\n";

    #ATS_U16_SUPPORT
    $Ats_H_Defines .= "#define ATS_U16_SUPPORT ";

    if($ats_U16_s eq "TRUE")
    {
        $Ats_H_Defines .= " 1\n";
    }
    else
    {
        $Ats_H_Defines .= " 0\n";
    }

#ATS_SPCTMR_SUPPORT
   $Ats_H_Defines .= "#define ATS_SPCTMR_SUPPORT ";

    if($SpcTmrEleCount > 0)
    {
        $Ats_H_Defines .= " 1";
   }
    else
    {
        $Ats_H_Defines .= " 0";
    }

    #ATS_RCC_SUPPORT
    $Ats_H_Defines .= "\n#define ATS_RCC_SUPPORT ";

    if($ats_rcc_enable_s eq "TRUE")
    {
        $Ats_H_Defines .= " 1";
    }
    else
    {
        $Ats_H_Defines .= " 0";
    }

$Ats_Switch_Case.=<< "ATS_SWITCH_CASE_4";
    }
    return RetPtr;
}
ATS_SWITCH_CASE_4


$Ats_Callback .= <<"ATS_CALLBACK_0";

/* Configuration array for all callback functions */
const CbkFunc_pfn  ATS_CfgCbkArray_p[$ats_numOfElementsPlusOne_s] =
{
ATS_CALLBACK_0

    $ats_callback_func_array[0]="NULL";

#Init
my $temp = "NULL " x $ats_numOfElementsPlusOne_s;
@ats_callback_define_array  =  split / /, $temp;

    foreach $loop
    (
        sort
        {
            $valid_ats_element_name_ptr->{$a}->{ATS_NUMBER} <=>
            $valid_ats_element_name_ptr->{$b}->{ATS_NUMBER}
        } keys %{$valid_ats_element_name_ptr})
    {
        $i = $valid_ats_element_name_ptr->{$loop}->{ATS_NUMBER};
        $ats_callback_func_tmp = $valid_ats_element_name_ptr->{$loop}->{ATS_CALLBACK_FUNC};
        $ats_callback_func_array[$i] = $ats_callback_func_tmp;

        $ats_st_define_available = "FALSE";
        foreach $loop1 (@ats_callback_define_array)
        {
            if($loop1 eq $ats_callback_func_tmp)
            {
                $ats_st_define_available = "TRUE";
            }
        }

        if($ats_st_define_available eq "FALSE")
        {
            $ats_callback_define_array[$i] = $ats_callback_func_tmp;
        }
    }

    foreach $loop
    (
        sort
        {
            $valid_ats_sensor_element_name_ptr->{$a}->{ATS_NUMBER} <=>
            $valid_ats_sensor_element_name_ptr->{$b}->{ATS_NUMBER}
        } keys %{$valid_ats_sensor_element_name_ptr})
    {
        $i = $valid_ats_sensor_element_name_ptr->{$loop}->{ATS_NUMBER};
        $ats_callback_func_tmp = $valid_ats_sensor_element_name_ptr->{$loop}->{ATS_CALLBACK_FUNC};
        $ats_callback_func_array[$i] = $ats_callback_func_tmp;

        $ats_st_define_available = "FALSE";
        foreach $loop1 (@ats_callback_define_array)
        {
            if($loop1 eq $ats_callback_func_tmp)
            {
                $ats_st_define_available = "TRUE";
            }
        }

        if($ats_st_define_available eq "FALSE")
        {
            $ats_callback_define_array[$i] = $ats_callback_func_tmp;
        }

    }

    $n = $#ats_callback_func_array;

    for ($i=0;$i <= $n;$i++)
    {
        if($ats_callback_func_array[$i] ne "NULL")
        {
            $Ats_Callback .= " " x 4 .  "&" . $ats_callback_func_array[$i];
            if($ats_callback_define_array[$i]  ne "NULL")
            {
                $Ats_H_Extern_Callback_Declarations .= "extern uint8 " . $ats_callback_define_array[$i] . "(uint8 numActrID);\n";
            }
        }
        else
        {
            $Ats_Callback .= " " x 4 .  "NULL";
        }

        if($i == $n)
        {
            # Last entry => no comma at the end of the array
            $Ats_Callback .= "\n";
        }
        else
        {
            $Ats_Callback .= ",\n";
        }

    }

    $Ats_Callback .= "};\n";

	if($platform eq "PCP")
	{
$Ats_rcc .= <<"ATS_RCC_0";

#if ATS_RCC_SUPPORT > 0
/**
 ***************************************************************************************************
 * ATS_RCC_Proc - This is the process for the RCC-Functionality
 *
 * This process calls the function ATS_SetIntvValEx
 * with the values from the corresponing calibration labels.
 *
 * \ param   void
 * \ retval  void
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__ats__LowSpeed__START
void ATS_RCC_Proc (void)
{

    uint8  LoopIndex;                       /* index for for loop                            */
    uint8  TstStatus[ATS_MAX_TST_NUM + 1];

    /* check all call back function returns */

    for(LoopIndex = 1; LoopIndex < (ATS_MAX_TST_NUM + 1); LoopIndex++)
    {
        /* note: ATS_CfgDataArray_p[0] is  not used */

        if (ATS_CfgCbkArray_p[LoopIndex] != NULL)
        {
            if (ATS_CfgCbkArray_p[LoopIndex](LoopIndex) != FALSE)
            {
                TstStatus[LoopIndex] = FALSE;
            }
            else
            {
                TstStatus[LoopIndex] = TRUE;
            }
        }
        else
        {
            TstStatus[LoopIndex] = TRUE;
        }
    }

    /* check all actuators and sensors if the RCCEna_C is active */
ATS_RCC_0
    }

	if(($platform eq "CVP")&&($ats_rcc_enable_s eq "TRUE"))
	{
$Ats_rcc .= <<"ATS_RCC_IF_STRUCT_0";

/**
 ***************************************************************************************************
 * ATS_GetRCCConfigByID - gets the RCC configuration by ID
 *
 * The function return the address of the RCC configuration structure by a given ID.
 * If the ID is out of range, NULL will be returned
 *
 * \ param   uint8     numId         - ID of the actuator. Used to access test-specific array values.
 * \ retval  ATS_RCCData_s *         - address of the configuration structure
 **************************************************************************************************
 */

__PRAGMA_USE__CODE__ats__NormalSpeed__START

const ATS_RCCData_s  * ATS_GetRCCConfigByID(uint8 numId)
{
    const ATS_RCCData_s  *RetPtr = NULL;

    switch (numId)
    {
ATS_RCC_IF_STRUCT_0
    }

    foreach $loop (sort keys %{$valid_ats_sensor_element_name_ptr})
    {
        my $tmp_rcc_loop = Convert_RCC_Name($loop,$platform);
        if($platform eq "PCP")
	    {
            $Ats_rcc .= "\n";
            $Ats_rcc .= " " x 4 . "if ((" . $tmp_rcc_loop . ".RCCEna_C != FALSE) && (ATS_tmpTstStatus[$loop] != FALSE))" . "\n";
            $Ats_rcc .= " " x 4 . "{" . "\n";
            $Ats_rcc .= " " x 8 . "ATS_tmpTstStatus[$loop] = TRUE;" . "\n";
            $Ats_rcc .= " " x 4 . "}" . "\n";
            $Ats_rcc .= " " x 4 . "else" . "\n";
            $Ats_rcc .= " " x 4 . "{" . "\n";
            $Ats_rcc .= " " x 8 . "ATS_tmpTstStatus[$loop] = FALSE;" . "\n";
            $Ats_rcc .= " " x 4 . "}" . "\n";
            $Ats_rcc .= " " x 4 . "/*  MISRA RULE 86 VIOLATION: */" . "\n";
            $Ats_rcc .= " " x 4 . "ATS_SetIntvValEx (" . $tmp_rcc_loop . ".RCCVal_C, " . "ATS_tmpTstStatus[$loop], " . "$valid_ats_sensor_element_name_ptr->{$loop}->{ATS_NUMBER}" . ", TRUE);" . "\n";
            $Ats_rcc .= " " x 4 . "" . "\n";
		}
		if(($platform eq "CVP")&&($ats_rcc_enable_s eq "TRUE"))
	    {
		    my $tmp_number   = $valid_ats_sensor_element_name_ptr->{$loop}->{ATS_NUMBER};

            $Ats_rcc .= " " x 8 . "case " . $tmp_number . ":\n" .
                        " " x 8 . "{\n" .
                        " " x 12 . "RetPtr = &" . $tmp_rcc_loop . ";\n" .
                        " " x 8 . "}\n" .
                        " " x 8 . "break;\n";
		}
    }

    foreach $loop (sort keys %{$valid_ats_element_name_ptr})
    {
        my $tmp_rcc_loop = Convert_RCC_Name($loop,$platform);
		if($platform eq "PCP")
        {
            $Ats_rcc .= "\n";
            $Ats_rcc .= " " x 4 . "if ((" . $tmp_rcc_loop . ".RCCEna_C != FALSE) && (ATS_tmpTstStatus[$loop] != FALSE))" . "\n";
            $Ats_rcc .= " " x 4 . "{" . "\n";
            $Ats_rcc .= " " x 8 . "ATS_tmpTstStatus[$loop] = TRUE;" . "\n";
            $Ats_rcc .= " " x 4 . "}" . "\n";
            $Ats_rcc .= " " x 4 . "else" . "\n";
            $Ats_rcc .= " " x 4 . "{" . "\n";
            $Ats_rcc .= " " x 8 . "ATS_tmpTstStatus[$loop] = FALSE;" . "\n";
            $Ats_rcc .= " " x 4 . "}" . "\n";
            $Ats_rcc .= " " x 4 . "/*  MISRA RULE 86 VIOLATION: */" . "\n";
            $Ats_rcc .= " " x 4 . "ATS_SetIntvValEx (" . $tmp_rcc_loop . ".RCCVal_C, " . "ATS_tmpTstStatus[$loop], " . "$valid_ats_element_name_ptr->{$loop}->{ATS_NUMBER}" . ", TRUE);" . "\n";
            $Ats_rcc .= " " x 4 . "" . "\n";
		}
		if(($platform eq "CVP")&&($ats_rcc_enable_s eq "TRUE"))
        {
		    if(uc($valid_ats_element_name_ptr->{$loop}->{ATS_DATA_TYPE}) eq "SINT16") #loop for SINT16 elements
            {
                my $tmp_number   = $valid_ats_element_name_ptr->{$loop}->{ATS_NUMBER};

                $Ats_rcc .= " " x 8 . "case " . $tmp_number . ":\n" .
                            " " x 8 . "{\n" .
                            " " x 12 . "RetPtr = &" . $tmp_rcc_loop . ";\n" .
                            " " x 8 . "}\n" .
                            " " x 8 . "break;\n";
			}
			if(uc($valid_ats_element_name_ptr->{$loop}->{ATS_DATA_TYPE}) eq "UINT16") #loop for UINT16 elements
			{
				my $tmp_rcc_loop = Convert_RCC_Name($loop,$platform);
				my $tmp_number   = $valid_ats_element_name_ptr->{$loop}->{ATS_NUMBER};

				$Ats_rcc .= " " x 8 . "case " . $tmp_number . ":\n" .
							" " x 8 . "{\n" .
							" " x 12 . "RetPtr = (ATS_RCCData_s*)(uint32)&" . $tmp_rcc_loop . ";\n" .
							" " x 8 . "}\n" .
							" " x 8 . "break;\n";
			}
        }
    }
	if(($platform eq "CVP")&&($ats_rcc_enable_s eq "TRUE"))
    {
        $Ats_rcc .= <<"ATS_RCC_IF_STRUCT_1";
    default:
        {

        }
        break;
    }
    return RetPtr;
}

__PRAGMA_USE__CODE__ats__NormalSpeed__END

ATS_RCC_IF_STRUCT_1
    }
	if($platform eq "PCP")
	{
$Ats_rcc .= <<"ATS_RCC_IF_STRUCT_1a";
}
__PRAGMA_USE__CODE__ats__LowSpeed__END
#endif
ATS_RCC_IF_STRUCT_1a
	}




$Ats_Variables =<<"ATS_VARIABLES_IN_C";
/* number of Actuators */
const uint8 ATS_Max_Tst_Num = ATS_MAX_TST_NUM;
/* ID border where uint16 begins */
const uint8 ATS_borderU16Gen = $borderUint16GenTmr;
/*borders of element groups */
#if ATS_SPCTMR_SUPPORT > 0
/* borders of different groups */
const uint8 ATS_borderSensorNoHeal = $borderSensorNoHeal;
const uint8 ATS_borderS16NoHeal = $borderSint16SpcTmrNoHeal;
const uint8 ATS_borderU16NoHeal = $borderUint16SpcTmrNoHeal;
const uint8 ATS_borderSensorHeal = $borderSensorHeal;
const uint8 ATS_borderS16Heal = $borderSint16SpcTmrHeal;
const uint8 ATS_borderU16Heal = $borderUint16SpcTmrHeal;
const uint8 ATS_borderSensorGen = $borderSensorGenTmr;
const uint8 ATS_borderS16Gen = $borderSint16GenTmr;
const uint8 ATS_numSpcTmr = $SpcTmrEleCount; /* number of elements with specific timer */
uint8 SpcTmrFlag_u8[$SpcTmrArrSize]; /* flag to set when there is a tester demand */
#endif
uint8  ATS_EnaCond_u8[$ats_numOfElementsPlusOne_s];
uint8  ATS_TstStatus[$ats_numOfElementsPlusOne_s];
#if ATS_RCCACT_SC > 0
uint8  ATS_TstStatusRCC[$ats_numOfElementsPlusOne_s];
#endif
uint8  ATS_tmpTstStatus[$ats_numOfElementsPlusOne_s];
sint16 ATS_IntvVal[$ats_numOfElementsPlusOne_s];
sint16 ATS_ActrVal[$ats_numOfElementsPlusOne_s];

ATS_VARIABLES_IN_C

if($platform eq "CVP")
{
	#if RCC is Disabled, Do not generate ATS_TstStatusRCC array.
	if($ats_rcc_enable_s eq "FALSE")
	{
		my $rccdisable="\Quint8  ATS_TstStatusRCC[$ats_numOfElementsPlusOne_s];\E";
		$Ats_Variables =~ s/$rccdisable//g;
	}
}

    $hfile =~ s/ATS_H_DEFINES/$Ats_H_Defines/g;

    $hfile =~ s/ATS_H_TYPE_DEFINITIONS/$Ats_H_Type_Definitions/g;

    $hfile =~ s/ATS_H_EXTERN_DECLARATIONS/$Ats_H_Extern_Declarations/g;

    $hfile =~ s/ATS_H_EXTERN_APP_DECLARATIONS/$Ats_H_Extern_App_Declarations/g;

    $hfile =~ s/ATS_H_EXTERN_U16_DECLARATIONS/$Ats_H_Extern_u16_Declarations/g;

    $hfile =~ s/ATS_H_EXTERN_SPCTMR_DECLARATIONS/$Ats_H_Extern_SpcTmr_Declarations/g;

    $hfile =~ s/ATS_H_EXTERN_SYSCONST_DECLARATIONS/$Ats_H_Extern_sysconst_Declarations/g;

    $hfile =~ s/ATS_H_EXTERN_CALLBACK_DECLARATIONS/$Ats_H_Extern_Callback_Declarations/g;

    $cfile =~ s/ATS_C_DEFINES//g;

    $cfile =~ s/ATS_DEFINITIONS/$Ats_Definitions/g;
	$cfile =~ s/ATS_ARRAY_DEFINITION/$Ats_Definitions_Array/g;

    $cfile =~ s/ATS_VARIABLES/$Ats_Variables/g;

    $cfile =~ s/ATS_SWITCH_CASE0/$Ats_Switch_Case/g;

    $cfile =~ s/ATS_CALLBACK/$Ats_Callback/g;

    $cfile =~ s/ATS_RCC_IF_STRUCT/$Ats_rcc/g;

    $cfile =~ s/ATS_NOT_PAVAST/$Ats_not_pavast/g;


#=================   g e n e r a t e   of   P a V a S t, P a V a L a   a n d   P a C o I n  ========

    #variables
    my $PaVaSt;
    my $PaCoIn;
  my %PaVaLa = ();
#--------------------------   P a V a S t   --------------------------------------------------------


$ats_Sw_Class_Instance .= <<"ATS_PAVAST_0";
<?xml version="1.0" encoding="iso-8859-1"?>
<!DOCTYPE MSRSW PUBLIC "-//MSR//DTD MSR SOFTWARE DTD:V2.2.2:RB17:LAI:IAI:XML:MSRSW.DTD//EN" "msrsw_v222_rb17.xml.dtd">
<MSRSW>
  <CATEGORY>PaVaSt</CATEGORY>
  <ADMIN-DATA>
     <LANGUAGE>en</LANGUAGE>
     <COMPANY-DOC-INFOS>
        <COMPANY-DOC-INFO>
          <COMPANY-REF>RB</COMPANY-REF><SDGS>
             <SDG GID="RBHead-NESTOR-Keywords">
                <SD GID="Filename"></SD>
                <SD GID="Author"></SD>
                <SD GID="Function"></SD>
                <SD GID="Domain"></SD>
                <SD GID="User"></SD>
                <SD GID="Date"></SD>
                <SD GID="Class"></SD>
                <SD GID="Name"></SD>
                <SD GID="Variant"></SD>
                <SD GID="Revision"></SD>
                <SD GID="Type"></SD>
                <SD GID="State"></SD>
                <SD GID="FDEF"></SD>
                <SD GID="History"></SD>
             </SDG>
          </SDGS>
        </COMPANY-DOC-INFO>
     </COMPANY-DOC-INFOS>
     <DOC-REVISIONS>
        <DOC-REVISION>
          <DATE>2005-06-09</DATE>
        </DOC-REVISION>
     </DOC-REVISIONS>
  </ADMIN-DATA>  <SW-SYSTEMS>
    <SW-SYSTEM>
      <LONG-NAME>EDC/ME(D) 17</LONG-NAME>
      <SHORT-NAME>MEDC17</SHORT-NAME>
ATS_PAVAST_0

    if(($ats_rcc_enable_s eq "TRUE")&&($platform eq "PCP"))
    {
$ats_Sw_Class_Instance .= <<"ATS_PAVAST_0_1";
    <SW-SCHEDULING-SPEC>
      <SW-TASK-SPEC>
       <SW-TASKS>
        <SW-TASK>
          <SHORT-NAME>OS_100ms_Task</SHORT-NAME>
          <DESC>Core 100ms begin section</DESC>
          <SW-SERVICE-REFS>
           <SW-SERVICE-REF>ATS_RCC_Proc</SW-SERVICE-REF>
          </SW-SERVICE-REFS>
        </SW-TASK>
       </SW-TASKS>
      </SW-TASK-SPEC>
    </SW-SCHEDULING-SPEC>
ATS_PAVAST_0_1
    }

$ats_Sw_Class_Instance .= <<"ATS_PAVAST_0_2";
      <SW-DATA-DICTIONARY-SPEC>
ATS_PAVAST_0_2

#--------------------------   S W   V a r i a b l e s   ---------------------------------#

if($platform eq "CVP")
{
$ats_Sw_Class_Instance .= <<"ATS_PAVAST_0_2_Aa";
     <SW-VARIABLES>
ATS_PAVAST_0_2_Aa
if($ats_rcc_enable_s eq "TRUE")
{
$ats_Sw_Class_Instance .= <<"ATS_PAVAST_0_2_A";
	 <SW-VARIABLE>
				<SHORT-NAME>ATS_ctCurRunTstRCC</SHORT-NAME>
				<CATEGORY>VALUE</CATEGORY>
				<SW-DATA-DEF-PROPS>
				  <SW-ADDR-METHOD-REF>intRam</SW-ADDR-METHOD-REF>
				  <SW-BASE-TYPE-REF>uint8</SW-BASE-TYPE-REF>
				  <SW-CALIBRATION-ACCESS>READ-ONLY</SW-CALIBRATION-ACCESS>
				  <SW-CODE-SYNTAX-REF>Msg_u8</SW-CODE-SYNTAX-REF>
				  <SW-COMPU-METHOD-REF>OneToOne</SW-COMPU-METHOD-REF>
				  <SW-IMPL-POLICY>MESSAGE</SW-IMPL-POLICY>
				</SW-DATA-DEF-PROPS>
			 </SW-VARIABLE>
ATS_PAVAST_0_2_A

$ats_Sw_Class_Instance .= <<"ATS_PAVAST_0_2_B";
			 <SW-VARIABLE>
				<SHORT-NAME>ATS_stRCC</SHORT-NAME>
				<CATEGORY>VALUE</CATEGORY>
				<SW-DATA-DEF-PROPS>
				  <SW-ADDR-METHOD-REF>intRam</SW-ADDR-METHOD-REF>
				  <SW-BASE-TYPE-REF>uint8</SW-BASE-TYPE-REF>
				  <SW-CALIBRATION-ACCESS>READ-ONLY</SW-CALIBRATION-ACCESS>
				  <SW-CODE-SYNTAX-REF>Msg_u8</SW-CODE-SYNTAX-REF>
				  <SW-COMPU-METHOD-REF>OneToOne</SW-COMPU-METHOD-REF>
				  <SW-IMPL-POLICY>MESSAGE</SW-IMPL-POLICY>
				</SW-DATA-DEF-PROPS>
			 </SW-VARIABLE>
ATS_PAVAST_0_2_B
}
if ($SpcTmrEleCount > 0)
	{
$ats_Sw_Class_Instance .= <<"ATS_PAVAST_0_2_C";
				 <SW-VARIABLE>
				<SHORT-NAME>ATS_stMonTimeLimitSpc</SHORT-NAME>
				<CATEGORY>VALUE</CATEGORY>
				<SW-ARRAYSIZE>
				  <VF>$SpcTmrEleCount</VF>
				</SW-ARRAYSIZE>
				<SW-DATA-DEF-PROPS>
				  <SW-ADDR-METHOD-REF>intRam</SW-ADDR-METHOD-REF>
				  <SW-BASE-TYPE-REF>uint8</SW-BASE-TYPE-REF>
				  <SW-CALIBRATION-ACCESS>READ-ONLY</SW-CALIBRATION-ACCESS>
				  <SW-CODE-SYNTAX-REF>NoAlloc</SW-CODE-SYNTAX-REF>
				  <SW-COMPU-METHOD-REF>OneToOne</SW-COMPU-METHOD-REF>
				  <SW-IMPL-POLICY>STANDARD</SW-IMPL-POLICY>
				</SW-DATA-DEF-PROPS>
			 </SW-VARIABLE>
ATS_PAVAST_0_2_C
	}

$ats_Sw_Class_Instance .= <<"ATS_PAVAST_0_2_C";
     </SW-VARIABLES>
ATS_PAVAST_0_2_C
}
    if (($SpcTmrEleCount > 0)&&($platform ne "CVP"))
    {
$ats_Sw_Class_Instance .= <<"ATS_PAVAST_0_3";
		<SW-VARIABLES>
			 <SW-VARIABLE>
				<SHORT-NAME>ATS_stMonTimeLimitSpc</SHORT-NAME>
				<CATEGORY>VALUE</CATEGORY>
				<SW-ARRAYSIZE>
				  <VF>$SpcTmrEleCount</VF>
				</SW-ARRAYSIZE>
				<SW-DATA-DEF-PROPS>
				  <SW-ADDR-METHOD-REF>intRam</SW-ADDR-METHOD-REF>
				  <SW-BASE-TYPE-REF>uint8</SW-BASE-TYPE-REF>
				  <SW-CALIBRATION-ACCESS>READ-ONLY</SW-CALIBRATION-ACCESS>
				  <SW-CODE-SYNTAX-REF>NoAlloc</SW-CODE-SYNTAX-REF>
				  <SW-COMPU-METHOD-REF>OneToOne</SW-COMPU-METHOD-REF>
				  <SW-IMPL-POLICY>STANDARD</SW-IMPL-POLICY>
				</SW-DATA-DEF-PROPS>
			 </SW-VARIABLE>
		</SW-VARIABLES>
ATS_PAVAST_0_3
    }

#---------------------   S W   C a l i b r a t i o n   P a r a m e t e r s   ------------------------#


	# global configuration VT or V and VT (global tags) mixed or CVP project with RCC (RCC calibration)
	# if any of these two condition is true then atleast one calibration param must be generated

	if((($ats_config_h{type} eq "VT" ) || ($ats_config_h{type} eq "V_VT_MIXED"))||(($platform eq "CVP")&&($ats_rcc_enable_s eq "TRUE")))
    {
$ats_Sw_Class_Instance .= <<"ATS_PAVAST_1a";
        <SW-CALPRMS>
ATS_PAVAST_1a
	#global tags
    if(($ats_config_h{type} eq "VT" ) || ($ats_config_h{type} eq "V_VT_MIXED"))
    {
$ats_Sw_Class_Instance .= <<"ATS_PAVAST_1";
          <SW-CALPRM>
            <SHORT-NAME>ATS_TstDemMaxEngN_C</SHORT-NAME>
            <CATEGORY>VALUE</CATEGORY>
            <SW-DATA-DEF-PROPS>
              <SW-ADDR-METHOD-REF>dir</SW-ADDR-METHOD-REF>
              <SW-BASE-TYPE-REF>uint8</SW-BASE-TYPE-REF>
              <SW-CALIBRATION-ACCESS>READ-WRITE</SW-CALIBRATION-ACCESS>
              <SW-CODE-SYNTAX-REF>Val_Wu8</SW-CODE-SYNTAX-REF>
              <SW-COMPU-METHOD-REF>EngN_LRes</SW-COMPU-METHOD-REF>
              <SW-RECORD-LAYOUT-REF>Val_Wu8</SW-RECORD-LAYOUT-REF>
            </SW-DATA-DEF-PROPS>
          </SW-CALPRM>
          <SW-CALPRM>
            <SHORT-NAME>ATS_tiTstDemHeal_C</SHORT-NAME>
            <CATEGORY>VALUE</CATEGORY>
            <SW-DATA-DEF-PROPS>
              <SW-ADDR-METHOD-REF>dir</SW-ADDR-METHOD-REF>
              <SW-BASE-TYPE-REF>uint16</SW-BASE-TYPE-REF>
              <SW-CALIBRATION-ACCESS>READ-WRITE</SW-CALIBRATION-ACCESS>
              <SW-CODE-SYNTAX-REF>Val_Wu16</SW-CODE-SYNTAX-REF>
              <SW-COMPU-METHOD-REF>Time_s</SW-COMPU-METHOD-REF>
              <SW-RECORD-LAYOUT-REF>Val_Wu16</SW-RECORD-LAYOUT-REF>
            </SW-DATA-DEF-PROPS>
          </SW-CALPRM>
          <SW-CALPRM>
            <SHORT-NAME>ATS_tiTstDemMax_C</SHORT-NAME>
            <CATEGORY>VALUE</CATEGORY>
            <SW-DATA-DEF-PROPS>
              <SW-ADDR-METHOD-REF>dir</SW-ADDR-METHOD-REF>
              <SW-BASE-TYPE-REF>uint16</SW-BASE-TYPE-REF>
              <SW-CALIBRATION-ACCESS>READ-WRITE</SW-CALIBRATION-ACCESS>
              <SW-CODE-SYNTAX-REF>Val_Wu16</SW-CODE-SYNTAX-REF>
              <SW-COMPU-METHOD-REF>Time_s</SW-COMPU-METHOD-REF>
              <SW-RECORD-LAYOUT-REF>Val_Wu16</SW-RECORD-LAYOUT-REF>
            </SW-DATA-DEF-PROPS>
          </SW-CALPRM>
          <SW-CALPRM>
            <SHORT-NAME>ATS_TstDemMaxVSSCDV_C</SHORT-NAME>
            <CATEGORY>VALUE</CATEGORY>
            <SW-DATA-DEF-PROPS>
              <SW-ADDR-METHOD-REF>dir</SW-ADDR-METHOD-REF>
              <SW-BASE-TYPE-REF>sint16</SW-BASE-TYPE-REF>
              <SW-CALIBRATION-ACCESS>READ-WRITE</SW-CALIBRATION-ACCESS>
              <SW-CODE-SYNTAX-REF>Val_Ws16</SW-CODE-SYNTAX-REF>
              <SW-COMPU-METHOD-REF>Vel</SW-COMPU-METHOD-REF>
              <SW-RECORD-LAYOUT-REF>Val_Ws16</SW-RECORD-LAYOUT-REF>
            </SW-DATA-DEF-PROPS>
          </SW-CALPRM>
          <SW-CALPRM>
            <SHORT-NAME>ATS_TmrBehaviour_C</SHORT-NAME>
            <CATEGORY>VALUE</CATEGORY>
            <SW-DATA-DEF-PROPS>
              <SW-ADDR-METHOD-REF>dir</SW-ADDR-METHOD-REF>
              <SW-BASE-TYPE-REF>uint8</SW-BASE-TYPE-REF>
              <SW-CALIBRATION-ACCESS>READ-WRITE</SW-CALIBRATION-ACCESS>
              <SW-CODE-SYNTAX-REF>Val_Wu8</SW-CODE-SYNTAX-REF>
              <SW-COMPU-METHOD-REF>OneToOne</SW-COMPU-METHOD-REF>
              <SW-RECORD-LAYOUT-REF>Val_Wu8</SW-RECORD-LAYOUT-REF>
            </SW-DATA-DEF-PROPS>
          </SW-CALPRM>
          <SW-CALPRM>
            <SHORT-NAME>ATS_Standby_Disabled_C</SHORT-NAME>
            <CATEGORY>VALUE</CATEGORY>
            <SW-DATA-DEF-PROPS>
              <SW-ADDR-METHOD-REF>dir</SW-ADDR-METHOD-REF>
              <SW-BASE-TYPE-REF>uint8</SW-BASE-TYPE-REF>
              <SW-CALIBRATION-ACCESS>READ-WRITE</SW-CALIBRATION-ACCESS>
              <SW-CODE-SYNTAX-REF>Val_Wu8</SW-CODE-SYNTAX-REF>
              <SW-COMPU-METHOD-REF>OneToOne</SW-COMPU-METHOD-REF>
              <SW-RECORD-LAYOUT-REF>Val_Wu8</SW-RECORD-LAYOUT-REF>
            </SW-DATA-DEF-PROPS>
          </SW-CALPRM>

ATS_PAVAST_1
    }
	# RCC calibration
	if (($platform eq "CVP")&&($ats_rcc_enable_s eq "TRUE"))
	{
 $ats_Sw_Class_Instance .= <<"ATS_PAVAST_1b";
		 <SW-CALPRM>
			<SHORT-NAME>ATS_stRCCToolOn_C</SHORT-NAME>
			<CATEGORY>VALUE</CATEGORY>
			<SW-DATA-DEF-PROPS>
			  <SW-ADDR-METHOD-REF>dir</SW-ADDR-METHOD-REF>
			  <SW-BASE-TYPE-REF>uint8</SW-BASE-TYPE-REF>
			  <SW-CALIBRATION-ACCESS>READ-WRITE</SW-CALIBRATION-ACCESS>
			  <SW-CODE-SYNTAX-REF>Val_Wu8</SW-CODE-SYNTAX-REF>
			  <SW-COMPU-METHOD-REF>OneToOne</SW-COMPU-METHOD-REF>
			  <SW-DATA-CONSTR-REF>ATS_stRCCToolOn_C_CNS</SW-DATA-CONSTR-REF>
			  <SW-RECORD-LAYOUT-REF>Val_Wu8</SW-RECORD-LAYOUT-REF>
			</SW-DATA-DEF-PROPS>
		 </SW-CALPRM>
ATS_PAVAST_1b
	}
$ats_Sw_Class_Instance .= <<"ATS_PAVAST_1c";
        </SW-CALPRMS>
ATS_PAVAST_1c
    }

#--------------------------   S W   S Y S T E M C O N S T S ---------------------------------#

$ats_Sw_Class_Instance .= <<"ATS_PAVAST_1B";
        <SW-SYSTEMCONSTS>
ATS_PAVAST_1B

if($ats_num_sysconst_s > 0)
{
    foreach $loop (sort keys %{$valid_ats_element_name_ptr})
    {
        my $tmp_loop = Convert_Name($loop,$platform);

        if($valid_ats_element_name_ptr->{$loop}->{type} eq "V")
        {
            my $digital_pwm;

            if(exists($valid_ats_element_name_ptr->{$loop}->{ATS_COMPU_METHOD}) &&
               ($valid_ats_element_name_ptr->{$loop}->{ATS_COMPU_METHOD} ne "Compu Method not defined"))
            {
                $digital_pwm = $valid_ats_element_name_ptr->{$loop}->{ATS_COMPU_METHOD};
            }
            else
            {
                if(lc($valid_ats_element_name_ptr->{$loop}->{ATS_CLASS}) eq "digital")
                {
                    $digital_pwm = "OneToOne";
                    $valid_ats_element_name_ptr->{$loop}->{ATS_COMPU_METHOD} = "OneToOne";
                }
                elsif(lc($valid_ats_element_name_ptr->{$loop}->{ATS_CLASS}) eq "analogue")
                {
                    $digital_pwm = "Prc";
                    $valid_ats_element_name_ptr->{$loop}->{ATS_COMPU_METHOD} = "Prc";
                }
                elsif($loop =~ m/.*_O_D_.*/)
                {
                    $digital_pwm = "OneToOne";
                    $valid_ats_element_name_ptr->{$loop}->{ATS_COMPU_METHOD} = "OneToOne";
                }
                elsif($loop =~ m/.*_O_P_.*/)
                {
                    $digital_pwm = "Prc";
                    $valid_ats_element_name_ptr->{$loop}->{ATS_COMPU_METHOD} = "Prc";
                }
                else
                {
                    $digital_pwm = "OneToOne";
                    $valid_ats_element_name_ptr->{$loop}->{ATS_COMPU_METHOD} = "OneToOne";
                }
            }



            if($valid_ats_element_name_ptr->{$loop}->{ATS_SYS_CONST_GEN} eq "TRUE")
            {
$ats_Sw_Class_Instance .= <<"ATS_PAVAST_1C";
          <SW-SYSTEMCONST>
ATS_PAVAST_1C
$ats_Sw_Class_Instance .= "       <SHORT-NAME>" . $loop . "_LimTypeMsk</SHORT-NAME>";
$ats_Sw_Class_Instance .= <<"ATS_PAVAST_1C_a";
            <CATEGORY>FIXED</CATEGORY>
            <ADMIN-DATA>
              <DOC-REVISIONS>
                <DOC-REVISION></DOC-REVISION>
              </DOC-REVISIONS>
            </ADMIN-DATA>
            <SW-VALUES-PHYS>
              <VF>$valid_ats_element_name_ptr->{$loop}->{ATS_LIMIT_TYPE_MASK}</VF>
            </SW-VALUES-PHYS>
            <SW-DATA-DEF-PROPS>
              <SW-BASE-TYPE-REF>SLONG</SW-BASE-TYPE-REF>
              <SW-CALIBRATION-ACCESS>NOT-ACCESSIBLE</SW-CALIBRATION-ACCESS>
              <SW-COMPU-METHOD-REF>OneToOne</SW-COMPU-METHOD-REF>
            </SW-DATA-DEF-PROPS>
          </SW-SYSTEMCONST>
          <SW-SYSTEMCONST>
ATS_PAVAST_1C_a
$ats_Sw_Class_Instance .= "       <SHORT-NAME>" . $loop . "_CnvNorm</SHORT-NAME>";
$ats_Sw_Class_Instance .= <<"ATS_PAVAST_1C_b";
            <CATEGORY>FIXED</CATEGORY>
            <ADMIN-DATA>
              <DOC-REVISIONS>
                <DOC-REVISION></DOC-REVISION>
              </DOC-REVISIONS>
            </ADMIN-DATA>
            <SW-VALUES-PHYS>
              <VF>$valid_ats_element_name_ptr->{$loop}->{ATS_CONV_NORM}</VF>
            </SW-VALUES-PHYS>
            <SW-DATA-DEF-PROPS>
              <SW-BASE-TYPE-REF>SLONG</SW-BASE-TYPE-REF>
              <SW-CALIBRATION-ACCESS>NOT-ACCESSIBLE</SW-CALIBRATION-ACCESS>
              <SW-COMPU-METHOD-REF>OneToOne</SW-COMPU-METHOD-REF>
            </SW-DATA-DEF-PROPS>
          </SW-SYSTEMCONST>
          <SW-SYSTEMCONST>
ATS_PAVAST_1C_b
$ats_Sw_Class_Instance .= "       <SHORT-NAME>" . $loop . "_LowLim</SHORT-NAME>";
$ats_Sw_Class_Instance .= <<"ATS_PAVAST_1C_c";
            <CATEGORY>FIXED</CATEGORY>
            <ADMIN-DATA>
              <DOC-REVISIONS>
                <DOC-REVISION></DOC-REVISION>
              </DOC-REVISIONS>
            </ADMIN-DATA>
            <SW-VALUES-PHYS>
              <VF>$valid_ats_element_name_ptr->{$loop}->{ATS_LOWER_LIMIT}</VF>
            </SW-VALUES-PHYS>
            <SW-DATA-DEF-PROPS>
              <SW-BASE-TYPE-REF>SLONG</SW-BASE-TYPE-REF>
              <SW-CALIBRATION-ACCESS>NOT-ACCESSIBLE</SW-CALIBRATION-ACCESS>
              <SW-COMPU-METHOD-REF>$digital_pwm</SW-COMPU-METHOD-REF>
            </SW-DATA-DEF-PROPS>
          </SW-SYSTEMCONST>
          <SW-SYSTEMCONST>
ATS_PAVAST_1C_c
$ats_Sw_Class_Instance .= "       <SHORT-NAME>" . $loop . "_UpLim</SHORT-NAME>";
$ats_Sw_Class_Instance .= <<"ATS_PAVAST_1C_d";
            <CATEGORY>FIXED</CATEGORY>
            <ADMIN-DATA>
              <DOC-REVISIONS>
                <DOC-REVISION></DOC-REVISION>
              </DOC-REVISIONS>
            </ADMIN-DATA>
            <SW-VALUES-PHYS>
              <VF>$valid_ats_element_name_ptr->{$loop}->{ATS_UPPER_LIMIT}</VF>
            </SW-VALUES-PHYS>
            <SW-DATA-DEF-PROPS>
              <SW-BASE-TYPE-REF>SLONG</SW-BASE-TYPE-REF>
              <SW-CALIBRATION-ACCESS>NOT-ACCESSIBLE</SW-CALIBRATION-ACCESS>
              <SW-COMPU-METHOD-REF>$digital_pwm</SW-COMPU-METHOD-REF>
            </SW-DATA-DEF-PROPS>
          </SW-SYSTEMCONST>
          <SW-SYSTEMCONST>
ATS_PAVAST_1C_d
$ats_Sw_Class_Instance .= "       <SHORT-NAME>" . $loop . "_CnvFac</SHORT-NAME>";
$ats_Sw_Class_Instance .= <<"ATS_PAVAST_1C_e";
            <CATEGORY>FIXED</CATEGORY>
            <ADMIN-DATA>
              <DOC-REVISIONS>
                <DOC-REVISION></DOC-REVISION>
              </DOC-REVISIONS>
            </ADMIN-DATA>
            <SW-VALUES-PHYS>
              <VF>$valid_ats_element_name_ptr->{$loop}->{ATS_CONV_FACTOR}</VF>
            </SW-VALUES-PHYS>
            <SW-DATA-DEF-PROPS>
              <SW-BASE-TYPE-REF>SLONG</SW-BASE-TYPE-REF>
              <SW-CALIBRATION-ACCESS>NOT-ACCESSIBLE</SW-CALIBRATION-ACCESS>
              <SW-COMPU-METHOD-REF>OneToOne</SW-COMPU-METHOD-REF>
            </SW-DATA-DEF-PROPS>
          </SW-SYSTEMCONST>
          <SW-SYSTEMCONST>
ATS_PAVAST_1C_e
$ats_Sw_Class_Instance .= "       <SHORT-NAME>" . $loop . "_CnvOfs</SHORT-NAME>";
$ats_Sw_Class_Instance .= <<"ATS_PAVAST_1C_f";
            <CATEGORY>FIXED</CATEGORY>
            <ADMIN-DATA>
              <DOC-REVISIONS>
                <DOC-REVISION></DOC-REVISION>
              </DOC-REVISIONS>
            </ADMIN-DATA>
            <SW-VALUES-PHYS>
              <VF>$valid_ats_element_name_ptr->{$loop}->{ATS_CONV_OFFSET}</VF>
            </SW-VALUES-PHYS>
            <SW-DATA-DEF-PROPS>
              <SW-BASE-TYPE-REF>SLONG</SW-BASE-TYPE-REF>
              <SW-CALIBRATION-ACCESS>NOT-ACCESSIBLE</SW-CALIBRATION-ACCESS>
              <SW-COMPU-METHOD-REF>OneToOne</SW-COMPU-METHOD-REF>
            </SW-DATA-DEF-PROPS>
          </SW-SYSTEMCONST>
          <SW-SYSTEMCONST>
ATS_PAVAST_1C_f
$ats_Sw_Class_Instance .= "       <SHORT-NAME>" . $loop . "_StByDflt</SHORT-NAME>";
$ats_Sw_Class_Instance .= <<"ATS_PAVAST_1C_g";
            <CATEGORY>FIXED</CATEGORY>
            <ADMIN-DATA>
              <DOC-REVISIONS>
                <DOC-REVISION></DOC-REVISION>
              </DOC-REVISIONS>
            </ADMIN-DATA>
            <SW-VALUES-PHYS>
              <VF>$valid_ats_element_name_ptr->{$loop}->{ATS_STANDBY_DEFAULT_VALUE}</VF>
            </SW-VALUES-PHYS>
            <SW-DATA-DEF-PROPS>
              <SW-BASE-TYPE-REF>SLONG</SW-BASE-TYPE-REF>
              <SW-CALIBRATION-ACCESS>NOT-ACCESSIBLE</SW-CALIBRATION-ACCESS>
              <SW-COMPU-METHOD-REF>OneToOne</SW-COMPU-METHOD-REF>
            </SW-DATA-DEF-PROPS>
          </SW-SYSTEMCONST>
ATS_PAVAST_1C_g

				if($valid_ats_element_name_ptr->{$loop}->{ATS_SPC_TMR} eq "ENABLE")
				{
#To solve the problem of tags open and close in different configurations with specific timers
$ats_Sw_Class_Instance .= <<"ATS_PAVAST_1C_ha";
          <SW-SYSTEMCONST>
ATS_PAVAST_1C_ha
$ats_Sw_Class_Instance .= "       <SHORT-NAME>" . $loop . "_SpcThdTme</SHORT-NAME>";
$ats_Sw_Class_Instance .= <<"ATS_PAVAST_1C_h";
            <CATEGORY>FIXED</CATEGORY>
            <ADMIN-DATA>
              <DOC-REVISIONS>
                <DOC-REVISION></DOC-REVISION>
              </DOC-REVISIONS>
            </ADMIN-DATA>
            <SW-VALUES-PHYS>
              <VF>$valid_ats_element_name_ptr->{$loop}->{ATS_SPCTMR_THD_TIME}</VF>
            </SW-VALUES-PHYS>
            <SW-DATA-DEF-PROPS>
              <SW-BASE-TYPE-REF>SLONG</SW-BASE-TYPE-REF>
              <SW-CALIBRATION-ACCESS>NOT-ACCESSIBLE</SW-CALIBRATION-ACCESS>
              <SW-COMPU-METHOD-REF>Time_s</SW-COMPU-METHOD-REF>
            </SW-DATA-DEF-PROPS>
          </SW-SYSTEMCONST>
		  <SW-SYSTEMCONST>
ATS_PAVAST_1C_h
$ats_Sw_Class_Instance .= "       <SHORT-NAME>" . $loop . "_SpcTmrBehvr</SHORT-NAME>";
$ats_Sw_Class_Instance .= <<"ATS_PAVAST_1C_i";
            <CATEGORY>FIXED</CATEGORY>
            <ADMIN-DATA>
              <DOC-REVISIONS>
                <DOC-REVISION></DOC-REVISION>
              </DOC-REVISIONS>
            </ADMIN-DATA>
            <SW-VALUES-PHYS>
              <VF>$valid_ats_element_name_ptr->{$loop}->{ATS_SPCTMR_TMRBEHVR}</VF>
            </SW-VALUES-PHYS>
            <SW-DATA-DEF-PROPS>
              <SW-BASE-TYPE-REF>SLONG</SW-BASE-TYPE-REF>
              <SW-CALIBRATION-ACCESS>NOT-ACCESSIBLE</SW-CALIBRATION-ACCESS>
              <SW-COMPU-METHOD-REF>OneToOne</SW-COMPU-METHOD-REF>
            </SW-DATA-DEF-PROPS>
          </SW-SYSTEMCONST>
ATS_PAVAST_1C_i
				if($valid_ats_element_name_ptr->{$loop}->{ATS_SPCTMR_HEALING} eq "ENABLE")
				{
#order has been changed according to the structure elements order.
$ats_Sw_Class_Instance .= <<"ATS_PAVAST_1C_ha";
          <SW-SYSTEMCONST>
ATS_PAVAST_1C_ha
$ats_Sw_Class_Instance .= "       <SHORT-NAME>" . $loop . "_SpcHealTme</SHORT-NAME>";
$ats_Sw_Class_Instance .= <<"ATS_PAVAST_1C_i";
            <CATEGORY>FIXED</CATEGORY>
            <ADMIN-DATA>
              <DOC-REVISIONS>
                <DOC-REVISION></DOC-REVISION>
              </DOC-REVISIONS>
            </ADMIN-DATA>
            <SW-VALUES-PHYS>
              <VF>$valid_ats_element_name_ptr->{$loop}->{ATS_SPCTMR_HEALING_TIME}</VF>
            </SW-VALUES-PHYS>
            <SW-DATA-DEF-PROPS>
              <SW-BASE-TYPE-REF>SLONG</SW-BASE-TYPE-REF>
              <SW-CALIBRATION-ACCESS>NOT-ACCESSIBLE</SW-CALIBRATION-ACCESS>
              <SW-COMPU-METHOD-REF>Time_s</SW-COMPU-METHOD-REF>
            </SW-DATA-DEF-PROPS>
          </SW-SYSTEMCONST>
ATS_PAVAST_1C_i
				}
			}
        }
    }
	}
}
if($SpcTmrEleCount>0)
{
#dummy IDs removed
$ats_Sw_Class_Instance .= <<"ATS_PAVAST_1E";
			 <SW-SYSTEMCONST>
			 <SHORT-NAME>ATS_SPCTMR_SC</SHORT-NAME>
				<CATEGORY>STABLE</CATEGORY>
				<SW-VALUES-CODED>
				  <V>1</V>
				</SW-VALUES-CODED>
				<SW-DATA-DEF-PROPS>
				  <SW-BASE-TYPE-REF>bool</SW-BASE-TYPE-REF>
				  <SW-CALIBRATION-ACCESS>READ-ONLY</SW-CALIBRATION-ACCESS>
				  <SW-COMPU-METHOD-REF>OneToOne</SW-COMPU-METHOD-REF>
				</SW-DATA-DEF-PROPS>
			 </SW-SYSTEMCONST>
ATS_PAVAST_1E
}
else
{
#dummy IDs removed
$ats_Sw_Class_Instance .= <<"ATS_PAVAST_1F";
			 <SW-SYSTEMCONST><SHORT-NAME>ATS_SPCTMR_SC</SHORT-NAME>
				<CATEGORY>STABLE</CATEGORY>
				<SW-VALUES-CODED>
				  <V>0</V>
				</SW-VALUES-CODED>
				<SW-DATA-DEF-PROPS>
				  <SW-BASE-TYPE-REF>bool</SW-BASE-TYPE-REF>
				  <SW-CALIBRATION-ACCESS>READ-ONLY</SW-CALIBRATION-ACCESS>
				  <SW-COMPU-METHOD-REF>OneToOne</SW-COMPU-METHOD-REF>
				</SW-DATA-DEF-PROPS>
				</SW-SYSTEMCONST>

ATS_PAVAST_1F
}

if($platform eq "CVP")
{
$ats_Sw_Class_Instance .= <<"ATS_PAVAST_1F_a";
			 <SW-SYSTEMCONST>
			 <SHORT-NAME>ATS_RCCACT_SC</SHORT-NAME>
				<CATEGORY>STABLE</CATEGORY>
				<SW-VALUES-CODED>
				  <V>1</V>
				</SW-VALUES-CODED>
				<SW-DATA-DEF-PROPS>
				  <SW-BASE-TYPE-REF>bool</SW-BASE-TYPE-REF>
				  <SW-CALIBRATION-ACCESS>READ-ONLY</SW-CALIBRATION-ACCESS>
				  <SW-COMPU-METHOD-REF>OneToOne</SW-COMPU-METHOD-REF>
				</SW-DATA-DEF-PROPS>
			 </SW-SYSTEMCONST>

ATS_PAVAST_1F_a
}
else
{
$ats_Sw_Class_Instance .= <<"ATS_PAVAST_1F_b";
			 <SW-SYSTEMCONST>
			 <SHORT-NAME>ATS_RCCACT_SC</SHORT-NAME>
				<CATEGORY>STABLE</CATEGORY>
				<SW-VALUES-CODED>
				  <V>0</V>
				</SW-VALUES-CODED>
				<SW-DATA-DEF-PROPS>
				  <SW-BASE-TYPE-REF>bool</SW-BASE-TYPE-REF>
				  <SW-CALIBRATION-ACCESS>READ-ONLY</SW-CALIBRATION-ACCESS>
				  <SW-COMPU-METHOD-REF>OneToOne</SW-COMPU-METHOD-REF>
				</SW-DATA-DEF-PROPS>
			 </SW-SYSTEMCONST>

ATS_PAVAST_1F_b
}

if ($ats_rcc_enable_s eq "TRUE")
{
$ats_Sw_Class_Instance .= <<"ATS_PAVAST_1F_c";
<SW-SYSTEMCONST>
			 <SHORT-NAME>ATS_RCCSUPPORT</SHORT-NAME> 
				<CATEGORY>STABLE</CATEGORY> 
				<SW-VALUES-CODED>
				  <V>1</V>
				</SW-VALUES-CODED>  
				<SW-DATA-DEF-PROPS> 
				  <SW-BASE-TYPE-REF>bool</SW-BASE-TYPE-REF> 
				  <SW-CALIBRATION-ACCESS>READ-ONLY</SW-CALIBRATION-ACCESS> 
				  <SW-COMPU-METHOD-REF>OneToOne</SW-COMPU-METHOD-REF> 
				</SW-DATA-DEF-PROPS> 
			 </SW-SYSTEMCONST>
ATS_PAVAST_1F_c
			 
}
else
{
$ats_Sw_Class_Instance .= <<"ATS_PAVAST_1F_c";
<SW-SYSTEMCONST>
			 <SHORT-NAME>ATS_RCCSUPPORT</SHORT-NAME> 
				<CATEGORY>STABLE</CATEGORY> 
				<SW-VALUES-CODED>
				  <V>0</V>
				</SW-VALUES-CODED>  
				<SW-DATA-DEF-PROPS> 
				  <SW-BASE-TYPE-REF>bool</SW-BASE-TYPE-REF> 
				  <SW-CALIBRATION-ACCESS>READ-ONLY</SW-CALIBRATION-ACCESS> 
				  <SW-COMPU-METHOD-REF>OneToOne</SW-COMPU-METHOD-REF> 
				</SW-DATA-DEF-PROPS> 
			 </SW-SYSTEMCONST>
ATS_PAVAST_1F_c

}


$ats_Sw_Class_Instance .= <<"ATS_PAVAST_1G";
        </SW-SYSTEMCONSTS>
ATS_PAVAST_1G

## ENDE_KS

#--------------------------   S W   C l a s s   I n s t a n c e   ---------------------------------

$ats_Sw_Class_Instance .= <<"ATS_PAVAST_2";
          <SW-CLASS-INSTANCES>
ATS_PAVAST_2

    foreach $loop (sort keys %{$valid_ats_sensor_element_name_ptr})
    {
        my $tmp_loop = Convert_Name($loop,$platform);

        my $tmp_rcc_loop = Convert_RCC_Name($loop,$platform);

        if(($valid_ats_sensor_element_name_ptr->{$loop}->{type} eq "VT") ||
           ($valid_ats_sensor_element_name_ptr->{$loop}->{type} eq "V_VT_MIXED"))
        {
            my $digital_pwm;

            if(exists($valid_ats_sensor_element_name_ptr->{$loop}->{ATS_COMPU_METHOD}) &&
               ($valid_ats_sensor_element_name_ptr->{$loop}->{ATS_COMPU_METHOD} ne "Compu Method not defined"))
            {
                $digital_pwm = $valid_ats_sensor_element_name_ptr->{$loop}->{ATS_COMPU_METHOD};
            }
            else
            {
                if(lc($valid_ats_sensor_element_name_ptr->{$loop}->{ATS_CLASS}) eq "digital")
                {
                    $digital_pwm = "OneToOne";
                    $valid_ats_sensor_element_name_ptr->{$loop}->{ATS_COMPU_METHOD} = "OneToOne";
                }
                elsif(lc($valid_ats_sensor_element_name_ptr->{$loop}->{ATS_CLASS}) eq "analogue")
                {
                    $digital_pwm = "Prc";
                    $valid_ats_sensor_element_name_ptr->{$loop}->{ATS_COMPU_METHOD} = "Prc";
                }
                elsif($loop =~ m/.*_O_D_.*/)
                {
                    $digital_pwm = "OneToOne";
                    $valid_ats_sensor_element_name_ptr->{$loop}->{ATS_COMPU_METHOD} = "OneToOne";
                }
                elsif($loop =~ m/.*_O_P_.*/)
                {
                    $digital_pwm = "Prc";
                    $valid_ats_sensor_element_name_ptr->{$loop}->{ATS_COMPU_METHOD} = "Prc";
                }
                else
                {
                    $digital_pwm = "OneToOne";
                    $valid_ats_sensor_element_name_ptr->{$loop}->{ATS_COMPU_METHOD} = "OneToOne";
                }
            }
			if(uc($valid_ats_sensor_element_name_ptr->{$loop}->{ATS_SPC_TMR} eq "DISABLE")||($valid_ats_sensor_element_name_ptr->{$loop}->{ATS_SPC_TMR} eq ""))
			{
$ats_Sw_Class_Instance .= <<"ATS_PAVAST_2A";
       <SW-CLASS-INSTANCE>
                <SHORT-NAME>$tmp_loop</SHORT-NAME>
                <CATEGORY>STRUCTURE</CATEGORY>
                <SW-CLASS-REF>ATS_CfgData_s</SW-CLASS-REF>
                <SW-CLASS-ATTR-IMPL-REF>ATS_CfgData_s/ATS_CfgData_s_STANDARD</SW-CLASS-ATTR-IMPL-REF>
                <SW-CLASS-ATTR-INSTANCE-IMPL>
                  <SW-CALPRM-IMPLS>
                     <SW-CALPRM-IMPL>
                        <SW-CALPRM-PROTOTYPE-REF>ATS_CfgData_s/LimitTypeMsk_C</SW-CALPRM-PROTOTYPE-REF>
                        <SW-DATA-DEF-PROPS>
                          <SW-COMPU-METHOD-REF>OneToOne</SW-COMPU-METHOD-REF>
                        </SW-DATA-DEF-PROPS>
                     </SW-CALPRM-IMPL>
                     <SW-CALPRM-IMPL>
                        <SW-CALPRM-PROTOTYPE-REF>ATS_CfgData_s/CnvNorm_C</SW-CALPRM-PROTOTYPE-REF>
                        <SW-DATA-DEF-PROPS>
                          <SW-COMPU-METHOD-REF>OneToOne</SW-COMPU-METHOD-REF>
                        </SW-DATA-DEF-PROPS>
                     </SW-CALPRM-IMPL>
                     <SW-CALPRM-IMPL>
                        <SW-CALPRM-PROTOTYPE-REF>ATS_CfgData_s/LowLim_C</SW-CALPRM-PROTOTYPE-REF>
                        <SW-DATA-DEF-PROPS>
                          <SW-COMPU-METHOD-REF>$digital_pwm</SW-COMPU-METHOD-REF>
                        </SW-DATA-DEF-PROPS>
                     </SW-CALPRM-IMPL>
                     <SW-CALPRM-IMPL>
                        <SW-CALPRM-PROTOTYPE-REF>ATS_CfgData_s/UpLim_C</SW-CALPRM-PROTOTYPE-REF>
                        <SW-DATA-DEF-PROPS>
                          <SW-COMPU-METHOD-REF>$digital_pwm</SW-COMPU-METHOD-REF>
                        </SW-DATA-DEF-PROPS>
                     </SW-CALPRM-IMPL>
                     <SW-CALPRM-IMPL>
                        <SW-CALPRM-PROTOTYPE-REF>ATS_CfgData_s/CnvFac_C</SW-CALPRM-PROTOTYPE-REF>
                        <SW-DATA-DEF-PROPS>
                          <SW-COMPU-METHOD-REF>OneToOne</SW-COMPU-METHOD-REF>
                        </SW-DATA-DEF-PROPS>
                     </SW-CALPRM-IMPL>
                     <SW-CALPRM-IMPL>
                        <SW-CALPRM-PROTOTYPE-REF>ATS_CfgData_s/CnvOfs_C</SW-CALPRM-PROTOTYPE-REF>
                        <SW-DATA-DEF-PROPS>
                          <SW-COMPU-METHOD-REF>OneToOne</SW-COMPU-METHOD-REF>
                        </SW-DATA-DEF-PROPS>
                     </SW-CALPRM-IMPL>
                     <SW-CALPRM-IMPL>
                        <SW-CALPRM-PROTOTYPE-REF>ATS_CfgData_s/DfltVal_C</SW-CALPRM-PROTOTYPE-REF>
                        <SW-DATA-DEF-PROPS>
                          <SW-COMPU-METHOD-REF>OneToOne</SW-COMPU-METHOD-REF>
                        </SW-DATA-DEF-PROPS>
                     </SW-CALPRM-IMPL>
                  </SW-CALPRM-IMPLS>
                </SW-CLASS-ATTR-INSTANCE-IMPL>
             </SW-CLASS-INSTANCE>
ATS_PAVAST_2A
			}
			if((exists($valid_ats_sensor_element_name_ptr->{$loop}->{ATS_SPCTMR_HEALING}))&&
			(uc($valid_ats_sensor_element_name_ptr->{$loop}->{ATS_SPCTMR_HEALING} eq "DISABLE")||($valid_ats_sensor_element_name_ptr->{$loop}->{ATS_SPCTMR_HEALING} eq "")))
			{
			$ats_Sw_Class_Instance .= <<"ATS_PAVAST_2A_a";
			<SW-CLASS-INSTANCE>
                <SHORT-NAME>$tmp_loop</SHORT-NAME>
                <CATEGORY>STRUCTURE</CATEGORY>
                <SW-CLASS-REF>ATS_CfgDataSINT16TimerNoHeal_s</SW-CLASS-REF>
                <SW-CLASS-ATTR-IMPL-REF>ATS_CfgDataSINT16TimerNoHeal_s/ATS_CfgDataSINT16TimerNoHeal_s_STANDARD</SW-CLASS-ATTR-IMPL-REF>
                <SW-CLASS-ATTR-INSTANCE-IMPL>
                  <SW-CALPRM-IMPLS>
                     <SW-CALPRM-IMPL>
                        <SW-CALPRM-PROTOTYPE-REF>ATS_CfgDataSINT16TimerNoHeal_s/LimitTypeMsk_C</SW-CALPRM-PROTOTYPE-REF>
                        <SW-DATA-DEF-PROPS>
                          <SW-COMPU-METHOD-REF>OneToOne</SW-COMPU-METHOD-REF>
                        </SW-DATA-DEF-PROPS>
                     </SW-CALPRM-IMPL>
                     <SW-CALPRM-IMPL>
                        <SW-CALPRM-PROTOTYPE-REF>ATS_CfgDataSINT16TimerNoHeal_s/CnvNorm_C</SW-CALPRM-PROTOTYPE-REF>
                        <SW-DATA-DEF-PROPS>
                          <SW-COMPU-METHOD-REF>OneToOne</SW-COMPU-METHOD-REF>
                        </SW-DATA-DEF-PROPS>
                     </SW-CALPRM-IMPL>
                     <SW-CALPRM-IMPL>
                        <SW-CALPRM-PROTOTYPE-REF>ATS_CfgDataSINT16TimerNoHeal_s/LowLim_C</SW-CALPRM-PROTOTYPE-REF>
                        <SW-DATA-DEF-PROPS>
                          <SW-COMPU-METHOD-REF>$digital_pwm</SW-COMPU-METHOD-REF>
                        </SW-DATA-DEF-PROPS>
                     </SW-CALPRM-IMPL>
                     <SW-CALPRM-IMPL>
                        <SW-CALPRM-PROTOTYPE-REF>ATS_CfgDataSINT16TimerNoHeal_s/UpLim_C</SW-CALPRM-PROTOTYPE-REF>
                        <SW-DATA-DEF-PROPS>
                          <SW-COMPU-METHOD-REF>$digital_pwm</SW-COMPU-METHOD-REF>
                        </SW-DATA-DEF-PROPS>
                     </SW-CALPRM-IMPL>
                     <SW-CALPRM-IMPL>
                        <SW-CALPRM-PROTOTYPE-REF>ATS_CfgDataSINT16TimerNoHeal_s/CnvFac_C</SW-CALPRM-PROTOTYPE-REF>
                        <SW-DATA-DEF-PROPS>
                          <SW-COMPU-METHOD-REF>OneToOne</SW-COMPU-METHOD-REF>
                        </SW-DATA-DEF-PROPS>
                     </SW-CALPRM-IMPL>
                     <SW-CALPRM-IMPL>
                        <SW-CALPRM-PROTOTYPE-REF>ATS_CfgDataSINT16TimerNoHeal_s/CnvOfs_C</SW-CALPRM-PROTOTYPE-REF>
                        <SW-DATA-DEF-PROPS>
                          <SW-COMPU-METHOD-REF>OneToOne</SW-COMPU-METHOD-REF>
                        </SW-DATA-DEF-PROPS>
                     </SW-CALPRM-IMPL>
                     <SW-CALPRM-IMPL>
                        <SW-CALPRM-PROTOTYPE-REF>ATS_CfgDataSINT16TimerNoHeal_s/DfltVal_C</SW-CALPRM-PROTOTYPE-REF>
                        <SW-DATA-DEF-PROPS>
                          <SW-COMPU-METHOD-REF>OneToOne</SW-COMPU-METHOD-REF>
                        </SW-DATA-DEF-PROPS>
                     </SW-CALPRM-IMPL>
					 <SW-CALPRM-IMPL>
                        <SW-CALPRM-PROTOTYPE-REF>ATS_CfgDataSINT16TimerNoHeal_s/TmrThrshld_C</SW-CALPRM-PROTOTYPE-REF>
                        <SW-DATA-DEF-PROPS>
                          <SW-COMPU-METHOD-REF>Time_s</SW-COMPU-METHOD-REF>
                        </SW-DATA-DEF-PROPS>
                     </SW-CALPRM-IMPL>
					 <SW-CALPRM-IMPL>
                        <SW-CALPRM-PROTOTYPE-REF>ATS_CfgDataSINT16TimerNoHeal_s/TmrBehvr_C</SW-CALPRM-PROTOTYPE-REF>
                        <SW-DATA-DEF-PROPS>
                          <SW-COMPU-METHOD-REF>OneToOne</SW-COMPU-METHOD-REF>
                        </SW-DATA-DEF-PROPS>
                     </SW-CALPRM-IMPL>
                  </SW-CALPRM-IMPLS>
                </SW-CLASS-ATTR-INSTANCE-IMPL>
             </SW-CLASS-INSTANCE>
ATS_PAVAST_2A_a
			}
			if(uc($valid_ats_sensor_element_name_ptr->{$loop}->{ATS_SPCTMR_HEALING}) eq "ENABLE")
			{
$ats_Sw_Class_Instance .= <<"ATS_PAVAST_2A_b";
			<SW-CLASS-INSTANCE>
                <SHORT-NAME>$tmp_loop</SHORT-NAME>
                <CATEGORY>STRUCTURE</CATEGORY>
                <SW-CLASS-REF>ATS_CfgDataSINT16TimerHeal_s</SW-CLASS-REF>
                <SW-CLASS-ATTR-IMPL-REF>ATS_CfgDataSINT16TimerHeal_s/ATS_CfgDataSINT16TimerHeal_s_STANDARD</SW-CLASS-ATTR-IMPL-REF>
                <SW-CLASS-ATTR-INSTANCE-IMPL>
                  <SW-CALPRM-IMPLS>
                     <SW-CALPRM-IMPL>
                        <SW-CALPRM-PROTOTYPE-REF>ATS_CfgDataSINT16TimerHeal_s/LimitTypeMsk_C</SW-CALPRM-PROTOTYPE-REF>
                        <SW-DATA-DEF-PROPS>
                          <SW-COMPU-METHOD-REF>OneToOne</SW-COMPU-METHOD-REF>
                        </SW-DATA-DEF-PROPS>
                     </SW-CALPRM-IMPL>
                     <SW-CALPRM-IMPL>
                        <SW-CALPRM-PROTOTYPE-REF>ATS_CfgDataSINT16TimerHeal_s/CnvNorm_C</SW-CALPRM-PROTOTYPE-REF>
                        <SW-DATA-DEF-PROPS>
                          <SW-COMPU-METHOD-REF>OneToOne</SW-COMPU-METHOD-REF>
                        </SW-DATA-DEF-PROPS>
                     </SW-CALPRM-IMPL>
                     <SW-CALPRM-IMPL>
                        <SW-CALPRM-PROTOTYPE-REF>ATS_CfgDataSINT16TimerHeal_s/LowLim_C</SW-CALPRM-PROTOTYPE-REF>
                        <SW-DATA-DEF-PROPS>
                          <SW-COMPU-METHOD-REF>$digital_pwm</SW-COMPU-METHOD-REF>
                        </SW-DATA-DEF-PROPS>
                     </SW-CALPRM-IMPL>
                     <SW-CALPRM-IMPL>
                        <SW-CALPRM-PROTOTYPE-REF>ATS_CfgDataSINT16TimerHeal_s/UpLim_C</SW-CALPRM-PROTOTYPE-REF>
                        <SW-DATA-DEF-PROPS>
                          <SW-COMPU-METHOD-REF>$digital_pwm</SW-COMPU-METHOD-REF>
                        </SW-DATA-DEF-PROPS>
                     </SW-CALPRM-IMPL>
                     <SW-CALPRM-IMPL>
                        <SW-CALPRM-PROTOTYPE-REF>ATS_CfgDataSINT16TimerHeal_s/CnvFac_C</SW-CALPRM-PROTOTYPE-REF>
                        <SW-DATA-DEF-PROPS>
                          <SW-COMPU-METHOD-REF>OneToOne</SW-COMPU-METHOD-REF>
                        </SW-DATA-DEF-PROPS>
                     </SW-CALPRM-IMPL>
                     <SW-CALPRM-IMPL>
                        <SW-CALPRM-PROTOTYPE-REF>ATS_CfgDataSINT16TimerHeal_s/CnvOfs_C</SW-CALPRM-PROTOTYPE-REF>
                        <SW-DATA-DEF-PROPS>
                          <SW-COMPU-METHOD-REF>OneToOne</SW-COMPU-METHOD-REF>
                        </SW-DATA-DEF-PROPS>
                     </SW-CALPRM-IMPL>
                     <SW-CALPRM-IMPL>
                        <SW-CALPRM-PROTOTYPE-REF>ATS_CfgDataSINT16TimerHeal_s/DfltVal_C</SW-CALPRM-PROTOTYPE-REF>
                        <SW-DATA-DEF-PROPS>
                          <SW-COMPU-METHOD-REF>OneToOne</SW-COMPU-METHOD-REF>
                        </SW-DATA-DEF-PROPS>
                     </SW-CALPRM-IMPL>
					 <SW-CALPRM-IMPL>
                        <SW-CALPRM-PROTOTYPE-REF>ATS_CfgDataSINT16TimerHeal_s/TmrThrshld_C</SW-CALPRM-PROTOTYPE-REF>
                        <SW-DATA-DEF-PROPS>
                          <SW-COMPU-METHOD-REF>Time_s</SW-COMPU-METHOD-REF>
                        </SW-DATA-DEF-PROPS>
                     </SW-CALPRM-IMPL>
					 <SW-CALPRM-IMPL>
                        <SW-CALPRM-PROTOTYPE-REF>ATS_CfgDataSINT16TimerHeal_s/TmrBehvr_C</SW-CALPRM-PROTOTYPE-REF>
                        <SW-DATA-DEF-PROPS>
                          <SW-COMPU-METHOD-REF>OneToOne</SW-COMPU-METHOD-REF>
                        </SW-DATA-DEF-PROPS>
                     </SW-CALPRM-IMPL>
					 <SW-CALPRM-IMPL>
                        <SW-CALPRM-PROTOTYPE-REF>ATS_CfgDataSINT16TimerHeal_s/TmrHeal_C</SW-CALPRM-PROTOTYPE-REF>
                        <SW-DATA-DEF-PROPS>
                          <SW-COMPU-METHOD-REF>Time_s</SW-COMPU-METHOD-REF>
                        </SW-DATA-DEF-PROPS>
                     </SW-CALPRM-IMPL>
                  </SW-CALPRM-IMPLS>
                </SW-CLASS-ATTR-INSTANCE-IMPL>
             </SW-CLASS-INSTANCE>
ATS_PAVAST_2A_b
			}
        }

			if(($ats_rcc_enable_s eq "TRUE")&&($platform eq "CVP"))
			{
	$ats_Sw_Class_Instance .= <<"ATS_PAVAST_2C_a";
				 <SW-CLASS-INSTANCE ID="ID_SW-CLASS-INSTANCE2_$tmp_rcc_loop">
					<SHORT-NAME>$tmp_rcc_loop</SHORT-NAME>
					<CATEGORY>STRUCTURE</CATEGORY>
					<SW-CLASS-REF>ATS_RCCData_s</SW-CLASS-REF>
	<SW-CLASS-ATTR-IMPL-REF>ATS_RCCData_s/ATS_RCCData_s_STANDARD</SW-CLASS-ATTR-IMPL-REF>
					<SW-CLASS-ATTR-INSTANCE-IMPL>
					  <SW-CALPRM-IMPLS>
						 <SW-CALPRM-IMPL>
							<SW-CALPRM-PROTOTYPE-REF>ATS_RCCData_s/RCCEna_C</SW-CALPRM-PROTOTYPE-REF>
							<SW-DATA-DEF-PROPS>
							  <SW-COMPU-METHOD-REF>OneToOne</SW-COMPU-METHOD-REF>
							</SW-DATA-DEF-PROPS>
						 </SW-CALPRM-IMPL>
						 <SW-CALPRM-IMPL>
							<SW-CALPRM-PROTOTYPE-REF>ATS_RCCData_s/RCCVal_C</SW-CALPRM-PROTOTYPE-REF>
							<SW-DATA-DEF-PROPS>
							  <SW-COMPU-METHOD-REF>$valid_ats_sensor_element_name_ptr->{$loop}->{ATS_COMPU_METHOD}</SW-COMPU-METHOD-REF>
							</SW-DATA-DEF-PROPS>
						 </SW-CALPRM-IMPL>
					  </SW-CALPRM-IMPLS>
					</SW-CLASS-ATTR-INSTANCE-IMPL>
				 </SW-CLASS-INSTANCE>
ATS_PAVAST_2C_a

            }


        if(($ats_rcc_enable_s eq "TRUE")&&($platform eq "PCP"))
        {
$ats_Sw_Class_Instance .= <<"ATS_PAVAST_2C_b";
             <SW-CLASS-INSTANCE ID="ID_SW-CLASS-INSTANCE2_$tmp_rcc_loop">
                <SHORT-NAME>$tmp_rcc_loop</SHORT-NAME>
                <CATEGORY>STRUCTURE</CATEGORY>
                <SW-CLASS-REF>ATS_RCCData_s</SW-CLASS-REF>
<SW-CLASS-ATTR-IMPL-REF>ATS_RCCData_s/ATS_RCCData_s_STANDARD</SW-CLASS-ATTR-IMPL-REF>
                <SW-CLASS-ATTR-INSTANCE-IMPL>
                  <SW-CALPRM-IMPLS>
                     <SW-CALPRM-IMPL>
                        <SW-CALPRM-PROTOTYPE-REF>ATS_RCCData_s/RCCEna_C</SW-CALPRM-PROTOTYPE-REF>
                        <SW-DATA-DEF-PROPS>
                          <SW-COMPU-METHOD-REF>OneToOne</SW-COMPU-METHOD-REF>
                        </SW-DATA-DEF-PROPS>
                     </SW-CALPRM-IMPL>
                     <SW-CALPRM-IMPL>
                        <SW-CALPRM-PROTOTYPE-REF>ATS_RCCData_s/RCCVal_C</SW-CALPRM-PROTOTYPE-REF>
                        <SW-DATA-DEF-PROPS>
                          <SW-COMPU-METHOD-REF>$valid_ats_sensor_element_name_ptr->{$loop}->{ATS_COMPU_METHOD}</SW-COMPU-METHOD-REF>
                        </SW-DATA-DEF-PROPS>
                     </SW-CALPRM-IMPL>
                  </SW-CALPRM-IMPLS>
                </SW-CLASS-ATTR-INSTANCE-IMPL>
             </SW-CLASS-INSTANCE>
ATS_PAVAST_2C_b
        }

    }

    foreach $loop (sort keys %{$valid_ats_element_name_ptr})
    {
        my $tmp_loop = Convert_Name($loop,$platform);

        my $tmp_rcc_loop = Convert_RCC_Name($loop,$platform);

		my $condition = "FALSE";

		if($platform eq "PCP")
		{
			if(($valid_ats_element_name_ptr->{$loop}->{type} eq "VT") ||
           ($valid_ats_element_name_ptr->{$loop}->{type} eq "V_VT_MIXED") ||
           (($valid_ats_element_name_ptr->{$loop}->{type} eq "V")&&($ats_rcc_enable_s eq "TRUE")))
           {
		      $condition = "TRUE";
			}
		}
		if($platform eq "CVP")
		{
			if(($valid_ats_element_name_ptr->{$loop}->{type} eq "VT") ||
           ($valid_ats_element_name_ptr->{$loop}->{type} eq "V_VT_MIXED"))
			{
		      $condition = "TRUE";
			}
		}


			if($condition eq "TRUE")
			{
				my $digital_pwm;

            if(exists($valid_ats_element_name_ptr->{$loop}->{ATS_COMPU_METHOD}) &&
               ($valid_ats_element_name_ptr->{$loop}->{ATS_COMPU_METHOD} ne "Compu Method not defined"))
            {
                $digital_pwm = $valid_ats_element_name_ptr->{$loop}->{ATS_COMPU_METHOD};
            }
            else
            {
                if(lc($valid_ats_element_name_ptr->{$loop}->{ATS_CLASS}) eq "digital")
                {
                    $digital_pwm = "OneToOne";
                    $valid_ats_element_name_ptr->{$loop}->{ATS_COMPU_METHOD} = "OneToOne";
                }
                elsif(lc($valid_ats_element_name_ptr->{$loop}->{ATS_CLASS}) eq "analogue")
                {
                    $digital_pwm = "Prc";
                    $valid_ats_element_name_ptr->{$loop}->{ATS_COMPU_METHOD} = "Prc";
                }
                elsif($loop =~ m/.*_O_D_.*/)
                {
                    $digital_pwm = "OneToOne";
                    $valid_ats_element_name_ptr->{$loop}->{ATS_COMPU_METHOD} = "OneToOne";
                }
                elsif($loop =~ m/.*_O_P_.*/)
                {
                    $digital_pwm = "Prc";
                    $valid_ats_element_name_ptr->{$loop}->{ATS_COMPU_METHOD} = "Prc";
                }
                else
                {
                    $digital_pwm = "OneToOne";
                    $valid_ats_element_name_ptr->{$loop}->{ATS_COMPU_METHOD} = "OneToOne";
                }
            }

#--------------------------   S W   C l a s s   I n s t a n c e   ---------------------------------
#SINT16 Generic Timer
			if((uc($valid_ats_element_name_ptr->{$loop}->{ATS_DATA_TYPE}) eq "SINT16")&&
			((uc($valid_ats_element_name_ptr->{$loop}->{ATS_SPC_TMR}) eq "DISABLE")||(uc($valid_ats_element_name_ptr->{$loop}->{ATS_SPC_TMR}) eq "")))
			{
$ats_Sw_Class_Instance .= <<"ATS_PAVAST_3";
       <SW-CLASS-INSTANCE>
                <SHORT-NAME>$tmp_loop</SHORT-NAME>
                <CATEGORY>STRUCTURE</CATEGORY>
                <SW-CLASS-REF>ATS_CfgData_s</SW-CLASS-REF>
<SW-CLASS-ATTR-IMPL-REF>ATS_CfgData_s/ATS_CfgData_s_STANDARD</SW-CLASS-ATTR-IMPL-REF>
                <SW-CLASS-ATTR-INSTANCE-IMPL>
                  <SW-CALPRM-IMPLS>
                     <SW-CALPRM-IMPL>
                        <SW-CALPRM-PROTOTYPE-REF>ATS_CfgData_s/LimitTypeMsk_C</SW-CALPRM-PROTOTYPE-REF>
                        <SW-DATA-DEF-PROPS>
                          <SW-COMPU-METHOD-REF>OneToOne</SW-COMPU-METHOD-REF>
                        </SW-DATA-DEF-PROPS>
                     </SW-CALPRM-IMPL>
                     <SW-CALPRM-IMPL>
                        <SW-CALPRM-PROTOTYPE-REF>ATS_CfgData_s/CnvNorm_C</SW-CALPRM-PROTOTYPE-REF>
                        <SW-DATA-DEF-PROPS>
                          <SW-COMPU-METHOD-REF>OneToOne</SW-COMPU-METHOD-REF>
                        </SW-DATA-DEF-PROPS>
                     </SW-CALPRM-IMPL>
                     <SW-CALPRM-IMPL>
                        <SW-CALPRM-PROTOTYPE-REF>ATS_CfgData_s/LowLim_C</SW-CALPRM-PROTOTYPE-REF>
                        <SW-DATA-DEF-PROPS>
                          <SW-COMPU-METHOD-REF>$digital_pwm</SW-COMPU-METHOD-REF>
                        </SW-DATA-DEF-PROPS>
                     </SW-CALPRM-IMPL>
                     <SW-CALPRM-IMPL>
                        <SW-CALPRM-PROTOTYPE-REF>ATS_CfgData_s/UpLim_C</SW-CALPRM-PROTOTYPE-REF>
                        <SW-DATA-DEF-PROPS>
                          <SW-COMPU-METHOD-REF>$digital_pwm</SW-COMPU-METHOD-REF>
                        </SW-DATA-DEF-PROPS>
                     </SW-CALPRM-IMPL>
                     <SW-CALPRM-IMPL>
                        <SW-CALPRM-PROTOTYPE-REF>ATS_CfgData_s/CnvFac_C</SW-CALPRM-PROTOTYPE-REF>
                        <SW-DATA-DEF-PROPS>
                          <SW-COMPU-METHOD-REF>OneToOne</SW-COMPU-METHOD-REF>
                        </SW-DATA-DEF-PROPS>
                     </SW-CALPRM-IMPL>
                     <SW-CALPRM-IMPL>
                        <SW-CALPRM-PROTOTYPE-REF>ATS_CfgData_s/CnvOfs_C</SW-CALPRM-PROTOTYPE-REF>
                        <SW-DATA-DEF-PROPS>
                          <SW-COMPU-METHOD-REF>OneToOne</SW-COMPU-METHOD-REF>
                        </SW-DATA-DEF-PROPS>
                     </SW-CALPRM-IMPL>
                     <SW-CALPRM-IMPL>
                        <SW-CALPRM-PROTOTYPE-REF>ATS_CfgData_s/DfltVal_C</SW-CALPRM-PROTOTYPE-REF>
                        <SW-DATA-DEF-PROPS>
                          <SW-COMPU-METHOD-REF>OneToOne</SW-COMPU-METHOD-REF>
                        </SW-DATA-DEF-PROPS>
                     </SW-CALPRM-IMPL>
                  </SW-CALPRM-IMPLS>
                </SW-CLASS-ATTR-INSTANCE-IMPL>
             </SW-CLASS-INSTANCE>
ATS_PAVAST_3
			}
#SINT16 without healing
			if(exists($valid_ats_element_name_ptr->{$loop}->{ATS_SPCTMR_HEALING})&&(uc($valid_ats_element_name_ptr->{$loop}->{ATS_DATA_TYPE}) eq "SINT16"))
			{
				if(uc($valid_ats_element_name_ptr->{$loop}->{ATS_SPCTMR_HEALING} eq "DISABLE")||($valid_ats_element_name_ptr->{$loop}->{ATS_SPCTMR_HEALING} eq ""))
				{
$ats_Sw_Class_Instance .= <<"ATS_PAVAST_3_a";
       <SW-CLASS-INSTANCE>
                <SHORT-NAME>$tmp_loop</SHORT-NAME>
                <CATEGORY>STRUCTURE</CATEGORY>
                <SW-CLASS-REF>ATS_CfgDataSINT16TimerNoHeal_s</SW-CLASS-REF>
<SW-CLASS-ATTR-IMPL-REF>ATS_CfgDataSINT16TimerNoHeal_s/ATS_CfgDataSINT16TimerNoHeal_s_STANDARD</SW-CLASS-ATTR-IMPL-REF>
                <SW-CLASS-ATTR-INSTANCE-IMPL>
                  <SW-CALPRM-IMPLS>
                     <SW-CALPRM-IMPL>
                        <SW-CALPRM-PROTOTYPE-REF>ATS_CfgDataSINT16TimerNoHeal_s/LimitTypeMsk_C</SW-CALPRM-PROTOTYPE-REF>
                        <SW-DATA-DEF-PROPS>
                          <SW-COMPU-METHOD-REF>OneToOne</SW-COMPU-METHOD-REF>
                        </SW-DATA-DEF-PROPS>
                     </SW-CALPRM-IMPL>
                     <SW-CALPRM-IMPL>
                        <SW-CALPRM-PROTOTYPE-REF>ATS_CfgDataSINT16TimerNoHeal_s/CnvNorm_C</SW-CALPRM-PROTOTYPE-REF>
                        <SW-DATA-DEF-PROPS>
                          <SW-COMPU-METHOD-REF>OneToOne</SW-COMPU-METHOD-REF>
                        </SW-DATA-DEF-PROPS>
                     </SW-CALPRM-IMPL>
                     <SW-CALPRM-IMPL>
                        <SW-CALPRM-PROTOTYPE-REF>ATS_CfgDataSINT16TimerNoHeal_s/LowLim_C</SW-CALPRM-PROTOTYPE-REF>
                        <SW-DATA-DEF-PROPS>
                          <SW-COMPU-METHOD-REF>$digital_pwm</SW-COMPU-METHOD-REF>
                        </SW-DATA-DEF-PROPS>
                     </SW-CALPRM-IMPL>
                     <SW-CALPRM-IMPL>
                        <SW-CALPRM-PROTOTYPE-REF>ATS_CfgDataSINT16TimerNoHeal_s/UpLim_C</SW-CALPRM-PROTOTYPE-REF>
                        <SW-DATA-DEF-PROPS>
                          <SW-COMPU-METHOD-REF>$digital_pwm</SW-COMPU-METHOD-REF>
                        </SW-DATA-DEF-PROPS>
                     </SW-CALPRM-IMPL>
                     <SW-CALPRM-IMPL>
                        <SW-CALPRM-PROTOTYPE-REF>ATS_CfgDataSINT16TimerNoHeal_s/CnvFac_C</SW-CALPRM-PROTOTYPE-REF>
                        <SW-DATA-DEF-PROPS>
                          <SW-COMPU-METHOD-REF>OneToOne</SW-COMPU-METHOD-REF>
                        </SW-DATA-DEF-PROPS>
                     </SW-CALPRM-IMPL>
                     <SW-CALPRM-IMPL>
                        <SW-CALPRM-PROTOTYPE-REF>ATS_CfgDataSINT16TimerNoHeal_s/CnvOfs_C</SW-CALPRM-PROTOTYPE-REF>
                        <SW-DATA-DEF-PROPS>
                          <SW-COMPU-METHOD-REF>OneToOne</SW-COMPU-METHOD-REF>
                        </SW-DATA-DEF-PROPS>
                     </SW-CALPRM-IMPL>
                     <SW-CALPRM-IMPL>
                        <SW-CALPRM-PROTOTYPE-REF>ATS_CfgDataSINT16TimerNoHeal_s/DfltVal_C</SW-CALPRM-PROTOTYPE-REF>
                        <SW-DATA-DEF-PROPS>
                          <SW-COMPU-METHOD-REF>OneToOne</SW-COMPU-METHOD-REF>
                        </SW-DATA-DEF-PROPS>
                     </SW-CALPRM-IMPL>
					 <SW-CALPRM-IMPL>
                        <SW-CALPRM-PROTOTYPE-REF>ATS_CfgDataSINT16TimerNoHeal_s/TmrThrshld_C</SW-CALPRM-PROTOTYPE-REF>
                        <SW-DATA-DEF-PROPS>
                          <SW-COMPU-METHOD-REF>Time_s</SW-COMPU-METHOD-REF>
                        </SW-DATA-DEF-PROPS>
                     </SW-CALPRM-IMPL>
					 <SW-CALPRM-IMPL>
                        <SW-CALPRM-PROTOTYPE-REF>ATS_CfgDataSINT16TimerNoHeal_s/TmrBehvr_C</SW-CALPRM-PROTOTYPE-REF>
                        <SW-DATA-DEF-PROPS>
                          <SW-COMPU-METHOD-REF>OneToOne</SW-COMPU-METHOD-REF>
                        </SW-DATA-DEF-PROPS>
                     </SW-CALPRM-IMPL>
                  </SW-CALPRM-IMPLS>
                </SW-CLASS-ATTR-INSTANCE-IMPL>
             </SW-CLASS-INSTANCE>
ATS_PAVAST_3_a
				}
			}
#SINT16 with Healing
			if((uc($valid_ats_element_name_ptr->{$loop}->{ATS_DATA_TYPE}) eq "SINT16")&&(uc($valid_ats_element_name_ptr->{$loop}->{ATS_SPCTMR_HEALING}) eq "ENABLE"))
			{
$ats_Sw_Class_Instance .= <<"ATS_PAVAST_3_b";
			<SW-CLASS-INSTANCE>
                <SHORT-NAME>$tmp_loop</SHORT-NAME>
                <CATEGORY>STRUCTURE</CATEGORY>
                <SW-CLASS-REF>ATS_CfgDataSINT16TimerHeal_s</SW-CLASS-REF>
                <SW-CLASS-ATTR-IMPL-REF>ATS_CfgDataSINT16TimerHeal_s/ATS_CfgDataSINT16TimerHeal_s_STANDARD</SW-CLASS-ATTR-IMPL-REF>
                <SW-CLASS-ATTR-INSTANCE-IMPL>
                  <SW-CALPRM-IMPLS>
                     <SW-CALPRM-IMPL>
                        <SW-CALPRM-PROTOTYPE-REF>ATS_CfgDataSINT16TimerHeal_s/LimitTypeMsk_C</SW-CALPRM-PROTOTYPE-REF>
                        <SW-DATA-DEF-PROPS>
                          <SW-COMPU-METHOD-REF>OneToOne</SW-COMPU-METHOD-REF>
                        </SW-DATA-DEF-PROPS>
                     </SW-CALPRM-IMPL>
                     <SW-CALPRM-IMPL>
                        <SW-CALPRM-PROTOTYPE-REF>ATS_CfgDataSINT16TimerHeal_s/CnvNorm_C</SW-CALPRM-PROTOTYPE-REF>
                        <SW-DATA-DEF-PROPS>
                          <SW-COMPU-METHOD-REF>OneToOne</SW-COMPU-METHOD-REF>
                        </SW-DATA-DEF-PROPS>
                     </SW-CALPRM-IMPL>
                     <SW-CALPRM-IMPL>
                        <SW-CALPRM-PROTOTYPE-REF>ATS_CfgDataSINT16TimerHeal_s/LowLim_C</SW-CALPRM-PROTOTYPE-REF>
                        <SW-DATA-DEF-PROPS>
                          <SW-COMPU-METHOD-REF>$digital_pwm</SW-COMPU-METHOD-REF>
                        </SW-DATA-DEF-PROPS>
                     </SW-CALPRM-IMPL>
                     <SW-CALPRM-IMPL>
                        <SW-CALPRM-PROTOTYPE-REF>ATS_CfgDataSINT16TimerHeal_s/UpLim_C</SW-CALPRM-PROTOTYPE-REF>
                        <SW-DATA-DEF-PROPS>
                          <SW-COMPU-METHOD-REF>$digital_pwm</SW-COMPU-METHOD-REF>
                        </SW-DATA-DEF-PROPS>
                     </SW-CALPRM-IMPL>
                     <SW-CALPRM-IMPL>
                        <SW-CALPRM-PROTOTYPE-REF>ATS_CfgDataSINT16TimerHeal_s/CnvFac_C</SW-CALPRM-PROTOTYPE-REF>
                        <SW-DATA-DEF-PROPS>
                          <SW-COMPU-METHOD-REF>OneToOne</SW-COMPU-METHOD-REF>
                        </SW-DATA-DEF-PROPS>
                     </SW-CALPRM-IMPL>
                     <SW-CALPRM-IMPL>
                        <SW-CALPRM-PROTOTYPE-REF>ATS_CfgDataSINT16TimerHeal_s/CnvOfs_C</SW-CALPRM-PROTOTYPE-REF>
                        <SW-DATA-DEF-PROPS>
                          <SW-COMPU-METHOD-REF>OneToOne</SW-COMPU-METHOD-REF>
                        </SW-DATA-DEF-PROPS>
                     </SW-CALPRM-IMPL>
                     <SW-CALPRM-IMPL>
                        <SW-CALPRM-PROTOTYPE-REF>ATS_CfgDataSINT16TimerHeal_s/DfltVal_C</SW-CALPRM-PROTOTYPE-REF>
                        <SW-DATA-DEF-PROPS>
                          <SW-COMPU-METHOD-REF>OneToOne</SW-COMPU-METHOD-REF>
                        </SW-DATA-DEF-PROPS>
                     </SW-CALPRM-IMPL>
					 <SW-CALPRM-IMPL>
                        <SW-CALPRM-PROTOTYPE-REF>ATS_CfgDataSINT16TimerHeal_s/TmrThrshld_C</SW-CALPRM-PROTOTYPE-REF>
                        <SW-DATA-DEF-PROPS>
                          <SW-COMPU-METHOD-REF>Time_s</SW-COMPU-METHOD-REF>
                        </SW-DATA-DEF-PROPS>
                     </SW-CALPRM-IMPL>
					 <SW-CALPRM-IMPL>
                        <SW-CALPRM-PROTOTYPE-REF>ATS_CfgDataSINT16TimerHeal_s/TmrBehvr_C</SW-CALPRM-PROTOTYPE-REF>
                        <SW-DATA-DEF-PROPS>
                          <SW-COMPU-METHOD-REF>OneToOne</SW-COMPU-METHOD-REF>
                        </SW-DATA-DEF-PROPS>
                     </SW-CALPRM-IMPL>
					 <SW-CALPRM-IMPL>
                        <SW-CALPRM-PROTOTYPE-REF>ATS_CfgDataSINT16TimerHeal_s/TmrHeal_C</SW-CALPRM-PROTOTYPE-REF>
                        <SW-DATA-DEF-PROPS>
                          <SW-COMPU-METHOD-REF>Time_s</SW-COMPU-METHOD-REF>
                        </SW-DATA-DEF-PROPS>
                     </SW-CALPRM-IMPL>
                  </SW-CALPRM-IMPLS>
                </SW-CLASS-ATTR-INSTANCE-IMPL>
             </SW-CLASS-INSTANCE>
ATS_PAVAST_3_b
			}
#UINT16 Generic Timer
			if((uc($valid_ats_element_name_ptr->{$loop}->{ATS_DATA_TYPE}) eq "UINT16")&&
			((uc($valid_ats_element_name_ptr->{$loop}->{ATS_SPC_TMR}) eq "DISABLE")||(uc($valid_ats_element_name_ptr->{$loop}->{ATS_SPC_TMR}) eq "")))
			{
$ats_Sw_Class_Instance .= <<"ATS_PAVAST_3A";
       <SW-CLASS-INSTANCE>
                <SHORT-NAME>$tmp_loop</SHORT-NAME>
                <CATEGORY>STRUCTURE</CATEGORY>
                <SW-CLASS-REF>ATS_CfgDataUint16_s</SW-CLASS-REF>
<SW-CLASS-ATTR-IMPL-REF>ATS_CfgDataUint16_s/ATS_CfgDataUint16_s_STANDARD</SW-CLASS-ATTR-IMPL-REF>
                <SW-CLASS-ATTR-INSTANCE-IMPL>
                  <SW-CALPRM-IMPLS>
                     <SW-CALPRM-IMPL>
                        <SW-CALPRM-PROTOTYPE-REF>ATS_CfgDataUint16_s/LimitTypeMsk_C</SW-CALPRM-PROTOTYPE-REF>
                        <SW-DATA-DEF-PROPS>
                          <SW-COMPU-METHOD-REF>OneToOne</SW-COMPU-METHOD-REF>
                        </SW-DATA-DEF-PROPS>
                     </SW-CALPRM-IMPL>
                     <SW-CALPRM-IMPL>
                        <SW-CALPRM-PROTOTYPE-REF>ATS_CfgDataUint16_s/CnvNorm_C</SW-CALPRM-PROTOTYPE-REF>
                        <SW-DATA-DEF-PROPS>
                          <SW-COMPU-METHOD-REF>OneToOne</SW-COMPU-METHOD-REF>
                        </SW-DATA-DEF-PROPS>
                     </SW-CALPRM-IMPL>
                     <SW-CALPRM-IMPL>
                        <SW-CALPRM-PROTOTYPE-REF>ATS_CfgDataUint16_s/LowLim_C</SW-CALPRM-PROTOTYPE-REF>
                        <SW-DATA-DEF-PROPS>
                          <SW-COMPU-METHOD-REF>$digital_pwm</SW-COMPU-METHOD-REF>
                        </SW-DATA-DEF-PROPS>
                     </SW-CALPRM-IMPL>
                     <SW-CALPRM-IMPL>
                        <SW-CALPRM-PROTOTYPE-REF>ATS_CfgDataUint16_s/UpLim_C</SW-CALPRM-PROTOTYPE-REF>
                        <SW-DATA-DEF-PROPS>
                          <SW-COMPU-METHOD-REF>$digital_pwm</SW-COMPU-METHOD-REF>
                        </SW-DATA-DEF-PROPS>
                     </SW-CALPRM-IMPL>
                     <SW-CALPRM-IMPL>
                        <SW-CALPRM-PROTOTYPE-REF>ATS_CfgDataUint16_s/CnvFac_C</SW-CALPRM-PROTOTYPE-REF>
                        <SW-DATA-DEF-PROPS>
                          <SW-COMPU-METHOD-REF>OneToOne</SW-COMPU-METHOD-REF>
                        </SW-DATA-DEF-PROPS>
                     </SW-CALPRM-IMPL>
                     <SW-CALPRM-IMPL>
                        <SW-CALPRM-PROTOTYPE-REF>ATS_CfgDataUint16_s/CnvOfs_C</SW-CALPRM-PROTOTYPE-REF>
                        <SW-DATA-DEF-PROPS>
                          <SW-COMPU-METHOD-REF>OneToOne</SW-COMPU-METHOD-REF>
                        </SW-DATA-DEF-PROPS>
                     </SW-CALPRM-IMPL>
                     <SW-CALPRM-IMPL>
                        <SW-CALPRM-PROTOTYPE-REF>ATS_CfgDataUint16_s/DfltVal_C</SW-CALPRM-PROTOTYPE-REF>
                        <SW-DATA-DEF-PROPS>
                          <SW-COMPU-METHOD-REF>OneToOne</SW-COMPU-METHOD-REF>
                        </SW-DATA-DEF-PROPS>
                     </SW-CALPRM-IMPL>
                  </SW-CALPRM-IMPLS>
                </SW-CLASS-ATTR-INSTANCE-IMPL>
             </SW-CLASS-INSTANCE>
ATS_PAVAST_3A
			}
#UINT16 without healing
			if(exists($valid_ats_element_name_ptr->{$loop}->{ATS_SPCTMR_HEALING})&&(uc($valid_ats_element_name_ptr->{$loop}->{ATS_DATA_TYPE}) eq "UINT16"))
			{
				if(uc($valid_ats_element_name_ptr->{$loop}->{ATS_SPCTMR_HEALING} eq "DISABLE")||($valid_ats_element_name_ptr->{$loop}->{ATS_SPCTMR_HEALING} eq ""))
				{
$ats_Sw_Class_Instance .= <<"ATS_PAVAST_3A_a";
       <SW-CLASS-INSTANCE>
                <SHORT-NAME>$tmp_loop</SHORT-NAME>
                <CATEGORY>STRUCTURE</CATEGORY>
                <SW-CLASS-REF>ATS_CfgDataUINT16TimerNoHeal_s</SW-CLASS-REF>
<SW-CLASS-ATTR-IMPL-REF>ATS_CfgDataUINT16TimerNoHeal_s/ATS_CfgDataUINT16TimerNoHeal_s_STANDARD</SW-CLASS-ATTR-IMPL-REF>
                <SW-CLASS-ATTR-INSTANCE-IMPL>
                  <SW-CALPRM-IMPLS>
                     <SW-CALPRM-IMPL>
                        <SW-CALPRM-PROTOTYPE-REF>ATS_CfgDataUINT16TimerNoHeal_s/LimitTypeMsk_C</SW-CALPRM-PROTOTYPE-REF>
                        <SW-DATA-DEF-PROPS>
                          <SW-COMPU-METHOD-REF>OneToOne</SW-COMPU-METHOD-REF>
                        </SW-DATA-DEF-PROPS>
                     </SW-CALPRM-IMPL>
                     <SW-CALPRM-IMPL>
                        <SW-CALPRM-PROTOTYPE-REF>ATS_CfgDataUINT16TimerNoHeal_s/CnvNorm_C</SW-CALPRM-PROTOTYPE-REF>
                        <SW-DATA-DEF-PROPS>
                          <SW-COMPU-METHOD-REF>OneToOne</SW-COMPU-METHOD-REF>
                        </SW-DATA-DEF-PROPS>
                     </SW-CALPRM-IMPL>
                     <SW-CALPRM-IMPL>
                        <SW-CALPRM-PROTOTYPE-REF>ATS_CfgDataUINT16TimerNoHeal_s/LowLim_C</SW-CALPRM-PROTOTYPE-REF>
                        <SW-DATA-DEF-PROPS>
                          <SW-COMPU-METHOD-REF>$digital_pwm</SW-COMPU-METHOD-REF>
                        </SW-DATA-DEF-PROPS>
                     </SW-CALPRM-IMPL>
                     <SW-CALPRM-IMPL>
                        <SW-CALPRM-PROTOTYPE-REF>ATS_CfgDataUINT16TimerNoHeal_s/UpLim_C</SW-CALPRM-PROTOTYPE-REF>
                        <SW-DATA-DEF-PROPS>
                          <SW-COMPU-METHOD-REF>$digital_pwm</SW-COMPU-METHOD-REF>
                        </SW-DATA-DEF-PROPS>
                     </SW-CALPRM-IMPL>
                     <SW-CALPRM-IMPL>
                        <SW-CALPRM-PROTOTYPE-REF>ATS_CfgDataUINT16TimerNoHeal_s/CnvFac_C</SW-CALPRM-PROTOTYPE-REF>
                        <SW-DATA-DEF-PROPS>
                          <SW-COMPU-METHOD-REF>OneToOne</SW-COMPU-METHOD-REF>
                        </SW-DATA-DEF-PROPS>
                     </SW-CALPRM-IMPL>
                     <SW-CALPRM-IMPL>
                        <SW-CALPRM-PROTOTYPE-REF>ATS_CfgDataUINT16TimerNoHeal_s/CnvOfs_C</SW-CALPRM-PROTOTYPE-REF>
                        <SW-DATA-DEF-PROPS>
                          <SW-COMPU-METHOD-REF>OneToOne</SW-COMPU-METHOD-REF>
                        </SW-DATA-DEF-PROPS>
                     </SW-CALPRM-IMPL>
                     <SW-CALPRM-IMPL>
                        <SW-CALPRM-PROTOTYPE-REF>ATS_CfgDataUINT16TimerNoHeal_s/DfltVal_C</SW-CALPRM-PROTOTYPE-REF>
                        <SW-DATA-DEF-PROPS>
                          <SW-COMPU-METHOD-REF>OneToOne</SW-COMPU-METHOD-REF>
                        </SW-DATA-DEF-PROPS>
                     </SW-CALPRM-IMPL>
					 <SW-CALPRM-IMPL>
                        <SW-CALPRM-PROTOTYPE-REF>ATS_CfgDataUINT16TimerNoHeal_s/TmrThrshld_C</SW-CALPRM-PROTOTYPE-REF>
                        <SW-DATA-DEF-PROPS>
                          <SW-COMPU-METHOD-REF>Time_s</SW-COMPU-METHOD-REF>
                        </SW-DATA-DEF-PROPS>
                     </SW-CALPRM-IMPL>
					 <SW-CALPRM-IMPL>
                        <SW-CALPRM-PROTOTYPE-REF>ATS_CfgDataUINT16TimerNoHeal_s/TmrBehvr_C</SW-CALPRM-PROTOTYPE-REF>
                        <SW-DATA-DEF-PROPS>
                          <SW-COMPU-METHOD-REF>OneToOne</SW-COMPU-METHOD-REF>
                        </SW-DATA-DEF-PROPS>
                     </SW-CALPRM-IMPL>
                  </SW-CALPRM-IMPLS>
                </SW-CLASS-ATTR-INSTANCE-IMPL>
             </SW-CLASS-INSTANCE>
ATS_PAVAST_3A_a
				}
			}
#UINT16 with Healing
			if((uc($valid_ats_element_name_ptr->{$loop}->{ATS_DATA_TYPE}) eq "UINT16")&&(uc($valid_ats_element_name_ptr->{$loop}->{ATS_SPCTMR_HEALING}) eq "ENABLE"))
			{
$ats_Sw_Class_Instance .= <<"ATS_PAVAST_3A_b";
			<SW-CLASS-INSTANCE>
                <SHORT-NAME>$tmp_loop</SHORT-NAME>
                <CATEGORY>STRUCTURE</CATEGORY>
                <SW-CLASS-REF>ATS_CfgDataUINT16TimerHeal_s</SW-CLASS-REF>
                <SW-CLASS-ATTR-IMPL-REF>ATS_CfgDataUINT16TimerHeal_s/ATS_CfgDataUINT16TimerHeal_s_STANDARD</SW-CLASS-ATTR-IMPL-REF>
                <SW-CLASS-ATTR-INSTANCE-IMPL>
                  <SW-CALPRM-IMPLS>
                     <SW-CALPRM-IMPL>
                        <SW-CALPRM-PROTOTYPE-REF>ATS_CfgDataUINT16TimerHeal_s/LimitTypeMsk_C</SW-CALPRM-PROTOTYPE-REF>
                        <SW-DATA-DEF-PROPS>
                          <SW-COMPU-METHOD-REF>OneToOne</SW-COMPU-METHOD-REF>
                        </SW-DATA-DEF-PROPS>
                     </SW-CALPRM-IMPL>
                     <SW-CALPRM-IMPL>
                        <SW-CALPRM-PROTOTYPE-REF>ATS_CfgDataUINT16TimerHeal_s/CnvNorm_C</SW-CALPRM-PROTOTYPE-REF>
                        <SW-DATA-DEF-PROPS>
                          <SW-COMPU-METHOD-REF>OneToOne</SW-COMPU-METHOD-REF>
                        </SW-DATA-DEF-PROPS>
                     </SW-CALPRM-IMPL>
                     <SW-CALPRM-IMPL>
                        <SW-CALPRM-PROTOTYPE-REF>ATS_CfgDataUINT16TimerHeal_s/LowLim_C</SW-CALPRM-PROTOTYPE-REF>
                        <SW-DATA-DEF-PROPS>
                          <SW-COMPU-METHOD-REF>$digital_pwm</SW-COMPU-METHOD-REF>
                        </SW-DATA-DEF-PROPS>
                     </SW-CALPRM-IMPL>
                     <SW-CALPRM-IMPL>
                        <SW-CALPRM-PROTOTYPE-REF>ATS_CfgDataUINT16TimerHeal_s/UpLim_C</SW-CALPRM-PROTOTYPE-REF>
                        <SW-DATA-DEF-PROPS>
                          <SW-COMPU-METHOD-REF>$digital_pwm</SW-COMPU-METHOD-REF>
                        </SW-DATA-DEF-PROPS>
                     </SW-CALPRM-IMPL>
                     <SW-CALPRM-IMPL>
                        <SW-CALPRM-PROTOTYPE-REF>ATS_CfgDataUINT16TimerHeal_s/CnvFac_C</SW-CALPRM-PROTOTYPE-REF>
                        <SW-DATA-DEF-PROPS>
                          <SW-COMPU-METHOD-REF>OneToOne</SW-COMPU-METHOD-REF>
                        </SW-DATA-DEF-PROPS>
                     </SW-CALPRM-IMPL>
                     <SW-CALPRM-IMPL>
                        <SW-CALPRM-PROTOTYPE-REF>ATS_CfgDataUINT16TimerHeal_s/CnvOfs_C</SW-CALPRM-PROTOTYPE-REF>
                        <SW-DATA-DEF-PROPS>
                          <SW-COMPU-METHOD-REF>OneToOne</SW-COMPU-METHOD-REF>
                        </SW-DATA-DEF-PROPS>
                     </SW-CALPRM-IMPL>
                     <SW-CALPRM-IMPL>
                        <SW-CALPRM-PROTOTYPE-REF>ATS_CfgDataUINT16TimerHeal_s/DfltVal_C</SW-CALPRM-PROTOTYPE-REF>
                        <SW-DATA-DEF-PROPS>
                          <SW-COMPU-METHOD-REF>OneToOne</SW-COMPU-METHOD-REF>
                        </SW-DATA-DEF-PROPS>
                     </SW-CALPRM-IMPL>
					 <SW-CALPRM-IMPL>
                        <SW-CALPRM-PROTOTYPE-REF>ATS_CfgDataUINT16TimerHeal_s/TmrThrshld_C</SW-CALPRM-PROTOTYPE-REF>
                        <SW-DATA-DEF-PROPS>
                          <SW-COMPU-METHOD-REF>Time_s</SW-COMPU-METHOD-REF>
                        </SW-DATA-DEF-PROPS>
                     </SW-CALPRM-IMPL>
					 <SW-CALPRM-IMPL>
                        <SW-CALPRM-PROTOTYPE-REF>ATS_CfgDataUINT16TimerHeal_s/TmrBehvr_C</SW-CALPRM-PROTOTYPE-REF>
                        <SW-DATA-DEF-PROPS>
                          <SW-COMPU-METHOD-REF>OneToOne</SW-COMPU-METHOD-REF>
                        </SW-DATA-DEF-PROPS>
                     </SW-CALPRM-IMPL>
					 <SW-CALPRM-IMPL>
                        <SW-CALPRM-PROTOTYPE-REF>ATS_CfgDataUINT16TimerHeal_s/TmrHeal_C</SW-CALPRM-PROTOTYPE-REF>
                        <SW-DATA-DEF-PROPS>
                          <SW-COMPU-METHOD-REF>Time_s</SW-COMPU-METHOD-REF>
                        </SW-DATA-DEF-PROPS>
                     </SW-CALPRM-IMPL>
                  </SW-CALPRM-IMPLS>
                </SW-CLASS-ATTR-INSTANCE-IMPL>
             </SW-CLASS-INSTANCE>
ATS_PAVAST_3A_b
			}
			if(($ats_rcc_enable_s eq "TRUE")&&($platform eq "CVP"))
			{
$ats_Sw_Class_Instance .= <<"ATS_PAVAST_3B";
             <SW-CLASS-INSTANCE ID="ID_SW-CLASS-INSTANCE2_$tmp_rcc_loop">
                <SHORT-NAME>$tmp_rcc_loop</SHORT-NAME>
                <CATEGORY>STRUCTURE</CATEGORY>
                <SW-CLASS-REF>ATS_RCCData_s</SW-CLASS-REF>
<SW-CLASS-ATTR-IMPL-REF>ATS_RCCData_s/ATS_RCCData_s_STANDARD</SW-CLASS-ATTR-IMPL-REF>
                <SW-CLASS-ATTR-INSTANCE-IMPL>
                  <SW-CALPRM-IMPLS>
                     <SW-CALPRM-IMPL>
                        <SW-CALPRM-PROTOTYPE-REF>ATS_RCCData_s/RCCEna_C</SW-CALPRM-PROTOTYPE-REF>
                        <SW-DATA-DEF-PROPS>
                          <SW-COMPU-METHOD-REF>OneToOne</SW-COMPU-METHOD-REF>
                        </SW-DATA-DEF-PROPS>
                     </SW-CALPRM-IMPL>
                     <SW-CALPRM-IMPL>
                        <SW-CALPRM-PROTOTYPE-REF>ATS_RCCData_s/RCCVal_C</SW-CALPRM-PROTOTYPE-REF>
                        <SW-DATA-DEF-PROPS>
                          <SW-COMPU-METHOD-REF>$valid_ats_element_name_ptr->{$loop}->{ATS_COMPU_METHOD}</SW-COMPU-METHOD-REF>
                        </SW-DATA-DEF-PROPS>
                     </SW-CALPRM-IMPL>
                  </SW-CALPRM-IMPLS>
                </SW-CLASS-ATTR-INSTANCE-IMPL>
             </SW-CLASS-INSTANCE>
ATS_PAVAST_3B
			}
		    }
        if(($ats_rcc_enable_s eq "TRUE")&&($platform eq "PCP"))
        {
$ats_Sw_Class_Instance .= <<"ATS_PAVAST_3B_a";
             <SW-CLASS-INSTANCE ID="ID_SW-CLASS-INSTANCE2_$tmp_rcc_loop">
                <SHORT-NAME>$tmp_rcc_loop</SHORT-NAME>
                <CATEGORY>STRUCTURE</CATEGORY>
                <SW-CLASS-REF>ATS_RCCData_s</SW-CLASS-REF>
<SW-CLASS-ATTR-IMPL-REF>ATS_RCCData_s/ATS_RCCData_s_STANDARD</SW-CLASS-ATTR-IMPL-REF>
                <SW-CLASS-ATTR-INSTANCE-IMPL>
                  <SW-CALPRM-IMPLS>
                     <SW-CALPRM-IMPL>
                        <SW-CALPRM-PROTOTYPE-REF>ATS_RCCData_s/RCCEna_C</SW-CALPRM-PROTOTYPE-REF>
                        <SW-DATA-DEF-PROPS>
                          <SW-COMPU-METHOD-REF>OneToOne</SW-COMPU-METHOD-REF>
                        </SW-DATA-DEF-PROPS>
                     </SW-CALPRM-IMPL>
                     <SW-CALPRM-IMPL>
                        <SW-CALPRM-PROTOTYPE-REF>ATS_RCCData_s/RCCVal_C</SW-CALPRM-PROTOTYPE-REF>
                        <SW-DATA-DEF-PROPS>
                          <SW-COMPU-METHOD-REF>$valid_ats_element_name_ptr->{$loop}->{ATS_COMPU_METHOD}</SW-COMPU-METHOD-REF>
                        </SW-DATA-DEF-PROPS>
                     </SW-CALPRM-IMPL>
                  </SW-CALPRM-IMPLS>
                </SW-CLASS-ATTR-INSTANCE-IMPL>
             </SW-CLASS-INSTANCE>
ATS_PAVAST_3B_a
		}
	}
$ats_Sw_Class_Instance .= <<"ATS_PAVAST_4";
          </SW-CLASS-INSTANCES>
ATS_PAVAST_4

#--------------------------   S W   C O M P U   M E T H O D S   -----------------------------------
$ats_Sw_Class_Instance .= <<"ATS_PAVAST_4A";
          <SW-COMPU-METHODS>
          <SW-COMPU-METHOD>
            <SHORT-NAME>ATS_IDVerb</SHORT-NAME>
            <CATEGORY>TAB_VERB</CATEGORY>
            <SW-UNIT-REF>NO-UNIT</SW-UNIT-REF>
            <SW-COMPU-INTERNAL-TO-PHYS>
              <SW-COMPU-SCALES>
ATS_PAVAST_4A

$ats_Sw_Class_Instance .= <<"ATS_PAVAST_4B";
                <SW-COMPU-SCALE>
                  <LOWER-LIMIT INTERVAL-TYPE="CLOSED">0</LOWER-LIMIT>
                  <UPPER-LIMIT INTERVAL-TYPE="CLOSED">0</UPPER-LIMIT>
                  <SW-COMPU-CONST>
                    <VT>Default</VT>
                  </SW-COMPU-CONST>
                </SW-COMPU-SCALE>
ATS_PAVAST_4B

my $i_s = 0;

    # first loop Sensors without healing
    #=====================================
    foreach $loop (sort keys %{$valid_ats_sensor_element_name_ptr})
    {
		if(exists($valid_ats_sensor_element_name_ptr->{$loop}->{ATS_SPCTMR_HEALING}))
		{
			if(uc($valid_ats_sensor_element_name_ptr->{$loop}->{ATS_SPCTMR_HEALING} eq "DISABLE")||($valid_ats_sensor_element_name_ptr->{$loop}->{ATS_SPCTMR_HEALING} eq ""))
			{
				$i_s++;
				my $tmp_loop = Convert_Name($loop,$platform);

$ats_Sw_Class_Instance .= <<"ATS_PAVAST_4C1";
                <SW-COMPU-SCALE>
                  <LOWER-LIMIT INTERVAL-TYPE="CLOSED">$i_s</LOWER-LIMIT>
                  <UPPER-LIMIT INTERVAL-TYPE="CLOSED">$i_s</UPPER-LIMIT>
                  <SW-COMPU-CONST>
                    <VT>$tmp_loop</VT>
                  </SW-COMPU-CONST>
                </SW-COMPU-SCALE>
ATS_PAVAST_4C1
			}
		}
    }
	# Second loop SINT16 without healing
    #=====================================
	foreach $loop (sort keys %{$valid_ats_element_name_ptr})
    {
	if(exists($valid_ats_element_name_ptr->{$loop}->{ATS_SPCTMR_HEALING})&&(uc($valid_ats_element_name_ptr->{$loop}->{ATS_DATA_TYPE}) eq "SINT16"))
    	{
	    if(uc($valid_ats_element_name_ptr->{$loop}->{ATS_SPCTMR_HEALING} eq "DISABLE")||($valid_ats_element_name_ptr->{$loop}->{ATS_SPCTMR_HEALING} eq ""))
		{
			$i_s++;
			my $tmp_loop = Convert_Name($loop,$platform);

$ats_Sw_Class_Instance .= <<"ATS_PAVAST_4C1_a";
                <SW-COMPU-SCALE>
                  <LOWER-LIMIT INTERVAL-TYPE="CLOSED">$i_s</LOWER-LIMIT>
                  <UPPER-LIMIT INTERVAL-TYPE="CLOSED">$i_s</UPPER-LIMIT>
                  <SW-COMPU-CONST>
                    <VT>$tmp_loop</VT>
                  </SW-COMPU-CONST>
                </SW-COMPU-SCALE>
ATS_PAVAST_4C1_a
			}
		}
    }
	# third loop UINT16 without healing
    #=====================================
	foreach $loop (sort keys %{$valid_ats_element_name_ptr})
    {
		if(exists($valid_ats_element_name_ptr->{$loop}->{ATS_SPCTMR_HEALING})&&(uc($valid_ats_element_name_ptr->{$loop}->{ATS_DATA_TYPE}) eq "UINT16"))
    	{
			if(uc($valid_ats_element_name_ptr->{$loop}->{ATS_SPCTMR_HEALING} eq "DISABLE")||($valid_ats_element_name_ptr->{$loop}->{ATS_SPCTMR_HEALING} eq ""))
			{
				$i_s++;
				my $tmp_loop = Convert_Name($loop,$platform);

$ats_Sw_Class_Instance .= <<"ATS_PAVAST_4C1_a";
                <SW-COMPU-SCALE>
                  <LOWER-LIMIT INTERVAL-TYPE="CLOSED">$i_s</LOWER-LIMIT>
                  <UPPER-LIMIT INTERVAL-TYPE="CLOSED">$i_s</UPPER-LIMIT>
                  <SW-COMPU-CONST>
                    <VT>$tmp_loop</VT>
                  </SW-COMPU-CONST>
                </SW-COMPU-SCALE>
ATS_PAVAST_4C1_a
			}
		}
    }
	# fourth loop Sensors with healing
    #=====================================
	foreach $loop (sort keys %{$valid_ats_sensor_element_name_ptr})
    {
		if(uc($valid_ats_sensor_element_name_ptr->{$loop}->{ATS_SPCTMR_HEALING}) eq "ENABLE")
    	{
			$i_s++;
			my $tmp_loop = Convert_Name($loop,$platform);

$ats_Sw_Class_Instance .= <<"ATS_PAVAST_4C1_b";
                <SW-COMPU-SCALE>
                  <LOWER-LIMIT INTERVAL-TYPE="CLOSED">$i_s</LOWER-LIMIT>
                  <UPPER-LIMIT INTERVAL-TYPE="CLOSED">$i_s</UPPER-LIMIT>
                  <SW-COMPU-CONST>
                    <VT>$tmp_loop</VT>
                  </SW-COMPU-CONST>
                </SW-COMPU-SCALE>
ATS_PAVAST_4C1_b
		}
	}
	# fifth loop SINT16 with healing
    #================================
	foreach $loop (sort keys %{$valid_ats_element_name_ptr})
    {
		if((uc($valid_ats_element_name_ptr->{$loop}->{ATS_DATA_TYPE}) eq "SINT16")&&(uc($valid_ats_element_name_ptr->{$loop}->{ATS_SPCTMR_HEALING}) eq "ENABLE"))
    	{
			$i_s++;
			my $tmp_loop = Convert_Name($loop,$platform);

$ats_Sw_Class_Instance .= <<"ATS_PAVAST_4C1_c";
                <SW-COMPU-SCALE>
                  <LOWER-LIMIT INTERVAL-TYPE="CLOSED">$i_s</LOWER-LIMIT>
                  <UPPER-LIMIT INTERVAL-TYPE="CLOSED">$i_s</UPPER-LIMIT>
                  <SW-COMPU-CONST>
                    <VT>$tmp_loop</VT>
                  </SW-COMPU-CONST>
                </SW-COMPU-SCALE>
ATS_PAVAST_4C1_c
		}
	}
	# sixth loop UINT16 with healing
    #================================
	foreach $loop (sort keys %{$valid_ats_element_name_ptr})
    {
		if((uc($valid_ats_element_name_ptr->{$loop}->{ATS_DATA_TYPE}) eq "UINT16")&&(uc($valid_ats_element_name_ptr->{$loop}->{ATS_SPCTMR_HEALING}) eq "ENABLE"))
    	{
			$i_s++;
			my $tmp_loop = Convert_Name($loop,$platform);

$ats_Sw_Class_Instance .= <<"ATS_PAVAST_4C1_d";
                <SW-COMPU-SCALE>
                  <LOWER-LIMIT INTERVAL-TYPE="CLOSED">$i_s</LOWER-LIMIT>
                  <UPPER-LIMIT INTERVAL-TYPE="CLOSED">$i_s</UPPER-LIMIT>
                  <SW-COMPU-CONST>
                    <VT>$tmp_loop</VT>
                  </SW-COMPU-CONST>
                </SW-COMPU-SCALE>
ATS_PAVAST_4C1_d
		}
	}
	# seventh loop Sensors with healing
    #=====================================
	foreach $loop (sort keys %{$valid_ats_sensor_element_name_ptr})
    {
		if(uc($valid_ats_sensor_element_name_ptr->{$loop}->{ATS_SPC_TMR} eq "DISABLE")||($valid_ats_sensor_element_name_ptr->{$loop}->{ATS_SPC_TMR} eq ""))
		{
			$i_s++;
			my $tmp_loop = Convert_Name($loop,$platform);

$ats_Sw_Class_Instance .= <<"ATS_PAVAST_4C1_e";
                <SW-COMPU-SCALE>
                  <LOWER-LIMIT INTERVAL-TYPE="CLOSED">$i_s</LOWER-LIMIT>
                  <UPPER-LIMIT INTERVAL-TYPE="CLOSED">$i_s</UPPER-LIMIT>
                  <SW-COMPU-CONST>
                    <VT>$tmp_loop</VT>
                  </SW-COMPU-CONST>
                </SW-COMPU-SCALE>
ATS_PAVAST_4C1_e
		}
	}
    # eighth loop for sint16 values
    #==============================
    foreach $loop (sort keys %{$valid_ats_element_name_ptr})
    {
        if((uc($valid_ats_element_name_ptr->{$loop}->{ATS_DATA_TYPE}) eq "SINT16")&&
		((uc($valid_ats_element_name_ptr->{$loop}->{ATS_SPC_TMR}) eq "DISABLE")||(uc($valid_ats_element_name_ptr->{$loop}->{ATS_SPC_TMR}) eq "")))
        {
            $i_s++;
            my $tmp_loop = Convert_Name($loop,$platform);

$ats_Sw_Class_Instance .= <<"ATS_PAVAST_4C1_f";
                <SW-COMPU-SCALE>
                  <LOWER-LIMIT INTERVAL-TYPE="CLOSED">$i_s</LOWER-LIMIT>
                  <UPPER-LIMIT INTERVAL-TYPE="CLOSED">$i_s</UPPER-LIMIT>
                  <SW-COMPU-CONST>
                    <VT>$tmp_loop</VT>
                  </SW-COMPU-CONST>
                </SW-COMPU-SCALE>
ATS_PAVAST_4C1_f
        }
    }

    # ninth loop for uint16 values
    #=============================
    foreach $loop (sort keys %{$valid_ats_element_name_ptr})
    {
        if((uc($valid_ats_element_name_ptr->{$loop}->{ATS_DATA_TYPE}) eq "UINT16")&&
		((uc($valid_ats_element_name_ptr->{$loop}->{ATS_SPC_TMR}) eq "DISABLE")||(uc($valid_ats_element_name_ptr->{$loop}->{ATS_SPC_TMR}) eq "")))
        {
            $i_s++;
            my $tmp_loop = Convert_Name($loop,$platform);

$ats_Sw_Class_Instance .= <<"ATS_PAVAST_4C1_g";
                <SW-COMPU-SCALE>
                  <LOWER-LIMIT INTERVAL-TYPE="CLOSED">$i_s</LOWER-LIMIT>
                  <UPPER-LIMIT INTERVAL-TYPE="CLOSED">$i_s</UPPER-LIMIT>
                  <SW-COMPU-CONST>
                    <VT>$tmp_loop</VT>
                  </SW-COMPU-CONST>
                </SW-COMPU-SCALE>
ATS_PAVAST_4C1_g
        }
    }
$ats_Sw_Class_Instance .= <<"ATS_PAVAST_4D";
              </SW-COMPU-SCALES>
            </SW-COMPU-INTERNAL-TO-PHYS>
          </SW-COMPU-METHOD>
        </SW-COMPU-METHODS>
ATS_PAVAST_4D

#--------------------------   S W   D a t a   C o n s t r a i n t s   ---------------------------------#

if (($platform eq "CVP")&&($ats_rcc_enable_s eq "TRUE"))
{
$ats_Sw_Class_Instance .= <<"ATS_PAVAST_1H";
		  <SW-DATA-CONSTRS>
			 <SW-DATA-CONSTR ID="ID38252962986201">
				<SHORT-NAME>ATS_stRCCToolOn_C_CNS</SHORT-NAME>
				<SW-DATA-CONSTR-RULE>
				  <SW-INTERNAL-CONSTRS>
					 <LOWER-LIMIT INTERVAL-TYPE="CLOSED">0</LOWER-LIMIT>
					 <UPPER-LIMIT INTERVAL-TYPE="CLOSED">1</UPPER-LIMIT>
				  </SW-INTERNAL-CONSTRS>
				</SW-DATA-CONSTR-RULE>
			 </SW-DATA-CONSTR>
		  </SW-DATA-CONSTRS>
ATS_PAVAST_1H
}



#--------------------------   S W   S E R V I C E S   ----------------------------------------------
my $callback_defined = "FALSE";

$ats_Sw_Class_Instance .= <<"ATS_PAVAST_5a";
	       <SW-SERVICES>
			 <SW-SERVICE>
			  <SHORT-NAME>ATS_CallBackFunc_monitoring</SHORT-NAME>
				<CATEGORY>STANDARD</CATEGORY>
				<SW-SERVICE-RETURN>
				  <SW-DATA-DEF-PROPS>
					 <SW-BASE-TYPE-REF>void</SW-BASE-TYPE-REF>
				  </SW-DATA-DEF-PROPS>
				</SW-SERVICE-RETURN>
				<SW-SERVICE-ARGS>
				  <SW-SERVICE-ARG>
				    <SHORT-NAME>numActrID</SHORT-NAME>
					 <SW-DATA-DEF-PROPS>
						<SW-BASE-TYPE-REF>uint8</SW-BASE-TYPE-REF>
					 </SW-DATA-DEF-PROPS>
				  </SW-SERVICE-ARG>
				</SW-SERVICE-ARGS><SW-ACCESSED-SERVICES>
ATS_PAVAST_5a

if($ats_mcop_enable_s ne "FALSE")
{
for ($i=0;$i <= $ats_numOfElements_s;$i++)
    {
        if($ats_callback_func_array[$i] ne "NULL")
        {
		    my $index;
		    my $cbk = $ats_callback_func_array[$i];
			my $alreadyexsists = "FALSE";
			for($index=0;$index < $i;$index++)
			{
				if($ats_callback_func_array[$index] eq $cbk)
				{
					$alreadyexsists = "TRUE";
				}
			}
		    $callback_defined = "TRUE";
			if($alreadyexsists eq "FALSE")
			{
$ats_Sw_Class_Instance .= <<ATS_PAVAST_5A;
             <SW-ACCESSED-SERVICE>
					 <SW-SERVICE-REF>$ats_callback_func_array[$i]</SW-SERVICE-REF>
			 </SW-ACCESSED-SERVICE>
ATS_PAVAST_5A
			}
        }
	}
}
$ats_Sw_Class_Instance .= <<ATS_PAVAST_5B;
     </SW-ACCESSED-SERVICES>
	</SW-SERVICE>
ATS_PAVAST_5B
	if($ats_rcc_enable_s ne "TRUE")
	{
$ats_Sw_Class_Instance .= <<"ATS_PAVAST_5Ab";
       </SW-SERVICES>
ATS_PAVAST_5Ab
	}



    if($ats_rcc_enable_s eq "TRUE")
    {

		if($ats_mcop_enable_s eq "FALSE")
		{
$ats_Sw_Class_Instance .= <<ATS_PAVAST_5Aa;
		<SW-SERVICES>
ATS_PAVAST_5Aa
		}
$ats_Sw_Class_Instance .= <<"ATS_PAVAST_5A";
       <SW-SERVICE>
ATS_PAVAST_5A
        if($platform eq "PCP")
		{
$ats_Sw_Class_Instance .= <<"ATS_PAVAST_5A_a";
         <SHORT-NAME>ATS_RCC_Proc</SHORT-NAME>
         <CATEGORY>PROCESS</CATEGORY>
        <SW-SERVICE-RETURN>
          <SW-DATA-DEF-PROPS>
           <SW-BASE-TYPE-REF>void</SW-BASE-TYPE-REF>
          </SW-DATA-DEF-PROPS>
        </SW-SERVICE-RETURN>
        <SW-SERVICE-ARGS>
          <SW-SERVICE-ARG>
           <SW-DATA-DEF-PROPS>
            <SW-BASE-TYPE-REF>void</SW-BASE-TYPE-REF>
           </SW-DATA-DEF-PROPS>
          </SW-SERVICE-ARG>
        </SW-SERVICE-ARGS>
		</SW-SERVICE>

ATS_PAVAST_5A_a
        }
		if($platform eq "CVP")
		{
$ats_Sw_Class_Instance .= <<"ATS_PAVAST_5A_b";
         <SHORT-NAME>ATS_GetConfigByID</SHORT-NAME>
         <CATEGORY>STANDARD</CATEGORY>
       </SW-SERVICE>
       <SW-SERVICE>
         <SHORT-NAME>ATS_GetRCCConfigByID</SHORT-NAME>
         <CATEGORY>STANDARD</CATEGORY>
		</SW-SERVICE>
		<SW-SERVICE>
				<SHORT-NAME>ATS_RCC_Funk</SHORT-NAME>
				<CATEGORY>STANDARD</CATEGORY>
				<SW-SERVICE-RETURN>
				  <SW-DATA-DEF-PROPS>
					 <SW-BASE-TYPE-REF>uint8</SW-BASE-TYPE-REF>
				  </SW-DATA-DEF-PROPS>
				</SW-SERVICE-RETURN>
				<SW-SERVICE-ARGS>
				  <SW-SERVICE-ARG>
					 <SW-DATA-DEF-PROPS>
						<SW-BASE-TYPE-REF>uint8</SW-BASE-TYPE-REF>
					 </SW-DATA-DEF-PROPS>
				  </SW-SERVICE-ARG>
				</SW-SERVICE-ARGS>
				<SW-SERVICE-ACCESSED-ELEMENT-SETS>
				  <SW-SERVICE-ACCESSED-ELEMENT-SET>
					 <SW-ACCESSED-VARIABLES>
						<SW-ACCESSED-VARIABLE>
						  <SW-VARIABLE-REF-SYSCOND>
							 <SW-VARIABLE-REF>ATS_stRCC</SW-VARIABLE-REF>
							  <SW-SYSCOND>( <SW-SYSTEMCONST-CODED-REF>ATS_RCCACT_SC</SW-SYSTEMCONST-CODED-REF> ==1)&amp;&amp;( <SW-SYSTEMCONST-CODED-REF>ATS_RCCSUPPORT</SW-SYSTEMCONST-CODED-REF> ==1)</SW-SYSCOND> 
							  </SW-VARIABLE-REF-SYSCOND>
						  <SW-VARIABLE-USAGE>READ</SW-VARIABLE-USAGE>
						  <SW-VARIABLE-ACCESS-IMPL>OPTIMIZED</SW-VARIABLE-ACCESS-IMPL>
						</SW-ACCESSED-VARIABLE>
					 </SW-ACCESSED-VARIABLES>
				  </SW-SERVICE-ACCESSED-ELEMENT-SET>
				</SW-SERVICE-ACCESSED-ELEMENT-SETS>
			 </SW-SERVICE>
			 <SW-SERVICE>
				<SHORT-NAME>ATS_RCC_Proc</SHORT-NAME>
				<CATEGORY>PROCESS</CATEGORY>
				<SW-SERVICE-RETURN>
				  <SW-DATA-DEF-PROPS>
					 <SW-BASE-TYPE-REF>void</SW-BASE-TYPE-REF>
				  </SW-DATA-DEF-PROPS>
				</SW-SERVICE-RETURN>
				<SW-SERVICE-ARGS>
				  <SW-SERVICE-ARG>
					 <SW-DATA-DEF-PROPS>
						<SW-BASE-TYPE-REF>void</SW-BASE-TYPE-REF>
					 </SW-DATA-DEF-PROPS>
				  </SW-SERVICE-ARG>
				</SW-SERVICE-ARGS>
				<SW-SERVICE-ACCESSED-ELEMENT-SETS>
				  <SW-SERVICE-ACCESSED-ELEMENT-SET>
					 <SW-ACCESSED-VARIABLES>
						<SW-ACCESSED-VARIABLE>
						  <SW-VARIABLE-REF-SYSCOND>
							 <SW-VARIABLE-REF>ATS_stRCC</SW-VARIABLE-REF>
							 <SW-SYSCOND>( <SW-SYSTEMCONST-CODED-REF>ATS_RCCACT_SC</SW-SYSTEMCONST-CODED-REF> ==1)&amp;&amp;( <SW-SYSTEMCONST-CODED-REF>ATS_RCCSUPPORT</SW-SYSTEMCONST-CODED-REF> ==1)</SW-SYSCOND> 
							</SW-VARIABLE-REF-SYSCOND>
						  <SW-VARIABLE-USAGE>READWRITE</SW-VARIABLE-USAGE>
						  <SW-VARIABLE-ACCESS-IMPL>OPTIMIZED</SW-VARIABLE-ACCESS-IMPL>
						</SW-ACCESSED-VARIABLE>
					 </SW-ACCESSED-VARIABLES>
				  </SW-SERVICE-ACCESSED-ELEMENT-SET>
				</SW-SERVICE-ACCESSED-ELEMENT-SETS>
			 </SW-SERVICE>
			 <SW-SERVICE>
				<SHORT-NAME>ATS_RCC_Proc_Ini</SHORT-NAME>
				<CATEGORY>PROCESS</CATEGORY>
				<SW-SERVICE-RETURN>
				  <SW-DATA-DEF-PROPS>
					 <SW-BASE-TYPE-REF>void</SW-BASE-TYPE-REF>
				  </SW-DATA-DEF-PROPS>
				</SW-SERVICE-RETURN>
				<SW-SERVICE-ARGS>
				  <SW-SERVICE-ARG>
					 <SW-DATA-DEF-PROPS>
						<SW-BASE-TYPE-REF>void</SW-BASE-TYPE-REF>
					 </SW-DATA-DEF-PROPS>
				  </SW-SERVICE-ARG>
				</SW-SERVICE-ARGS>
				<SW-SERVICE-ACCESSED-ELEMENT-SETS>
				  <SW-SERVICE-ACCESSED-ELEMENT-SET>
					 <SW-ACCESSED-VARIABLES>
						<SW-ACCESSED-VARIABLE>
						  <SW-VARIABLE-REF-SYSCOND>
							 <SW-VARIABLE-REF>ATS_stRCC</SW-VARIABLE-REF>
							  <SW-SYSCOND>( <SW-SYSTEMCONST-CODED-REF>ATS_RCCACT_SC</SW-SYSTEMCONST-CODED-REF> ==1)&amp;&amp;( <SW-SYSTEMCONST-CODED-REF>ATS_RCCSUPPORT</SW-SYSTEMCONST-CODED-REF> ==1)</SW-SYSCOND> 
						  </SW-VARIABLE-REF-SYSCOND>
						  <SW-VARIABLE-USAGE>WRITE</SW-VARIABLE-USAGE>
						  <SW-VARIABLE-ACCESS-IMPL>OPTIMIZED</SW-VARIABLE-ACCESS-IMPL>
						</SW-ACCESSED-VARIABLE>
					 </SW-ACCESSED-VARIABLES>
				  </SW-SERVICE-ACCESSED-ELEMENT-SET>
				</SW-SERVICE-ACCESSED-ELEMENT-SETS>
			 </SW-SERVICE>
ATS_PAVAST_5A_b
		}



$ats_Sw_Class_Instance .= <<"ATS_PAVAST_5A";
       </SW-SERVICES>
ATS_PAVAST_5A
	}
#--------------------------   S W   C l a s s   ----------------------------------------------------
$ats_Sw_Class_Instance .= <<"ATS_PAVAST_5";
        <SW-CLASSES>
ATS_PAVAST_5

if($ats_S16_s eq "TRUE")
{
$ats_Sw_Class_Instance .= <<"ATS_PAVAST_5A";
          <SW-CLASS>
            <SHORT-NAME>ATS_CfgData_s</SHORT-NAME>
            <CATEGORY>STRUCTURE_MODEL</CATEGORY>
            <SW-CLASS-ATTR>
              <SW-CALPRM-PROTOTYPES>
                <SW-CALPRM-PROTOTYPE>
                  <SHORT-NAME>LimitTypeMsk_C</SHORT-NAME>
                  <CATEGORY>VALUE</CATEGORY>
                </SW-CALPRM-PROTOTYPE>
                <SW-CALPRM-PROTOTYPE>
                  <SHORT-NAME>CnvNorm_C</SHORT-NAME>
                  <CATEGORY>VALUE</CATEGORY>
                </SW-CALPRM-PROTOTYPE>
                <SW-CALPRM-PROTOTYPE>
                  <SHORT-NAME>LowLim_C</SHORT-NAME>
                  <CATEGORY>VALUE</CATEGORY>
                </SW-CALPRM-PROTOTYPE>
                <SW-CALPRM-PROTOTYPE>
                  <SHORT-NAME>UpLim_C</SHORT-NAME>
                  <CATEGORY>VALUE</CATEGORY>
                </SW-CALPRM-PROTOTYPE>
                <SW-CALPRM-PROTOTYPE>
                  <SHORT-NAME>CnvFac_C</SHORT-NAME>
                  <CATEGORY>VALUE</CATEGORY>
                </SW-CALPRM-PROTOTYPE>
                <SW-CALPRM-PROTOTYPE>
                  <SHORT-NAME>CnvOfs_C</SHORT-NAME>
                  <CATEGORY>VALUE</CATEGORY>
                </SW-CALPRM-PROTOTYPE>
                <SW-CALPRM-PROTOTYPE>
                  <SHORT-NAME>DfltVal_C</SHORT-NAME>
                  <CATEGORY>VALUE</CATEGORY>
                </SW-CALPRM-PROTOTYPE>
              </SW-CALPRM-PROTOTYPES>
            </SW-CLASS-ATTR>
            <SW-CLASS-ATTR-IMPLS>
              <SW-CLASS-ATTR-IMPL>
                <SHORT-NAME>ATS_CfgData_s_STANDARD</SHORT-NAME>
                <SW-DATA-DEF-PROPS>
                  <SW-ADDR-METHOD-REF>dir</SW-ADDR-METHOD-REF>
                  <SW-CALIBRATION-ACCESS>CALIBRATION</SW-CALIBRATION-ACCESS>
                  <SW-CODE-SYNTAX-REF>ClImp</SW-CODE-SYNTAX-REF>
                </SW-DATA-DEF-PROPS>
                <SW-CALPRM-IMPLS>
                  <SW-CALPRM-IMPL>
                    <SW-CALPRM-PROTOTYPE-REF>ATS_CfgData_s/LimitTypeMsk_C</SW-CALPRM-PROTOTYPE-REF>
                    <SW-DATA-DEF-PROPS>
                      <SW-ADDR-METHOD-REF>offset</SW-ADDR-METHOD-REF>
                      <SW-BASE-TYPE-REF>uint8</SW-BASE-TYPE-REF>
                      <SW-CALIBRATION-ACCESS>READ-WRITE</SW-CALIBRATION-ACCESS>
                      <SW-CODE-SYNTAX-REF>Val_Wu8</SW-CODE-SYNTAX-REF>
                      <SW-COMPU-METHOD-REF>OneToOne</SW-COMPU-METHOD-REF>
                      <SW-RECORD-LAYOUT-REF>Val_Wu8</SW-RECORD-LAYOUT-REF>
                    </SW-DATA-DEF-PROPS>
                  </SW-CALPRM-IMPL>
                  <SW-CALPRM-IMPL>
                    <SW-CALPRM-PROTOTYPE-REF>ATS_CfgData_s/CnvNorm_C</SW-CALPRM-PROTOTYPE-REF>
                    <SW-DATA-DEF-PROPS>
                      <SW-ADDR-METHOD-REF>offset</SW-ADDR-METHOD-REF>
                      <SW-BASE-TYPE-REF>uint8</SW-BASE-TYPE-REF>
                      <SW-CALIBRATION-ACCESS>READ-WRITE</SW-CALIBRATION-ACCESS>
                      <SW-CODE-SYNTAX-REF>Val_Wu8</SW-CODE-SYNTAX-REF>
                      <SW-COMPU-METHOD-REF>OneToOne</SW-COMPU-METHOD-REF>
                      <SW-RECORD-LAYOUT-REF>Val_Wu8</SW-RECORD-LAYOUT-REF>
                    </SW-DATA-DEF-PROPS>
                  </SW-CALPRM-IMPL>
                  <SW-CALPRM-IMPL>
                    <SW-CALPRM-PROTOTYPE-REF>ATS_CfgData_s/LowLim_C</SW-CALPRM-PROTOTYPE-REF>
                    <SW-DATA-DEF-PROPS>
                      <SW-ADDR-METHOD-REF>offset</SW-ADDR-METHOD-REF>
                      <SW-BASE-TYPE-REF>sint16</SW-BASE-TYPE-REF>
                      <SW-CALIBRATION-ACCESS>READ-WRITE</SW-CALIBRATION-ACCESS>
                      <SW-CODE-SYNTAX-REF>Val_Ws16</SW-CODE-SYNTAX-REF>
                      <SW-COMPU-METHOD-REF>OneToOne</SW-COMPU-METHOD-REF>
                      <SW-RECORD-LAYOUT-REF>Val_Ws16</SW-RECORD-LAYOUT-REF>
                    </SW-DATA-DEF-PROPS>
                  </SW-CALPRM-IMPL>
                  <SW-CALPRM-IMPL>
                    <SW-CALPRM-PROTOTYPE-REF>ATS_CfgData_s/UpLim_C</SW-CALPRM-PROTOTYPE-REF>
                    <SW-DATA-DEF-PROPS>
                      <SW-ADDR-METHOD-REF>offset</SW-ADDR-METHOD-REF>
                      <SW-BASE-TYPE-REF>sint16</SW-BASE-TYPE-REF>
                      <SW-CALIBRATION-ACCESS>READ-WRITE</SW-CALIBRATION-ACCESS>
                      <SW-CODE-SYNTAX-REF>Val_Ws16</SW-CODE-SYNTAX-REF>
                      <SW-COMPU-METHOD-REF>OneToOne</SW-COMPU-METHOD-REF>
                      <SW-RECORD-LAYOUT-REF>Val_Ws16</SW-RECORD-LAYOUT-REF>
                    </SW-DATA-DEF-PROPS>
                  </SW-CALPRM-IMPL>
                  <SW-CALPRM-IMPL>
                    <SW-CALPRM-PROTOTYPE-REF>ATS_CfgData_s/CnvFac_C</SW-CALPRM-PROTOTYPE-REF>
                    <SW-DATA-DEF-PROPS>
                      <SW-ADDR-METHOD-REF>offset</SW-ADDR-METHOD-REF>
                      <SW-BASE-TYPE-REF>sint32</SW-BASE-TYPE-REF>
                      <SW-CALIBRATION-ACCESS>READ-WRITE</SW-CALIBRATION-ACCESS>
                      <SW-CODE-SYNTAX-REF>Val_Ws32</SW-CODE-SYNTAX-REF>
                      <SW-COMPU-METHOD-REF>OneToOne</SW-COMPU-METHOD-REF>
                      <SW-RECORD-LAYOUT-REF>Val_Ws32</SW-RECORD-LAYOUT-REF>
                    </SW-DATA-DEF-PROPS>
                  </SW-CALPRM-IMPL>
                  <SW-CALPRM-IMPL>
                    <SW-CALPRM-PROTOTYPE-REF>ATS_CfgData_s/CnvOfs_C</SW-CALPRM-PROTOTYPE-REF>
                    <SW-DATA-DEF-PROPS>
                      <SW-ADDR-METHOD-REF>offset</SW-ADDR-METHOD-REF>
                      <SW-BASE-TYPE-REF>sint16</SW-BASE-TYPE-REF>
                      <SW-CALIBRATION-ACCESS>READ-WRITE</SW-CALIBRATION-ACCESS>
                      <SW-CODE-SYNTAX-REF>Val_Ws16</SW-CODE-SYNTAX-REF>
                      <SW-COMPU-METHOD-REF>OneToOne</SW-COMPU-METHOD-REF>
                      <SW-RECORD-LAYOUT-REF>Val_Ws16</SW-RECORD-LAYOUT-REF>
                    </SW-DATA-DEF-PROPS>
                  </SW-CALPRM-IMPL>
                  <SW-CALPRM-IMPL>
                    <SW-CALPRM-PROTOTYPE-REF>ATS_CfgData_s/DfltVal_C</SW-CALPRM-PROTOTYPE-REF>
                    <SW-DATA-DEF-PROPS>
                      <SW-ADDR-METHOD-REF>offset</SW-ADDR-METHOD-REF>
                      <SW-BASE-TYPE-REF>sint16</SW-BASE-TYPE-REF>
                      <SW-CALIBRATION-ACCESS>READ-WRITE</SW-CALIBRATION-ACCESS>
                      <SW-CODE-SYNTAX-REF>Val_Ws16</SW-CODE-SYNTAX-REF>
                      <SW-COMPU-METHOD-REF>OneToOne</SW-COMPU-METHOD-REF>
                      <SW-RECORD-LAYOUT-REF>Val_Ws16</SW-RECORD-LAYOUT-REF>
                    </SW-DATA-DEF-PROPS>
                  </SW-CALPRM-IMPL>
                </SW-CALPRM-IMPLS>
              </SW-CLASS-ATTR-IMPL>
            </SW-CLASS-ATTR-IMPLS>
            <SW-DATA-DEF-PROPS>
              <SW-CODE-SYNTAX-REF>Cl</SW-CODE-SYNTAX-REF>
            </SW-DATA-DEF-PROPS>
          </SW-CLASS>
ATS_PAVAST_5A
}
if($ats_U16_s eq "TRUE")
{
$ats_Sw_Class_Instance .= <<"ATS_PAVAST_5B";
          <SW-CLASS>
            <SHORT-NAME>ATS_CfgDataUint16_s</SHORT-NAME>
            <CATEGORY>STRUCTURE_MODEL</CATEGORY>
            <SW-CLASS-ATTR>
              <SW-CALPRM-PROTOTYPES>
                <SW-CALPRM-PROTOTYPE>
                  <SHORT-NAME>LimitTypeMsk_C</SHORT-NAME>
                  <CATEGORY>VALUE</CATEGORY>
                </SW-CALPRM-PROTOTYPE>
                <SW-CALPRM-PROTOTYPE>
                  <SHORT-NAME>CnvNorm_C</SHORT-NAME>
                  <CATEGORY>VALUE</CATEGORY>
                </SW-CALPRM-PROTOTYPE>
                <SW-CALPRM-PROTOTYPE>
                  <SHORT-NAME>LowLim_C</SHORT-NAME>
                  <CATEGORY>VALUE</CATEGORY>
                </SW-CALPRM-PROTOTYPE>
                <SW-CALPRM-PROTOTYPE>
                  <SHORT-NAME>UpLim_C</SHORT-NAME>
                  <CATEGORY>VALUE</CATEGORY>
                </SW-CALPRM-PROTOTYPE>
                <SW-CALPRM-PROTOTYPE>
                  <SHORT-NAME>CnvFac_C</SHORT-NAME>
                  <CATEGORY>VALUE</CATEGORY>
                </SW-CALPRM-PROTOTYPE>
                <SW-CALPRM-PROTOTYPE>
                  <SHORT-NAME>CnvOfs_C</SHORT-NAME>
                  <CATEGORY>VALUE</CATEGORY>
                </SW-CALPRM-PROTOTYPE>
                <SW-CALPRM-PROTOTYPE>
                  <SHORT-NAME>DfltVal_C</SHORT-NAME>
                  <CATEGORY>VALUE</CATEGORY>
                </SW-CALPRM-PROTOTYPE>
              </SW-CALPRM-PROTOTYPES>
            </SW-CLASS-ATTR>
            <SW-CLASS-ATTR-IMPLS>
              <SW-CLASS-ATTR-IMPL>
                <SHORT-NAME>ATS_CfgData_s_STANDARD</SHORT-NAME>
                <SW-DATA-DEF-PROPS>
                  <SW-ADDR-METHOD-REF>dir</SW-ADDR-METHOD-REF>
                  <SW-CALIBRATION-ACCESS>CALIBRATION</SW-CALIBRATION-ACCESS>
                  <SW-CODE-SYNTAX-REF>ClImp</SW-CODE-SYNTAX-REF>
                </SW-DATA-DEF-PROPS>
                <SW-CALPRM-IMPLS>
                  <SW-CALPRM-IMPL>
                    <SW-CALPRM-PROTOTYPE-REF>ATS_CfgDataUint16_s/LimitTypeMsk_C</SW-CALPRM-PROTOTYPE-REF>
                    <SW-DATA-DEF-PROPS>
                      <SW-ADDR-METHOD-REF>offset</SW-ADDR-METHOD-REF>
                      <SW-BASE-TYPE-REF>uint8</SW-BASE-TYPE-REF>
                      <SW-CALIBRATION-ACCESS>READ-WRITE</SW-CALIBRATION-ACCESS>
                      <SW-CODE-SYNTAX-REF>Val_Wu8</SW-CODE-SYNTAX-REF>
                      <SW-COMPU-METHOD-REF>OneToOne</SW-COMPU-METHOD-REF>
                      <SW-RECORD-LAYOUT-REF>Val_Wu8</SW-RECORD-LAYOUT-REF>
                    </SW-DATA-DEF-PROPS>
                  </SW-CALPRM-IMPL>
                  <SW-CALPRM-IMPL>
                    <SW-CALPRM-PROTOTYPE-REF>ATS_CfgDataUint16_s/CnvNorm_C</SW-CALPRM-PROTOTYPE-REF>
                    <SW-DATA-DEF-PROPS>
                      <SW-ADDR-METHOD-REF>offset</SW-ADDR-METHOD-REF>
                      <SW-BASE-TYPE-REF>uint8</SW-BASE-TYPE-REF>
                      <SW-CALIBRATION-ACCESS>READ-WRITE</SW-CALIBRATION-ACCESS>
                      <SW-CODE-SYNTAX-REF>Val_Wu8</SW-CODE-SYNTAX-REF>
                      <SW-COMPU-METHOD-REF>OneToOne</SW-COMPU-METHOD-REF>
                      <SW-RECORD-LAYOUT-REF>Val_Wu8</SW-RECORD-LAYOUT-REF>
                    </SW-DATA-DEF-PROPS>
                  </SW-CALPRM-IMPL>
                  <SW-CALPRM-IMPL>
                    <SW-CALPRM-PROTOTYPE-REF>ATS_CfgDataUint16_s/LowLim_C</SW-CALPRM-PROTOTYPE-REF>
                    <SW-DATA-DEF-PROPS>
                      <SW-ADDR-METHOD-REF>offset</SW-ADDR-METHOD-REF>
                      <SW-BASE-TYPE-REF>uint16</SW-BASE-TYPE-REF>
                      <SW-CALIBRATION-ACCESS>READ-WRITE</SW-CALIBRATION-ACCESS>
                      <SW-CODE-SYNTAX-REF>Val_Wu16</SW-CODE-SYNTAX-REF>
                      <SW-COMPU-METHOD-REF>OneToOne</SW-COMPU-METHOD-REF>
                      <SW-RECORD-LAYOUT-REF>Val_Wu16</SW-RECORD-LAYOUT-REF>
                    </SW-DATA-DEF-PROPS>
                  </SW-CALPRM-IMPL>
                  <SW-CALPRM-IMPL>
                    <SW-CALPRM-PROTOTYPE-REF>ATS_CfgDataUint16_s/UpLim_C</SW-CALPRM-PROTOTYPE-REF>
                    <SW-DATA-DEF-PROPS>
                      <SW-ADDR-METHOD-REF>offset</SW-ADDR-METHOD-REF>
                      <SW-BASE-TYPE-REF>uint16</SW-BASE-TYPE-REF>
                      <SW-CALIBRATION-ACCESS>READ-WRITE</SW-CALIBRATION-ACCESS>
                      <SW-CODE-SYNTAX-REF>Val_Wu16</SW-CODE-SYNTAX-REF>
                      <SW-COMPU-METHOD-REF>OneToOne</SW-COMPU-METHOD-REF>
                      <SW-RECORD-LAYOUT-REF>Val_Wu16</SW-RECORD-LAYOUT-REF>
                    </SW-DATA-DEF-PROPS>
                  </SW-CALPRM-IMPL>
                  <SW-CALPRM-IMPL>
                    <SW-CALPRM-PROTOTYPE-REF>ATS_CfgDataUint16_s/CnvFac_C</SW-CALPRM-PROTOTYPE-REF>
                    <SW-DATA-DEF-PROPS>
                      <SW-ADDR-METHOD-REF>offset</SW-ADDR-METHOD-REF>
                      <SW-BASE-TYPE-REF>sint32</SW-BASE-TYPE-REF>
                      <SW-CALIBRATION-ACCESS>READ-WRITE</SW-CALIBRATION-ACCESS>
                      <SW-CODE-SYNTAX-REF>Val_Ws32</SW-CODE-SYNTAX-REF>
                      <SW-COMPU-METHOD-REF>OneToOne</SW-COMPU-METHOD-REF>
                      <SW-RECORD-LAYOUT-REF>Val_Ws32</SW-RECORD-LAYOUT-REF>
                    </SW-DATA-DEF-PROPS>
                  </SW-CALPRM-IMPL>
                  <SW-CALPRM-IMPL>
                    <SW-CALPRM-PROTOTYPE-REF>ATS_CfgDataUint16_s/CnvOfs_C</SW-CALPRM-PROTOTYPE-REF>
                    <SW-DATA-DEF-PROPS>
                      <SW-ADDR-METHOD-REF>offset</SW-ADDR-METHOD-REF>
                      <SW-BASE-TYPE-REF>sint16</SW-BASE-TYPE-REF>
                      <SW-CALIBRATION-ACCESS>READ-WRITE</SW-CALIBRATION-ACCESS>
                      <SW-CODE-SYNTAX-REF>Val_Ws16</SW-CODE-SYNTAX-REF>
                      <SW-COMPU-METHOD-REF>OneToOne</SW-COMPU-METHOD-REF>
                      <SW-RECORD-LAYOUT-REF>Val_Ws16</SW-RECORD-LAYOUT-REF>
                    </SW-DATA-DEF-PROPS>
                  </SW-CALPRM-IMPL>
                  <SW-CALPRM-IMPL>
                    <SW-CALPRM-PROTOTYPE-REF>ATS_CfgDataUint16_s/DfltVal_C</SW-CALPRM-PROTOTYPE-REF>
                    <SW-DATA-DEF-PROPS>
                      <SW-ADDR-METHOD-REF>offset</SW-ADDR-METHOD-REF>
                      <SW-BASE-TYPE-REF>uint16</SW-BASE-TYPE-REF>
                      <SW-CALIBRATION-ACCESS>READ-WRITE</SW-CALIBRATION-ACCESS>
                      <SW-CODE-SYNTAX-REF>Val_Wu16</SW-CODE-SYNTAX-REF>
                      <SW-COMPU-METHOD-REF>OneToOne</SW-COMPU-METHOD-REF>
                      <SW-RECORD-LAYOUT-REF>Val_Wu16</SW-RECORD-LAYOUT-REF>
                    </SW-DATA-DEF-PROPS>
                  </SW-CALPRM-IMPL>
                </SW-CALPRM-IMPLS>
              </SW-CLASS-ATTR-IMPL>
            </SW-CLASS-ATTR-IMPLS>
            <SW-DATA-DEF-PROPS>
              <SW-CODE-SYNTAX-REF>Cl</SW-CODE-SYNTAX-REF>
            </SW-DATA-DEF-PROPS>
          </SW-CLASS>
ATS_PAVAST_5B
}

$ats_Sw_Class_Instance .= <<"ATS_PAVAST_5B_a";
          <SW-CLASS>
            <SHORT-NAME>ATS_CfgDataSINT16TimerHeal_s</SHORT-NAME>
            <CATEGORY>STRUCTURE_MODEL</CATEGORY>
            <SW-CLASS-ATTR>
              <SW-CALPRM-PROTOTYPES>
                <SW-CALPRM-PROTOTYPE>
                  <SHORT-NAME>LimitTypeMsk_C</SHORT-NAME>
                  <CATEGORY>VALUE</CATEGORY>
                </SW-CALPRM-PROTOTYPE>
                <SW-CALPRM-PROTOTYPE>
                  <SHORT-NAME>CnvNorm_C</SHORT-NAME>
                  <CATEGORY>VALUE</CATEGORY>
                </SW-CALPRM-PROTOTYPE>
                <SW-CALPRM-PROTOTYPE>
                  <SHORT-NAME>LowLim_C</SHORT-NAME>
                  <CATEGORY>VALUE</CATEGORY>
                </SW-CALPRM-PROTOTYPE>
                <SW-CALPRM-PROTOTYPE>
                  <SHORT-NAME>UpLim_C</SHORT-NAME>
                  <CATEGORY>VALUE</CATEGORY>
                </SW-CALPRM-PROTOTYPE>
                <SW-CALPRM-PROTOTYPE>
                  <SHORT-NAME>CnvFac_C</SHORT-NAME>
                  <CATEGORY>VALUE</CATEGORY>
                </SW-CALPRM-PROTOTYPE>
                <SW-CALPRM-PROTOTYPE>
                  <SHORT-NAME>CnvOfs_C</SHORT-NAME>
                  <CATEGORY>VALUE</CATEGORY>
                </SW-CALPRM-PROTOTYPE>
                <SW-CALPRM-PROTOTYPE>
                  <SHORT-NAME>DfltVal_C</SHORT-NAME>
                  <CATEGORY>VALUE</CATEGORY>
                </SW-CALPRM-PROTOTYPE>
				<SW-CALPRM-PROTOTYPE>
                  <SHORT-NAME>TmrThrshld_C</SHORT-NAME>
                  <CATEGORY>VALUE</CATEGORY>
                </SW-CALPRM-PROTOTYPE>
				<SW-CALPRM-PROTOTYPE>
                  <SHORT-NAME>TmrBehvr_C</SHORT-NAME>
                  <CATEGORY>VALUE</CATEGORY>
                </SW-CALPRM-PROTOTYPE>
				<SW-CALPRM-PROTOTYPE>
                  <SHORT-NAME>TmrHeal_C</SHORT-NAME>
                  <CATEGORY>VALUE</CATEGORY>
                </SW-CALPRM-PROTOTYPE>
              </SW-CALPRM-PROTOTYPES>
            </SW-CLASS-ATTR>
            <SW-CLASS-ATTR-IMPLS>
              <SW-CLASS-ATTR-IMPL>
                <SHORT-NAME>ATS_CfgDataSINT16TimerHeal_s_STANDARD</SHORT-NAME>
                <SW-DATA-DEF-PROPS>
                  <SW-ADDR-METHOD-REF>dir</SW-ADDR-METHOD-REF>
                  <SW-CALIBRATION-ACCESS>CALIBRATION</SW-CALIBRATION-ACCESS>
                  <SW-CODE-SYNTAX-REF>ClImp</SW-CODE-SYNTAX-REF>
                </SW-DATA-DEF-PROPS>
                <SW-CALPRM-IMPLS>
                  <SW-CALPRM-IMPL>
                    <SW-CALPRM-PROTOTYPE-REF>ATS_CfgDataSINT16TimerHeal_s/LimitTypeMsk_C</SW-CALPRM-PROTOTYPE-REF>
                    <SW-DATA-DEF-PROPS>
                      <SW-ADDR-METHOD-REF>offset</SW-ADDR-METHOD-REF>
                      <SW-BASE-TYPE-REF>uint8</SW-BASE-TYPE-REF>
                      <SW-CALIBRATION-ACCESS>READ-WRITE</SW-CALIBRATION-ACCESS>
                      <SW-CODE-SYNTAX-REF>Val_Wu8</SW-CODE-SYNTAX-REF>
                      <SW-COMPU-METHOD-REF>OneToOne</SW-COMPU-METHOD-REF>
                      <SW-RECORD-LAYOUT-REF>Val_Wu8</SW-RECORD-LAYOUT-REF>
                    </SW-DATA-DEF-PROPS>
                  </SW-CALPRM-IMPL>
                  <SW-CALPRM-IMPL>
                    <SW-CALPRM-PROTOTYPE-REF>ATS_CfgDataSINT16TimerHeal_s/CnvNorm_C</SW-CALPRM-PROTOTYPE-REF>
                    <SW-DATA-DEF-PROPS>
                      <SW-ADDR-METHOD-REF>offset</SW-ADDR-METHOD-REF>
                      <SW-BASE-TYPE-REF>uint8</SW-BASE-TYPE-REF>
                      <SW-CALIBRATION-ACCESS>READ-WRITE</SW-CALIBRATION-ACCESS>
                      <SW-CODE-SYNTAX-REF>Val_Wu8</SW-CODE-SYNTAX-REF>
                      <SW-COMPU-METHOD-REF>OneToOne</SW-COMPU-METHOD-REF>
                      <SW-RECORD-LAYOUT-REF>Val_Wu8</SW-RECORD-LAYOUT-REF>
                    </SW-DATA-DEF-PROPS>
                  </SW-CALPRM-IMPL>
                  <SW-CALPRM-IMPL>
                    <SW-CALPRM-PROTOTYPE-REF>ATS_CfgDataSINT16TimerHeal_s/LowLim_C</SW-CALPRM-PROTOTYPE-REF>
                    <SW-DATA-DEF-PROPS>
                      <SW-ADDR-METHOD-REF>offset</SW-ADDR-METHOD-REF>
                      <SW-BASE-TYPE-REF>sint16</SW-BASE-TYPE-REF>
                      <SW-CALIBRATION-ACCESS>READ-WRITE</SW-CALIBRATION-ACCESS>
                      <SW-CODE-SYNTAX-REF>Val_Ws16</SW-CODE-SYNTAX-REF>
                      <SW-COMPU-METHOD-REF>OneToOne</SW-COMPU-METHOD-REF>
                      <SW-RECORD-LAYOUT-REF>Val_Ws16</SW-RECORD-LAYOUT-REF>
                    </SW-DATA-DEF-PROPS>
                  </SW-CALPRM-IMPL>
                  <SW-CALPRM-IMPL>
                    <SW-CALPRM-PROTOTYPE-REF>ATS_CfgDataSINT16TimerHeal_s/UpLim_C</SW-CALPRM-PROTOTYPE-REF>
                    <SW-DATA-DEF-PROPS>
                      <SW-ADDR-METHOD-REF>offset</SW-ADDR-METHOD-REF>
                      <SW-BASE-TYPE-REF>sint16</SW-BASE-TYPE-REF>
                      <SW-CALIBRATION-ACCESS>READ-WRITE</SW-CALIBRATION-ACCESS>
                      <SW-CODE-SYNTAX-REF>Val_Ws16</SW-CODE-SYNTAX-REF>
                      <SW-COMPU-METHOD-REF>OneToOne</SW-COMPU-METHOD-REF>
                      <SW-RECORD-LAYOUT-REF>Val_Ws16</SW-RECORD-LAYOUT-REF>
                    </SW-DATA-DEF-PROPS>
                  </SW-CALPRM-IMPL>
                  <SW-CALPRM-IMPL>
                    <SW-CALPRM-PROTOTYPE-REF>ATS_CfgDataSINT16TimerHeal_s/CnvFac_C</SW-CALPRM-PROTOTYPE-REF>
                    <SW-DATA-DEF-PROPS>
                      <SW-ADDR-METHOD-REF>offset</SW-ADDR-METHOD-REF>
                      <SW-BASE-TYPE-REF>sint32</SW-BASE-TYPE-REF>
                      <SW-CALIBRATION-ACCESS>READ-WRITE</SW-CALIBRATION-ACCESS>
                      <SW-CODE-SYNTAX-REF>Val_Ws32</SW-CODE-SYNTAX-REF>
                      <SW-COMPU-METHOD-REF>OneToOne</SW-COMPU-METHOD-REF>
                      <SW-RECORD-LAYOUT-REF>Val_Ws32</SW-RECORD-LAYOUT-REF>
                    </SW-DATA-DEF-PROPS>
                  </SW-CALPRM-IMPL>
                  <SW-CALPRM-IMPL>
                    <SW-CALPRM-PROTOTYPE-REF>ATS_CfgDataSINT16TimerHeal_s/CnvOfs_C</SW-CALPRM-PROTOTYPE-REF>
                    <SW-DATA-DEF-PROPS>
                      <SW-ADDR-METHOD-REF>offset</SW-ADDR-METHOD-REF>
                      <SW-BASE-TYPE-REF>sint16</SW-BASE-TYPE-REF>
                      <SW-CALIBRATION-ACCESS>READ-WRITE</SW-CALIBRATION-ACCESS>
                      <SW-CODE-SYNTAX-REF>Val_Ws16</SW-CODE-SYNTAX-REF>
                      <SW-COMPU-METHOD-REF>OneToOne</SW-COMPU-METHOD-REF>
                      <SW-RECORD-LAYOUT-REF>Val_Ws16</SW-RECORD-LAYOUT-REF>
                    </SW-DATA-DEF-PROPS>
                  </SW-CALPRM-IMPL>
                  <SW-CALPRM-IMPL>
                    <SW-CALPRM-PROTOTYPE-REF>ATS_CfgDataSINT16TimerHeal_s/DfltVal_C</SW-CALPRM-PROTOTYPE-REF>
                    <SW-DATA-DEF-PROPS>
                      <SW-ADDR-METHOD-REF>offset</SW-ADDR-METHOD-REF>
                      <SW-BASE-TYPE-REF>sint16</SW-BASE-TYPE-REF>
                      <SW-CALIBRATION-ACCESS>READ-WRITE</SW-CALIBRATION-ACCESS>
                      <SW-CODE-SYNTAX-REF>Val_Ws16</SW-CODE-SYNTAX-REF>
                      <SW-COMPU-METHOD-REF>OneToOne</SW-COMPU-METHOD-REF>
                      <SW-RECORD-LAYOUT-REF>Val_Ws16</SW-RECORD-LAYOUT-REF>
                    </SW-DATA-DEF-PROPS>
                  </SW-CALPRM-IMPL>
				  <SW-CALPRM-IMPL>
                    <SW-CALPRM-PROTOTYPE-REF>ATS_CfgDataSINT16TimerHeal_s/TmrThrshld_C</SW-CALPRM-PROTOTYPE-REF>
                    <SW-DATA-DEF-PROPS>
                      <SW-ADDR-METHOD-REF>offset</SW-ADDR-METHOD-REF>
                      <SW-BASE-TYPE-REF>sint32</SW-BASE-TYPE-REF>
                      <SW-CALIBRATION-ACCESS>READ-WRITE</SW-CALIBRATION-ACCESS>
                      <SW-CODE-SYNTAX-REF>Val_Ws32</SW-CODE-SYNTAX-REF>
                      <SW-COMPU-METHOD-REF>Time_s</SW-COMPU-METHOD-REF>
                      <SW-RECORD-LAYOUT-REF>Val_Ws32</SW-RECORD-LAYOUT-REF>
                    </SW-DATA-DEF-PROPS>
                  </SW-CALPRM-IMPL>
				  <SW-CALPRM-IMPL>
                    <SW-CALPRM-PROTOTYPE-REF>ATS_CfgDataSINT16TimerHeal_s/TmrBehvr_C</SW-CALPRM-PROTOTYPE-REF>
                    <SW-DATA-DEF-PROPS>
                      <SW-ADDR-METHOD-REF>offset</SW-ADDR-METHOD-REF>
                      <SW-BASE-TYPE-REF>uint8</SW-BASE-TYPE-REF>
                      <SW-CALIBRATION-ACCESS>READ-WRITE</SW-CALIBRATION-ACCESS>
                      <SW-CODE-SYNTAX-REF>Val_Wu8</SW-CODE-SYNTAX-REF>
                      <SW-COMPU-METHOD-REF>OneToOne</SW-COMPU-METHOD-REF>
                      <SW-RECORD-LAYOUT-REF>Val_Wu8</SW-RECORD-LAYOUT-REF>
                    </SW-DATA-DEF-PROPS>
                  </SW-CALPRM-IMPL>
				  <SW-CALPRM-IMPL>
                    <SW-CALPRM-PROTOTYPE-REF>ATS_CfgDataSINT16TimerHeal_s/TmrHeal_C</SW-CALPRM-PROTOTYPE-REF>
                    <SW-DATA-DEF-PROPS>
                      <SW-ADDR-METHOD-REF>offset</SW-ADDR-METHOD-REF>
                      <SW-BASE-TYPE-REF>sint32</SW-BASE-TYPE-REF>
                      <SW-CALIBRATION-ACCESS>READ-WRITE</SW-CALIBRATION-ACCESS>
                      <SW-CODE-SYNTAX-REF>Val_Ws32</SW-CODE-SYNTAX-REF>
                      <SW-COMPU-METHOD-REF>Time_s</SW-COMPU-METHOD-REF>
                      <SW-RECORD-LAYOUT-REF>Val_Ws32</SW-RECORD-LAYOUT-REF>
                    </SW-DATA-DEF-PROPS>
                  </SW-CALPRM-IMPL>
                </SW-CALPRM-IMPLS>
              </SW-CLASS-ATTR-IMPL>
            </SW-CLASS-ATTR-IMPLS>
            <SW-DATA-DEF-PROPS>
              <SW-CODE-SYNTAX-REF>Cl</SW-CODE-SYNTAX-REF>
            </SW-DATA-DEF-PROPS>
          </SW-CLASS>
ATS_PAVAST_5B_a

if($ats_S16_SpcNoHeal_s eq "TRUE")
{
$ats_Sw_Class_Instance .= <<"ATS_PAVAST_5B_b";
          <SW-CLASS>
            <SHORT-NAME>ATS_CfgDataSINT16TimerNoHeal_s</SHORT-NAME>
            <CATEGORY>STRUCTURE_MODEL</CATEGORY>
            <SW-CLASS-ATTR>
              <SW-CALPRM-PROTOTYPES>
                <SW-CALPRM-PROTOTYPE>
                  <SHORT-NAME>LimitTypeMsk_C</SHORT-NAME>
                  <CATEGORY>VALUE</CATEGORY>
                </SW-CALPRM-PROTOTYPE>
                <SW-CALPRM-PROTOTYPE>
                  <SHORT-NAME>CnvNorm_C</SHORT-NAME>
                  <CATEGORY>VALUE</CATEGORY>
                </SW-CALPRM-PROTOTYPE>
                <SW-CALPRM-PROTOTYPE>
                  <SHORT-NAME>LowLim_C</SHORT-NAME>
                  <CATEGORY>VALUE</CATEGORY>
                </SW-CALPRM-PROTOTYPE>
                <SW-CALPRM-PROTOTYPE>
                  <SHORT-NAME>UpLim_C</SHORT-NAME>
                  <CATEGORY>VALUE</CATEGORY>
                </SW-CALPRM-PROTOTYPE>
                <SW-CALPRM-PROTOTYPE>
                  <SHORT-NAME>CnvFac_C</SHORT-NAME>
                  <CATEGORY>VALUE</CATEGORY>
                </SW-CALPRM-PROTOTYPE>
                <SW-CALPRM-PROTOTYPE>
                  <SHORT-NAME>CnvOfs_C</SHORT-NAME>
                  <CATEGORY>VALUE</CATEGORY>
                </SW-CALPRM-PROTOTYPE>
                <SW-CALPRM-PROTOTYPE>
                  <SHORT-NAME>DfltVal_C</SHORT-NAME>
                  <CATEGORY>VALUE</CATEGORY>
                </SW-CALPRM-PROTOTYPE>
				<SW-CALPRM-PROTOTYPE>
                  <SHORT-NAME>TmrThrshld_C</SHORT-NAME>
                  <CATEGORY>VALUE</CATEGORY>
                </SW-CALPRM-PROTOTYPE>
				<SW-CALPRM-PROTOTYPE>
                  <SHORT-NAME>TmrBehvr_C</SHORT-NAME>
                  <CATEGORY>VALUE</CATEGORY>
                </SW-CALPRM-PROTOTYPE>
              </SW-CALPRM-PROTOTYPES>
            </SW-CLASS-ATTR>
            <SW-CLASS-ATTR-IMPLS>
              <SW-CLASS-ATTR-IMPL>
                <SHORT-NAME>ATS_CfgDataSINT16TimerNoHeal_s_STANDARD</SHORT-NAME>
                <SW-DATA-DEF-PROPS>
                  <SW-ADDR-METHOD-REF>dir</SW-ADDR-METHOD-REF>
                  <SW-CALIBRATION-ACCESS>CALIBRATION</SW-CALIBRATION-ACCESS>
                  <SW-CODE-SYNTAX-REF>ClImp</SW-CODE-SYNTAX-REF>
                </SW-DATA-DEF-PROPS>
                <SW-CALPRM-IMPLS>
                  <SW-CALPRM-IMPL>
                    <SW-CALPRM-PROTOTYPE-REF>ATS_CfgDataSINT16TimerNoHeal_s/LimitTypeMsk_C</SW-CALPRM-PROTOTYPE-REF>
                    <SW-DATA-DEF-PROPS>
                      <SW-ADDR-METHOD-REF>offset</SW-ADDR-METHOD-REF>
                      <SW-BASE-TYPE-REF>uint8</SW-BASE-TYPE-REF>
                      <SW-CALIBRATION-ACCESS>READ-WRITE</SW-CALIBRATION-ACCESS>
                      <SW-CODE-SYNTAX-REF>Val_Wu8</SW-CODE-SYNTAX-REF>
                      <SW-COMPU-METHOD-REF>OneToOne</SW-COMPU-METHOD-REF>
                      <SW-RECORD-LAYOUT-REF>Val_Wu8</SW-RECORD-LAYOUT-REF>
                    </SW-DATA-DEF-PROPS>
                  </SW-CALPRM-IMPL>
                  <SW-CALPRM-IMPL>
                    <SW-CALPRM-PROTOTYPE-REF>ATS_CfgDataSINT16TimerNoHeal_s/CnvNorm_C</SW-CALPRM-PROTOTYPE-REF>
                    <SW-DATA-DEF-PROPS>
                      <SW-ADDR-METHOD-REF>offset</SW-ADDR-METHOD-REF>
                      <SW-BASE-TYPE-REF>uint8</SW-BASE-TYPE-REF>
                      <SW-CALIBRATION-ACCESS>READ-WRITE</SW-CALIBRATION-ACCESS>
                      <SW-CODE-SYNTAX-REF>Val_Wu8</SW-CODE-SYNTAX-REF>
                      <SW-COMPU-METHOD-REF>OneToOne</SW-COMPU-METHOD-REF>
                      <SW-RECORD-LAYOUT-REF>Val_Wu8</SW-RECORD-LAYOUT-REF>
                    </SW-DATA-DEF-PROPS>
                  </SW-CALPRM-IMPL>
                  <SW-CALPRM-IMPL>
                    <SW-CALPRM-PROTOTYPE-REF>ATS_CfgDataSINT16TimerNoHeal_s/LowLim_C</SW-CALPRM-PROTOTYPE-REF>
                    <SW-DATA-DEF-PROPS>
                      <SW-ADDR-METHOD-REF>offset</SW-ADDR-METHOD-REF>
                      <SW-BASE-TYPE-REF>sint16</SW-BASE-TYPE-REF>
                      <SW-CALIBRATION-ACCESS>READ-WRITE</SW-CALIBRATION-ACCESS>
                      <SW-CODE-SYNTAX-REF>Val_Ws16</SW-CODE-SYNTAX-REF>
                      <SW-COMPU-METHOD-REF>OneToOne</SW-COMPU-METHOD-REF>
                      <SW-RECORD-LAYOUT-REF>Val_Ws16</SW-RECORD-LAYOUT-REF>
                    </SW-DATA-DEF-PROPS>
                  </SW-CALPRM-IMPL>
                  <SW-CALPRM-IMPL>
                    <SW-CALPRM-PROTOTYPE-REF>ATS_CfgDataSINT16TimerNoHeal_s/UpLim_C</SW-CALPRM-PROTOTYPE-REF>
                    <SW-DATA-DEF-PROPS>
                      <SW-ADDR-METHOD-REF>offset</SW-ADDR-METHOD-REF>
                      <SW-BASE-TYPE-REF>sint16</SW-BASE-TYPE-REF>
                      <SW-CALIBRATION-ACCESS>READ-WRITE</SW-CALIBRATION-ACCESS>
                      <SW-CODE-SYNTAX-REF>Val_Ws16</SW-CODE-SYNTAX-REF>
                      <SW-COMPU-METHOD-REF>OneToOne</SW-COMPU-METHOD-REF>
                      <SW-RECORD-LAYOUT-REF>Val_Ws16</SW-RECORD-LAYOUT-REF>
                    </SW-DATA-DEF-PROPS>
                  </SW-CALPRM-IMPL>
                  <SW-CALPRM-IMPL>
                    <SW-CALPRM-PROTOTYPE-REF>ATS_CfgDataSINT16TimerNoHeal_s/CnvFac_C</SW-CALPRM-PROTOTYPE-REF>
                    <SW-DATA-DEF-PROPS>
                      <SW-ADDR-METHOD-REF>offset</SW-ADDR-METHOD-REF>
                      <SW-BASE-TYPE-REF>sint32</SW-BASE-TYPE-REF>
                      <SW-CALIBRATION-ACCESS>READ-WRITE</SW-CALIBRATION-ACCESS>
                      <SW-CODE-SYNTAX-REF>Val_Ws32</SW-CODE-SYNTAX-REF>
                      <SW-COMPU-METHOD-REF>OneToOne</SW-COMPU-METHOD-REF>
                      <SW-RECORD-LAYOUT-REF>Val_Ws32</SW-RECORD-LAYOUT-REF>
                    </SW-DATA-DEF-PROPS>
                  </SW-CALPRM-IMPL>
                  <SW-CALPRM-IMPL>
                    <SW-CALPRM-PROTOTYPE-REF>ATS_CfgDataSINT16TimerNoHeal_s/CnvOfs_C</SW-CALPRM-PROTOTYPE-REF>
                    <SW-DATA-DEF-PROPS>
                      <SW-ADDR-METHOD-REF>offset</SW-ADDR-METHOD-REF>
                      <SW-BASE-TYPE-REF>sint16</SW-BASE-TYPE-REF>
                      <SW-CALIBRATION-ACCESS>READ-WRITE</SW-CALIBRATION-ACCESS>
                      <SW-CODE-SYNTAX-REF>Val_Ws16</SW-CODE-SYNTAX-REF>
                      <SW-COMPU-METHOD-REF>OneToOne</SW-COMPU-METHOD-REF>
                      <SW-RECORD-LAYOUT-REF>Val_Ws16</SW-RECORD-LAYOUT-REF>
                    </SW-DATA-DEF-PROPS>
                  </SW-CALPRM-IMPL>
                  <SW-CALPRM-IMPL>
                    <SW-CALPRM-PROTOTYPE-REF>ATS_CfgDataSINT16TimerNoHeal_s/DfltVal_C</SW-CALPRM-PROTOTYPE-REF>
                    <SW-DATA-DEF-PROPS>
                      <SW-ADDR-METHOD-REF>offset</SW-ADDR-METHOD-REF>
                      <SW-BASE-TYPE-REF>sint16</SW-BASE-TYPE-REF>
                      <SW-CALIBRATION-ACCESS>READ-WRITE</SW-CALIBRATION-ACCESS>
                      <SW-CODE-SYNTAX-REF>Val_Ws16</SW-CODE-SYNTAX-REF>
                      <SW-COMPU-METHOD-REF>OneToOne</SW-COMPU-METHOD-REF>
                      <SW-RECORD-LAYOUT-REF>Val_Ws16</SW-RECORD-LAYOUT-REF>
                    </SW-DATA-DEF-PROPS>
                  </SW-CALPRM-IMPL>
				  <SW-CALPRM-IMPL>
                    <SW-CALPRM-PROTOTYPE-REF>ATS_CfgDataSINT16TimerNoHeal_s/TmrThrshld_C</SW-CALPRM-PROTOTYPE-REF>
                    <SW-DATA-DEF-PROPS>
                      <SW-ADDR-METHOD-REF>offset</SW-ADDR-METHOD-REF>
                      <SW-BASE-TYPE-REF>sint32</SW-BASE-TYPE-REF>
                      <SW-CALIBRATION-ACCESS>READ-WRITE</SW-CALIBRATION-ACCESS>
                      <SW-CODE-SYNTAX-REF>Val_Ws32</SW-CODE-SYNTAX-REF>
                      <SW-COMPU-METHOD-REF>Time_s</SW-COMPU-METHOD-REF>
                      <SW-RECORD-LAYOUT-REF>Val_Ws32</SW-RECORD-LAYOUT-REF>
                    </SW-DATA-DEF-PROPS>
                  </SW-CALPRM-IMPL>
				  <SW-CALPRM-IMPL>
                    <SW-CALPRM-PROTOTYPE-REF>ATS_CfgDataSINT16TimerNoHeal_s/TmrBehvr_C</SW-CALPRM-PROTOTYPE-REF>
                    <SW-DATA-DEF-PROPS>
                      <SW-ADDR-METHOD-REF>offset</SW-ADDR-METHOD-REF>
                      <SW-BASE-TYPE-REF>uint8</SW-BASE-TYPE-REF>
                      <SW-CALIBRATION-ACCESS>READ-WRITE</SW-CALIBRATION-ACCESS>
                      <SW-CODE-SYNTAX-REF>Val_Wu8</SW-CODE-SYNTAX-REF>
                      <SW-COMPU-METHOD-REF>OneToOne</SW-COMPU-METHOD-REF>
                      <SW-RECORD-LAYOUT-REF>Val_Wu8</SW-RECORD-LAYOUT-REF>
                    </SW-DATA-DEF-PROPS>
                  </SW-CALPRM-IMPL>
                </SW-CALPRM-IMPLS>
              </SW-CLASS-ATTR-IMPL>
            </SW-CLASS-ATTR-IMPLS>
            <SW-DATA-DEF-PROPS>
              <SW-CODE-SYNTAX-REF>Cl</SW-CODE-SYNTAX-REF>
            </SW-DATA-DEF-PROPS>
          </SW-CLASS>
ATS_PAVAST_5B_b
}
if($ats_U16_SpcHeal_s eq "TRUE")
{
$ats_Sw_Class_Instance .= <<"ATS_PAVAST_5B_c";
          <SW-CLASS>
            <SHORT-NAME>ATS_CfgDataUINT16TimerHeal_s</SHORT-NAME>
            <CATEGORY>STRUCTURE_MODEL</CATEGORY>
            <SW-CLASS-ATTR>
              <SW-CALPRM-PROTOTYPES>
                <SW-CALPRM-PROTOTYPE>
                  <SHORT-NAME>LimitTypeMsk_C</SHORT-NAME>
                  <CATEGORY>VALUE</CATEGORY>
                </SW-CALPRM-PROTOTYPE>
                <SW-CALPRM-PROTOTYPE>
                  <SHORT-NAME>CnvNorm_C</SHORT-NAME>
                  <CATEGORY>VALUE</CATEGORY>
                </SW-CALPRM-PROTOTYPE>
                <SW-CALPRM-PROTOTYPE>
                  <SHORT-NAME>LowLim_C</SHORT-NAME>
                  <CATEGORY>VALUE</CATEGORY>
                </SW-CALPRM-PROTOTYPE>
                <SW-CALPRM-PROTOTYPE>
                  <SHORT-NAME>UpLim_C</SHORT-NAME>
                  <CATEGORY>VALUE</CATEGORY>
                </SW-CALPRM-PROTOTYPE>
                <SW-CALPRM-PROTOTYPE>
                  <SHORT-NAME>CnvFac_C</SHORT-NAME>
                  <CATEGORY>VALUE</CATEGORY>
                </SW-CALPRM-PROTOTYPE>
                <SW-CALPRM-PROTOTYPE>
                  <SHORT-NAME>CnvOfs_C</SHORT-NAME>
                  <CATEGORY>VALUE</CATEGORY>
                </SW-CALPRM-PROTOTYPE>
                <SW-CALPRM-PROTOTYPE>
                  <SHORT-NAME>DfltVal_C</SHORT-NAME>
                  <CATEGORY>VALUE</CATEGORY>
                </SW-CALPRM-PROTOTYPE>
				<SW-CALPRM-PROTOTYPE>
                  <SHORT-NAME>TmrThrshld_C</SHORT-NAME>
                  <CATEGORY>VALUE</CATEGORY>
                </SW-CALPRM-PROTOTYPE>
				<SW-CALPRM-PROTOTYPE>
                  <SHORT-NAME>TmrBehvr_C</SHORT-NAME>
                  <CATEGORY>VALUE</CATEGORY>
                </SW-CALPRM-PROTOTYPE>
				<SW-CALPRM-PROTOTYPE>
                  <SHORT-NAME>TmrHeal_C</SHORT-NAME>
                  <CATEGORY>VALUE</CATEGORY>
                </SW-CALPRM-PROTOTYPE>
              </SW-CALPRM-PROTOTYPES>
            </SW-CLASS-ATTR>
            <SW-CLASS-ATTR-IMPLS>
              <SW-CLASS-ATTR-IMPL>
                <SHORT-NAME>ATS_CfgDataUINT16TimerHeal_s_STANDARD</SHORT-NAME>
                <SW-DATA-DEF-PROPS>
                  <SW-ADDR-METHOD-REF>dir</SW-ADDR-METHOD-REF>
                  <SW-CALIBRATION-ACCESS>CALIBRATION</SW-CALIBRATION-ACCESS>
                  <SW-CODE-SYNTAX-REF>ClImp</SW-CODE-SYNTAX-REF>
                </SW-DATA-DEF-PROPS>
                <SW-CALPRM-IMPLS>
                  <SW-CALPRM-IMPL>
                    <SW-CALPRM-PROTOTYPE-REF>ATS_CfgDataUINT16TimerHeal_s/LimitTypeMsk_C</SW-CALPRM-PROTOTYPE-REF>
                    <SW-DATA-DEF-PROPS>
                      <SW-ADDR-METHOD-REF>offset</SW-ADDR-METHOD-REF>
                      <SW-BASE-TYPE-REF>uint8</SW-BASE-TYPE-REF>
                      <SW-CALIBRATION-ACCESS>READ-WRITE</SW-CALIBRATION-ACCESS>
                      <SW-CODE-SYNTAX-REF>Val_Wu8</SW-CODE-SYNTAX-REF>
                      <SW-COMPU-METHOD-REF>OneToOne</SW-COMPU-METHOD-REF>
                      <SW-RECORD-LAYOUT-REF>Val_Wu8</SW-RECORD-LAYOUT-REF>
                    </SW-DATA-DEF-PROPS>
                  </SW-CALPRM-IMPL>
                  <SW-CALPRM-IMPL>
                    <SW-CALPRM-PROTOTYPE-REF>ATS_CfgDataUINT16TimerHeal_s/CnvNorm_C</SW-CALPRM-PROTOTYPE-REF>
                    <SW-DATA-DEF-PROPS>
                      <SW-ADDR-METHOD-REF>offset</SW-ADDR-METHOD-REF>
                      <SW-BASE-TYPE-REF>uint8</SW-BASE-TYPE-REF>
                      <SW-CALIBRATION-ACCESS>READ-WRITE</SW-CALIBRATION-ACCESS>
                      <SW-CODE-SYNTAX-REF>Val_Wu8</SW-CODE-SYNTAX-REF>
                      <SW-COMPU-METHOD-REF>OneToOne</SW-COMPU-METHOD-REF>
                      <SW-RECORD-LAYOUT-REF>Val_Wu8</SW-RECORD-LAYOUT-REF>
                    </SW-DATA-DEF-PROPS>
                  </SW-CALPRM-IMPL>
                  <SW-CALPRM-IMPL>
                    <SW-CALPRM-PROTOTYPE-REF>ATS_CfgDataUINT16TimerHeal_s/LowLim_C</SW-CALPRM-PROTOTYPE-REF>
                    <SW-DATA-DEF-PROPS>
                      <SW-ADDR-METHOD-REF>offset</SW-ADDR-METHOD-REF>
                      <SW-BASE-TYPE-REF>uint16</SW-BASE-TYPE-REF>
                      <SW-CALIBRATION-ACCESS>READ-WRITE</SW-CALIBRATION-ACCESS>
                      <SW-CODE-SYNTAX-REF>Val_Wu16</SW-CODE-SYNTAX-REF>
                      <SW-COMPU-METHOD-REF>OneToOne</SW-COMPU-METHOD-REF>
                      <SW-RECORD-LAYOUT-REF>Val_Wu16</SW-RECORD-LAYOUT-REF>
                    </SW-DATA-DEF-PROPS>
                  </SW-CALPRM-IMPL>
                  <SW-CALPRM-IMPL>
                    <SW-CALPRM-PROTOTYPE-REF>ATS_CfgDataUINT16TimerHeal_s/UpLim_C</SW-CALPRM-PROTOTYPE-REF>
                    <SW-DATA-DEF-PROPS>
                      <SW-ADDR-METHOD-REF>offset</SW-ADDR-METHOD-REF>
                      <SW-BASE-TYPE-REF>uint16</SW-BASE-TYPE-REF>
                      <SW-CALIBRATION-ACCESS>READ-WRITE</SW-CALIBRATION-ACCESS>
                      <SW-CODE-SYNTAX-REF>Val_Wu16</SW-CODE-SYNTAX-REF>
                      <SW-COMPU-METHOD-REF>OneToOne</SW-COMPU-METHOD-REF>
                      <SW-RECORD-LAYOUT-REF>Val_Wu16</SW-RECORD-LAYOUT-REF>
                    </SW-DATA-DEF-PROPS>
                  </SW-CALPRM-IMPL>
                  <SW-CALPRM-IMPL>
                    <SW-CALPRM-PROTOTYPE-REF>ATS_CfgDataUINT16TimerHeal_s/CnvFac_C</SW-CALPRM-PROTOTYPE-REF>
                    <SW-DATA-DEF-PROPS>
                      <SW-ADDR-METHOD-REF>offset</SW-ADDR-METHOD-REF>
                      <SW-BASE-TYPE-REF>sint32</SW-BASE-TYPE-REF>
                      <SW-CALIBRATION-ACCESS>READ-WRITE</SW-CALIBRATION-ACCESS>
                      <SW-CODE-SYNTAX-REF>Val_Ws32</SW-CODE-SYNTAX-REF>
                      <SW-COMPU-METHOD-REF>OneToOne</SW-COMPU-METHOD-REF>
                      <SW-RECORD-LAYOUT-REF>Val_Ws32</SW-RECORD-LAYOUT-REF>
                    </SW-DATA-DEF-PROPS>
                  </SW-CALPRM-IMPL>
                  <SW-CALPRM-IMPL>
                    <SW-CALPRM-PROTOTYPE-REF>ATS_CfgDataUINT16TimerHeal_s/CnvOfs_C</SW-CALPRM-PROTOTYPE-REF>
                    <SW-DATA-DEF-PROPS>
                      <SW-ADDR-METHOD-REF>offset</SW-ADDR-METHOD-REF>
                      <SW-BASE-TYPE-REF>sint16</SW-BASE-TYPE-REF>
                      <SW-CALIBRATION-ACCESS>READ-WRITE</SW-CALIBRATION-ACCESS>
                      <SW-CODE-SYNTAX-REF>Val_Ws16</SW-CODE-SYNTAX-REF>
                      <SW-COMPU-METHOD-REF>OneToOne</SW-COMPU-METHOD-REF>
                      <SW-RECORD-LAYOUT-REF>Val_Ws16</SW-RECORD-LAYOUT-REF>
                    </SW-DATA-DEF-PROPS>
                  </SW-CALPRM-IMPL>
                  <SW-CALPRM-IMPL>
                    <SW-CALPRM-PROTOTYPE-REF>ATS_CfgDataUINT16TimerHeal_s/DfltVal_C</SW-CALPRM-PROTOTYPE-REF>
                    <SW-DATA-DEF-PROPS>
                      <SW-ADDR-METHOD-REF>offset</SW-ADDR-METHOD-REF>
                      <SW-BASE-TYPE-REF>uint16</SW-BASE-TYPE-REF>
                      <SW-CALIBRATION-ACCESS>READ-WRITE</SW-CALIBRATION-ACCESS>
                      <SW-CODE-SYNTAX-REF>Val_Wu16</SW-CODE-SYNTAX-REF>
                      <SW-COMPU-METHOD-REF>OneToOne</SW-COMPU-METHOD-REF>
                      <SW-RECORD-LAYOUT-REF>Val_Wu16</SW-RECORD-LAYOUT-REF>
                    </SW-DATA-DEF-PROPS>
                  </SW-CALPRM-IMPL>
				  <SW-CALPRM-IMPL>
                    <SW-CALPRM-PROTOTYPE-REF>ATS_CfgDataUINT16TimerHeal_s/TmrThrshld_C</SW-CALPRM-PROTOTYPE-REF>
                    <SW-DATA-DEF-PROPS>
                      <SW-ADDR-METHOD-REF>offset</SW-ADDR-METHOD-REF>
                      <SW-BASE-TYPE-REF>sint32</SW-BASE-TYPE-REF>
                      <SW-CALIBRATION-ACCESS>READ-WRITE</SW-CALIBRATION-ACCESS>
                      <SW-CODE-SYNTAX-REF>Val_Ws32</SW-CODE-SYNTAX-REF>
                      <SW-COMPU-METHOD-REF>Time_s</SW-COMPU-METHOD-REF>
                      <SW-RECORD-LAYOUT-REF>Val_Ws32</SW-RECORD-LAYOUT-REF>
                    </SW-DATA-DEF-PROPS>
                  </SW-CALPRM-IMPL>
				  <SW-CALPRM-IMPL>
                    <SW-CALPRM-PROTOTYPE-REF>ATS_CfgDataUINT16TimerHeal_s/TmrBehvr_C</SW-CALPRM-PROTOTYPE-REF>
                    <SW-DATA-DEF-PROPS>
                      <SW-ADDR-METHOD-REF>offset</SW-ADDR-METHOD-REF>
                      <SW-BASE-TYPE-REF>uint8</SW-BASE-TYPE-REF>
                      <SW-CALIBRATION-ACCESS>READ-WRITE</SW-CALIBRATION-ACCESS>
                      <SW-CODE-SYNTAX-REF>Val_Wu8</SW-CODE-SYNTAX-REF>
                      <SW-COMPU-METHOD-REF>OneToOne</SW-COMPU-METHOD-REF>
                      <SW-RECORD-LAYOUT-REF>Val_Wu8</SW-RECORD-LAYOUT-REF>
                    </SW-DATA-DEF-PROPS>
                  </SW-CALPRM-IMPL>
				  <SW-CALPRM-IMPL>
                    <SW-CALPRM-PROTOTYPE-REF>ATS_CfgDataSINT16TimerHeal_s/TmrHeal_C</SW-CALPRM-PROTOTYPE-REF>
                    <SW-DATA-DEF-PROPS>
                      <SW-ADDR-METHOD-REF>offset</SW-ADDR-METHOD-REF>
                      <SW-BASE-TYPE-REF>sint32</SW-BASE-TYPE-REF>
                      <SW-CALIBRATION-ACCESS>READ-WRITE</SW-CALIBRATION-ACCESS>
                      <SW-CODE-SYNTAX-REF>Val_Ws32</SW-CODE-SYNTAX-REF>
                      <SW-COMPU-METHOD-REF>Time_s</SW-COMPU-METHOD-REF>
                      <SW-RECORD-LAYOUT-REF>Val_Ws32</SW-RECORD-LAYOUT-REF>
                    </SW-DATA-DEF-PROPS>
                  </SW-CALPRM-IMPL>
                </SW-CALPRM-IMPLS>
              </SW-CLASS-ATTR-IMPL>
            </SW-CLASS-ATTR-IMPLS>
            <SW-DATA-DEF-PROPS>
              <SW-CODE-SYNTAX-REF>Cl</SW-CODE-SYNTAX-REF>
            </SW-DATA-DEF-PROPS>
          </SW-CLASS>
ATS_PAVAST_5B_c
}
if($ats_U16_SpcNoHeal_s eq "TRUE")
{
$ats_Sw_Class_Instance .= <<"ATS_PAVAST_5B_d";
          <SW-CLASS>
            <SHORT-NAME>ATS_CfgDataUINT16TimerNoHeal_s</SHORT-NAME>
            <CATEGORY>STRUCTURE_MODEL</CATEGORY>
            <SW-CLASS-ATTR>
              <SW-CALPRM-PROTOTYPES>
                <SW-CALPRM-PROTOTYPE>
                  <SHORT-NAME>LimitTypeMsk_C</SHORT-NAME>
                  <CATEGORY>VALUE</CATEGORY>
                </SW-CALPRM-PROTOTYPE>
                <SW-CALPRM-PROTOTYPE>
                  <SHORT-NAME>CnvNorm_C</SHORT-NAME>
                  <CATEGORY>VALUE</CATEGORY>
                </SW-CALPRM-PROTOTYPE>
                <SW-CALPRM-PROTOTYPE>
                  <SHORT-NAME>LowLim_C</SHORT-NAME>
                  <CATEGORY>VALUE</CATEGORY>
                </SW-CALPRM-PROTOTYPE>
                <SW-CALPRM-PROTOTYPE>
                  <SHORT-NAME>UpLim_C</SHORT-NAME>
                  <CATEGORY>VALUE</CATEGORY>
                </SW-CALPRM-PROTOTYPE>
                <SW-CALPRM-PROTOTYPE>
                  <SHORT-NAME>CnvFac_C</SHORT-NAME>
                  <CATEGORY>VALUE</CATEGORY>
                </SW-CALPRM-PROTOTYPE>
                <SW-CALPRM-PROTOTYPE>
                  <SHORT-NAME>CnvOfs_C</SHORT-NAME>
                  <CATEGORY>VALUE</CATEGORY>
                </SW-CALPRM-PROTOTYPE>
                <SW-CALPRM-PROTOTYPE>
                  <SHORT-NAME>DfltVal_C</SHORT-NAME>
                  <CATEGORY>VALUE</CATEGORY>
                </SW-CALPRM-PROTOTYPE>
				<SW-CALPRM-PROTOTYPE>
                  <SHORT-NAME>TmrThrshld_C</SHORT-NAME>
                  <CATEGORY>VALUE</CATEGORY>
                </SW-CALPRM-PROTOTYPE>
				<SW-CALPRM-PROTOTYPE>
                  <SHORT-NAME>TmrBehvr_C</SHORT-NAME>
                  <CATEGORY>VALUE</CATEGORY>
                </SW-CALPRM-PROTOTYPE>
              </SW-CALPRM-PROTOTYPES>
            </SW-CLASS-ATTR>
            <SW-CLASS-ATTR-IMPLS>
              <SW-CLASS-ATTR-IMPL>
                <SHORT-NAME>ATS_CfgDataUINT16TimerNoHeal_s_STANDARD</SHORT-NAME>
                <SW-DATA-DEF-PROPS>
                  <SW-ADDR-METHOD-REF>dir</SW-ADDR-METHOD-REF>
                  <SW-CALIBRATION-ACCESS>CALIBRATION</SW-CALIBRATION-ACCESS>
                  <SW-CODE-SYNTAX-REF>ClImp</SW-CODE-SYNTAX-REF>
                </SW-DATA-DEF-PROPS>
                <SW-CALPRM-IMPLS>
                  <SW-CALPRM-IMPL>
                    <SW-CALPRM-PROTOTYPE-REF>ATS_CfgDataUINT16TimerNoHeal_s/LimitTypeMsk_C</SW-CALPRM-PROTOTYPE-REF>
                    <SW-DATA-DEF-PROPS>
                      <SW-ADDR-METHOD-REF>offset</SW-ADDR-METHOD-REF>
                      <SW-BASE-TYPE-REF>uint8</SW-BASE-TYPE-REF>
                      <SW-CALIBRATION-ACCESS>READ-WRITE</SW-CALIBRATION-ACCESS>
                      <SW-CODE-SYNTAX-REF>Val_Wu8</SW-CODE-SYNTAX-REF>
                      <SW-COMPU-METHOD-REF>OneToOne</SW-COMPU-METHOD-REF>
                      <SW-RECORD-LAYOUT-REF>Val_Wu8</SW-RECORD-LAYOUT-REF>
                    </SW-DATA-DEF-PROPS>
                  </SW-CALPRM-IMPL>
                  <SW-CALPRM-IMPL>
                    <SW-CALPRM-PROTOTYPE-REF>ATS_CfgDataUINT16TimerNoHeal_s/CnvNorm_C</SW-CALPRM-PROTOTYPE-REF>
                    <SW-DATA-DEF-PROPS>
                      <SW-ADDR-METHOD-REF>offset</SW-ADDR-METHOD-REF>
                      <SW-BASE-TYPE-REF>uint8</SW-BASE-TYPE-REF>
                      <SW-CALIBRATION-ACCESS>READ-WRITE</SW-CALIBRATION-ACCESS>
                      <SW-CODE-SYNTAX-REF>Val_Wu8</SW-CODE-SYNTAX-REF>
                      <SW-COMPU-METHOD-REF>OneToOne</SW-COMPU-METHOD-REF>
                      <SW-RECORD-LAYOUT-REF>Val_Wu8</SW-RECORD-LAYOUT-REF>
                    </SW-DATA-DEF-PROPS>
                  </SW-CALPRM-IMPL>
                  <SW-CALPRM-IMPL>
                    <SW-CALPRM-PROTOTYPE-REF>ATS_CfgDataUINT16TimerNoHeal_s/LowLim_C</SW-CALPRM-PROTOTYPE-REF>
                    <SW-DATA-DEF-PROPS>
                      <SW-ADDR-METHOD-REF>offset</SW-ADDR-METHOD-REF>
                      <SW-BASE-TYPE-REF>uint16</SW-BASE-TYPE-REF>
                      <SW-CALIBRATION-ACCESS>READ-WRITE</SW-CALIBRATION-ACCESS>
                      <SW-CODE-SYNTAX-REF>Val_Wu16</SW-CODE-SYNTAX-REF>
                      <SW-COMPU-METHOD-REF>OneToOne</SW-COMPU-METHOD-REF>
                      <SW-RECORD-LAYOUT-REF>Val_Wu16</SW-RECORD-LAYOUT-REF>
                    </SW-DATA-DEF-PROPS>
                  </SW-CALPRM-IMPL>
                  <SW-CALPRM-IMPL>
                    <SW-CALPRM-PROTOTYPE-REF>ATS_CfgDataUINT16TimerNoHeal_s/UpLim_C</SW-CALPRM-PROTOTYPE-REF>
                    <SW-DATA-DEF-PROPS>
                      <SW-ADDR-METHOD-REF>offset</SW-ADDR-METHOD-REF>
                      <SW-BASE-TYPE-REF>uint16</SW-BASE-TYPE-REF>
                      <SW-CALIBRATION-ACCESS>READ-WRITE</SW-CALIBRATION-ACCESS>
                      <SW-CODE-SYNTAX-REF>Val_Wu16</SW-CODE-SYNTAX-REF>
                      <SW-COMPU-METHOD-REF>OneToOne</SW-COMPU-METHOD-REF>
                      <SW-RECORD-LAYOUT-REF>Val_Wu16</SW-RECORD-LAYOUT-REF>
                    </SW-DATA-DEF-PROPS>
                  </SW-CALPRM-IMPL>
                  <SW-CALPRM-IMPL>
                    <SW-CALPRM-PROTOTYPE-REF>ATS_CfgDataUINT16TimerNoHeal_s/CnvFac_C</SW-CALPRM-PROTOTYPE-REF>
                    <SW-DATA-DEF-PROPS>
                      <SW-ADDR-METHOD-REF>offset</SW-ADDR-METHOD-REF>
                      <SW-BASE-TYPE-REF>sint32</SW-BASE-TYPE-REF>
                      <SW-CALIBRATION-ACCESS>READ-WRITE</SW-CALIBRATION-ACCESS>
                      <SW-CODE-SYNTAX-REF>Val_Ws32</SW-CODE-SYNTAX-REF>
                      <SW-COMPU-METHOD-REF>OneToOne</SW-COMPU-METHOD-REF>
                      <SW-RECORD-LAYOUT-REF>Val_Ws32</SW-RECORD-LAYOUT-REF>
                    </SW-DATA-DEF-PROPS>
                  </SW-CALPRM-IMPL>
                  <SW-CALPRM-IMPL>
                    <SW-CALPRM-PROTOTYPE-REF>ATS_CfgDataUINT16TimerNoHeal_s/CnvOfs_C</SW-CALPRM-PROTOTYPE-REF>
                    <SW-DATA-DEF-PROPS>
                      <SW-ADDR-METHOD-REF>offset</SW-ADDR-METHOD-REF>
                      <SW-BASE-TYPE-REF>sint16</SW-BASE-TYPE-REF>
                      <SW-CALIBRATION-ACCESS>READ-WRITE</SW-CALIBRATION-ACCESS>
                      <SW-CODE-SYNTAX-REF>Val_Ws16</SW-CODE-SYNTAX-REF>
                      <SW-COMPU-METHOD-REF>OneToOne</SW-COMPU-METHOD-REF>
                      <SW-RECORD-LAYOUT-REF>Val_Ws16</SW-RECORD-LAYOUT-REF>
                    </SW-DATA-DEF-PROPS>
                  </SW-CALPRM-IMPL>
                  <SW-CALPRM-IMPL>
                    <SW-CALPRM-PROTOTYPE-REF>ATS_CfgDataUINT16TimerNoHeal_s/DfltVal_C</SW-CALPRM-PROTOTYPE-REF>
                    <SW-DATA-DEF-PROPS>
                      <SW-ADDR-METHOD-REF>offset</SW-ADDR-METHOD-REF>
                      <SW-BASE-TYPE-REF>uint16</SW-BASE-TYPE-REF>
                      <SW-CALIBRATION-ACCESS>READ-WRITE</SW-CALIBRATION-ACCESS>
                      <SW-CODE-SYNTAX-REF>Val_Wu16</SW-CODE-SYNTAX-REF>
                      <SW-COMPU-METHOD-REF>OneToOne</SW-COMPU-METHOD-REF>
                      <SW-RECORD-LAYOUT-REF>Val_Wu16</SW-RECORD-LAYOUT-REF>
                    </SW-DATA-DEF-PROPS>
                  </SW-CALPRM-IMPL>
				  <SW-CALPRM-IMPL>
                    <SW-CALPRM-PROTOTYPE-REF>ATS_CfgDataUINT16TimerNoHeal_s/TmrThrshld_C</SW-CALPRM-PROTOTYPE-REF>
                    <SW-DATA-DEF-PROPS>
                      <SW-ADDR-METHOD-REF>offset</SW-ADDR-METHOD-REF>
                      <SW-BASE-TYPE-REF>sint32</SW-BASE-TYPE-REF>
                      <SW-CALIBRATION-ACCESS>READ-WRITE</SW-CALIBRATION-ACCESS>
                      <SW-CODE-SYNTAX-REF>Val_Ws32</SW-CODE-SYNTAX-REF>
                      <SW-COMPU-METHOD-REF>Time_s</SW-COMPU-METHOD-REF>
                      <SW-RECORD-LAYOUT-REF>Val_Ws32</SW-RECORD-LAYOUT-REF>
                    </SW-DATA-DEF-PROPS>
                  </SW-CALPRM-IMPL>
				  <SW-CALPRM-IMPL>
                    <SW-CALPRM-PROTOTYPE-REF>ATS_CfgDataUINT16TimerNoHeal_s/TmrBehvr_C</SW-CALPRM-PROTOTYPE-REF>
                    <SW-DATA-DEF-PROPS>
                      <SW-ADDR-METHOD-REF>offset</SW-ADDR-METHOD-REF>
                      <SW-BASE-TYPE-REF>uint8</SW-BASE-TYPE-REF>
                      <SW-CALIBRATION-ACCESS>READ-WRITE</SW-CALIBRATION-ACCESS>
                      <SW-CODE-SYNTAX-REF>Val_Wu8</SW-CODE-SYNTAX-REF>
                      <SW-COMPU-METHOD-REF>OneToOne</SW-COMPU-METHOD-REF>
                      <SW-RECORD-LAYOUT-REF>Val_Wu8</SW-RECORD-LAYOUT-REF>
                    </SW-DATA-DEF-PROPS>
                  </SW-CALPRM-IMPL>
                </SW-CALPRM-IMPLS>
              </SW-CLASS-ATTR-IMPL>
            </SW-CLASS-ATTR-IMPLS>
            <SW-DATA-DEF-PROPS>
              <SW-CODE-SYNTAX-REF>Cl</SW-CODE-SYNTAX-REF>
            </SW-DATA-DEF-PROPS>
          </SW-CLASS>
ATS_PAVAST_5B_d
}
if($ats_rcc_enable_s eq "TRUE")
{
$ats_Sw_Class_Instance .= <<"ATS_PAVAST_5B1";
             <SW-CLASS ID="ID_SW-CLASS_ATS_PAVAST_5B1">
                <LONG-NAME>ATS RemoteControlCoordinator data structure</LONG-NAME>
                <SHORT-NAME>ATS_RCCData_s</SHORT-NAME>
                <CATEGORY>STRUCTURE_MODEL</CATEGORY>
                <SW-CLASS-ATTR>
                  <SW-CALPRM-PROTOTYPES>
                     <SW-CALPRM-PROTOTYPE ID="ID_ATS_PAVAST_5B1_RCCEna_C">
                        <LONG-NAME>ATS RemoteControlCoordinator data element</LONG-NAME>
                        <SHORT-NAME>RCCEna_C</SHORT-NAME>
                        <CATEGORY>VALUE</CATEGORY>
                     </SW-CALPRM-PROTOTYPE>
                     <SW-CALPRM-PROTOTYPE ID="ID_ATS_PAVAST_5B1_RCCVal_C">
                        <LONG-NAME>ATS RemoteControlCoordinator data element</LONG-NAME>
                        <SHORT-NAME>RCCVal_C</SHORT-NAME>
                        <CATEGORY>VALUE</CATEGORY>
                     </SW-CALPRM-PROTOTYPE>
                  </SW-CALPRM-PROTOTYPES>
                </SW-CLASS-ATTR>
                <SW-CLASS-ATTR-IMPLS>
                  <SW-CLASS-ATTR-IMPL ID="ID84453132113211">
                     <LONG-NAME>Standard Model Implementation</LONG-NAME>
                     <SHORT-NAME>ATS_RCCData_s_STANDARD</SHORT-NAME>
                     <SW-DATA-DEF-PROPS>
                        <SW-ADDR-METHOD-REF>dir</SW-ADDR-METHOD-REF>
                        <SW-CALIBRATION-ACCESS>CALIBRATION</SW-CALIBRATION-ACCESS>
                        <SW-CODE-SYNTAX-REF>ClImp</SW-CODE-SYNTAX-REF>
                     </SW-DATA-DEF-PROPS>
                     <SW-CALPRM-IMPLS>
                        <SW-CALPRM-IMPL>
                          <SW-CALPRM-PROTOTYPE-REF>ATS_RCCData_s/RCCEna_C</SW-CALPRM-PROTOTYPE-REF>
                          <SW-DATA-DEF-PROPS>
                             <SW-ADDR-METHOD-REF>offset</SW-ADDR-METHOD-REF>
                             <SW-BASE-TYPE-REF>uint8</SW-BASE-TYPE-REF>
                             <SW-CALIBRATION-ACCESS>READ-WRITE</SW-CALIBRATION-ACCESS>
                             <SW-CODE-SYNTAX-REF>Val_Wu8</SW-CODE-SYNTAX-REF>
                             <SW-COMPU-METHOD-REF>OneToOne</SW-COMPU-METHOD-REF>
                             <SW-RECORD-LAYOUT-REF>Val_Wu8</SW-RECORD-LAYOUT-REF>
                          </SW-DATA-DEF-PROPS>
                        </SW-CALPRM-IMPL>
                        <SW-CALPRM-IMPL>
                          <SW-CALPRM-PROTOTYPE-REF>ATS_RCCData_s/RCCVal_C</SW-CALPRM-PROTOTYPE-REF>
                          <SW-DATA-DEF-PROPS>
                             <SW-ADDR-METHOD-REF>offset</SW-ADDR-METHOD-REF>
                             <SW-BASE-TYPE-REF>sint16</SW-BASE-TYPE-REF>
                             <SW-CALIBRATION-ACCESS>READ-WRITE</SW-CALIBRATION-ACCESS>
                             <SW-CODE-SYNTAX-REF>Val_Ws16</SW-CODE-SYNTAX-REF>
                             <SW-COMPU-METHOD-REF>OneToOne</SW-COMPU-METHOD-REF>
                             <SW-RECORD-LAYOUT-REF>Val_Ws16</SW-RECORD-LAYOUT-REF>
                          </SW-DATA-DEF-PROPS>
                        </SW-CALPRM-IMPL>
                     </SW-CALPRM-IMPLS>
                  </SW-CLASS-ATTR-IMPL>
                </SW-CLASS-ATTR-IMPLS>
                <SW-DATA-DEF-PROPS>
                  <SW-CODE-SYNTAX-REF>Cl</SW-CODE-SYNTAX-REF>
                </SW-DATA-DEF-PROPS>
             </SW-CLASS>
ATS_PAVAST_5B1
}

$ats_Sw_Class_Instance .= <<"ATS_PAVAST_5C";
        </SW-CLASSES>
ATS_PAVAST_5C



$ats_Sw_Class_Instance .= <<"ATS_PAVAST_5G";
      </SW-DATA-DICTIONARY-SPEC>
ATS_PAVAST_5G



#--------------------------   C o m p o n e n t   S p e c i f i c a t i o n   ----------------------

$ats_Sw_Class_Instance .= <<"ATS_PAVAST_6";
      <SW-COMPONENT-SPEC>
        <SW-COMPONENTS>
          <SW-FEATURE>
            <SHORT-NAME>ATS_Std</SHORT-NAME>
            <CATEGORY>FCT</CATEGORY>
            <SW-FEATURE-VARIANT>
              <SHORT-NAME>ATS_Std</SHORT-NAME>
            </SW-FEATURE-VARIANT>
            <SW-FEATURE-DEF>
            </SW-FEATURE-DEF>
            <SW-FEATURE-OWNED-ELEMENTS>
              <SW-FEATURE-ELEMENTS>
ATS_PAVAST_6

#-------------------------------- O w n e d   E l e m e n t s ----------------------------------------#
# calibration parameters
	if((($ats_config_h{type} eq "VT" ) || ($ats_config_h{type} eq "V_VT_MIXED"))||(($platform eq "CVP")&&($ats_rcc_enable_s eq "TRUE")))
    {
$ats_Sw_Class_Instance .= <<"ATS_PAVAST_7a";
                <SW-CALPRM-REFS>
ATS_PAVAST_7a

		if(($ats_config_h{type} eq "VT" ) || ($ats_config_h{type} eq "V_VT_MIXED"))
		{
$ats_Sw_Class_Instance .= <<"ATS_PAVAST_7";
                  <SW-CALPRM-REF>ATS_TstDemMaxEngN_C</SW-CALPRM-REF>
                  <SW-CALPRM-REF>ATS_tiTstDemHeal_C</SW-CALPRM-REF>
                  <SW-CALPRM-REF>ATS_tiTstDemMax_C</SW-CALPRM-REF>
                  <SW-CALPRM-REF>ATS_TstDemMaxVSSCDV_C</SW-CALPRM-REF>
                  <SW-CALPRM-REF>ATS_TmrBehaviour_C</SW-CALPRM-REF>
                  <SW-CALPRM-REF>ATS_Standby_Disabled_C</SW-CALPRM-REF>
ATS_PAVAST_7
		}
		if(($platform eq "CVP")&&($ats_rcc_enable_s eq "TRUE"))
		{
$ats_Sw_Class_Instance .= <<"ATS_PAVAST_7b";
		<SW-CALPRM-REF>ATS_stRCCToolOn_C</SW-CALPRM-REF>
ATS_PAVAST_7b
		}
$ats_Sw_Class_Instance .= <<"ATS_PAVAST_7c";
                </SW-CALPRM-REFS>
ATS_PAVAST_7c
	}



$ats_Sw_Class_Instance .= <<"ATS_PAVAST_8";
                     <SW-CLASS-INSTANCE-REFS>
ATS_PAVAST_8

    foreach $loop (sort keys %{$valid_ats_element_name_ptr})
    {
        my $tmp_loop = Convert_Name($loop,$platform);

        if(($valid_ats_element_name_ptr->{$loop}->{type} eq "VT") ||
           ($valid_ats_element_name_ptr->{$loop}->{type} eq "V_VT_MIXED"))
        {
            $ats_Sw_Class_Instance .= " " x 6 . "<SW-CLASS-INSTANCE-REF>" . $tmp_loop . "</SW-CLASS-INSTANCE-REF>" . "\n";
			if(($ats_rcc_enable_s eq "TRUE")&&($platform eq "CVP"))
			{
				my $tmp_rcc_loop = Convert_RCC_Name($loop,$platform);

				$ats_Sw_Class_Instance .= " " x 6 . "<SW-CLASS-INSTANCE-REF>" . $tmp_rcc_loop . "</SW-CLASS-INSTANCE-REF>" . "\n";
			}
        }

        if(($ats_rcc_enable_s eq "TRUE")&&($platform eq "PCP"))
        {
            my $tmp_rcc_loop = Convert_RCC_Name($loop,$platform);

            $ats_Sw_Class_Instance .= " " x 6 . "<SW-CLASS-INSTANCE-REF>" . $tmp_rcc_loop . "</SW-CLASS-INSTANCE-REF>" . "\n";
        }
    }

    foreach $loop (sort keys %{$valid_ats_sensor_element_name_ptr})
    {
        my $tmp_loop = Convert_Name($loop,$platform);

        if(($valid_ats_sensor_element_name_ptr->{$loop}->{type} eq "VT") ||
           ($valid_ats_sensor_element_name_ptr->{$loop}->{type} eq "V_VT_MIXED"))
        {
            $ats_Sw_Class_Instance .= " " x 6 . "<SW-CLASS-INSTANCE-REF>" . $tmp_loop . "</SW-CLASS-INSTANCE-REF>" . "\n";
			if(($ats_rcc_enable_s eq "TRUE")&&($platform eq "CVP"))
			{
				my $tmp_rcc_loop = Convert_RCC_Name($loop,$platform);

				$ats_Sw_Class_Instance .= " " x 6 . "<SW-CLASS-INSTANCE-REF>" . $tmp_rcc_loop . "</SW-CLASS-INSTANCE-REF>" . "\n";
			}
        }
        if(($ats_rcc_enable_s eq "TRUE")&&($platform eq "PCP"))
        {
            my $tmp_rcc_loop = Convert_RCC_Name($loop,$platform);

            $ats_Sw_Class_Instance .= " " x 6 . "<SW-CLASS-INSTANCE-REF>" . $tmp_rcc_loop . "</SW-CLASS-INSTANCE-REF>" . "\n";
        }
    }

$ats_Sw_Class_Instance .= <<"ATS_PAVAST_9";
                     </SW-CLASS-INSTANCE-REFS>
ATS_PAVAST_9

$ats_Sw_Class_Instance .= <<"ATS_PAVAST_9D";
                <SW-CLASS-REFS>
ATS_PAVAST_9D


    if(($ats_S16_s eq "TRUE")||($ats_rcc_enable_s eq "TRUE"))
    {
$ats_Sw_Class_Instance .= <<"ATS_PAVAST_9E";
                  <SW-CLASS-REF>ATS_CfgData_s</SW-CLASS-REF>
ATS_PAVAST_9E
    }

    if($ats_U16_s eq "TRUE")
    {
$ats_Sw_Class_Instance .= <<"ATS_PAVAST_9F";
                  <SW-CLASS-REF>ATS_CfgDataUint16_s</SW-CLASS-REF>
ATS_PAVAST_9F
    }

#Superset structure should be always owned
$ats_Sw_Class_Instance .= <<"ATS_PAVAST_9F_a";
                  <SW-CLASS-REF>ATS_CfgDataSINT16TimerHeal_s</SW-CLASS-REF>
ATS_PAVAST_9F_a

	if($ats_S16_SpcNoHeal_s eq "TRUE")
	{
$ats_Sw_Class_Instance .= <<"ATS_PAVAST_9F_b";
                  <SW-CLASS-REF>ATS_CfgDataSINT16TimerNoHeal_s</SW-CLASS-REF>
ATS_PAVAST_9F_b
	}
	if($ats_U16_SpcHeal_s eq "TRUE")
	{
$ats_Sw_Class_Instance .= <<"ATS_PAVAST_9F_c";
                  <SW-CLASS-REF>ATS_CfgDataUINT16TimerHeal_s</SW-CLASS-REF>
ATS_PAVAST_9F_c
	}
	if($ats_U16_SpcNoHeal_s eq "TRUE")
	{
$ats_Sw_Class_Instance .= <<"ATS_PAVAST_9F_d";
                  <SW-CLASS-REF>ATS_CfgDataUINT16TimerNoHeal_s</SW-CLASS-REF>
ATS_PAVAST_9F_d
	}

    if($ats_rcc_enable_s eq "TRUE")
    {
$ats_Sw_Class_Instance .= <<"ATS_PAVAST_9F1";
                  <SW-CLASS-REF>ATS_RCCData_s</SW-CLASS-REF>
ATS_PAVAST_9F1
    }

$ats_Sw_Class_Instance .= <<"ATS_PAVAST_9G";
                </SW-CLASS-REFS>
ATS_PAVAST_9G


#data constraints

	if(($platform eq "CVP")&&($ats_rcc_enable_s eq "TRUE"))
		{
$ats_Sw_Class_Instance .= <<"ATS_PAVAST_7b";
				<SW-DATA-CONSTR-REFS>
					<SW-DATA-CONSTR-REF>ATS_stRCCToolOn_C_CNS</SW-DATA-CONSTR-REF>
				</SW-DATA-CONSTR-REFS>
ATS_PAVAST_7b
		}

$ats_Sw_Class_Instance .= <<"ATS_PAVAST_9Gba";
					<SW-SERVICE-REFS>
ATS_PAVAST_9Gba

if($ats_rcc_enable_s eq "TRUE")
{
$ats_Sw_Class_Instance .= <<"ATS_PAVAST_9Gba";
						
						<SW-SERVICE-REF>ATS_RCC_Proc</SW-SERVICE-REF>
ATS_PAVAST_9Gba

	if($platform eq "CVP")
	{
$ats_Sw_Class_Instance .= <<"ATS_PAVAST_9Gb";
						
						<SW-SERVICE-REF>ATS_RCC_Funk</SW-SERVICE-REF>
						<SW-SERVICE-REF>ATS_RCC_Proc_Ini</SW-SERVICE-REF>
ATS_PAVAST_9Gb
	}
}

$ats_Sw_Class_Instance .= <<"ATS_PAVAST_9Gc";
		<SW-SERVICE-REF>ATS_CallBackFunc_monitoring</SW-SERVICE-REF>
ATS_PAVAST_9Gc

$ats_Sw_Class_Instance .= <<"ATS_PAVAST_9Gc";
	</SW-SERVICE-REFS>
ATS_PAVAST_9Gc



$ats_Sw_Class_Instance .= <<"ATS_PAVAST_9H";
                <SW-SYSTEMCONST-REFS>
ATS_PAVAST_9H


#removed the sensors part and added the specific timer system constants
if($ats_num_sysconst_s > 0)
{
    foreach $loop (sort keys %{$valid_ats_element_name_ptr})
    {
        if($valid_ats_element_name_ptr->{$loop}->{ATS_SYS_CONST_GEN} eq "TRUE")
        {
$ats_Sw_Class_Instance .= "                   <SW-SYSTEMCONST-REF>" . $loop . "_LimTypeMsk</SW-SYSTEMCONST-REF>";
$ats_Sw_Class_Instance .= "                   <SW-SYSTEMCONST-REF>" . $loop . "_CnvNorm</SW-SYSTEMCONST-REF>";
$ats_Sw_Class_Instance .= "                   <SW-SYSTEMCONST-REF>" . $loop . "_LowLim</SW-SYSTEMCONST-REF>";
$ats_Sw_Class_Instance .= "                   <SW-SYSTEMCONST-REF>" . $loop . "_UpLim</SW-SYSTEMCONST-REF>";
$ats_Sw_Class_Instance .= "                   <SW-SYSTEMCONST-REF>" . $loop . "_CnvFac</SW-SYSTEMCONST-REF>";
$ats_Sw_Class_Instance .= "                   <SW-SYSTEMCONST-REF>" . $loop . "_CnvOfs</SW-SYSTEMCONST-REF>";
$ats_Sw_Class_Instance .= "                   <SW-SYSTEMCONST-REF>" . $loop . "_StByDflt</SW-SYSTEMCONST-REF>";
			if($valid_ats_element_name_ptr->{$loop}->{ATS_SPC_TMR} eq "ENABLE")
			{
$ats_Sw_Class_Instance .= "                   <SW-SYSTEMCONST-REF>" . $loop . "_SpcThdTme</SW-SYSTEMCONST-REF>";
$ats_Sw_Class_Instance .= "                   <SW-SYSTEMCONST-REF>" . $loop . "_SpcTmrBehvr</SW-SYSTEMCONST-REF>";
				if($valid_ats_element_name_ptr->{$loop}->{ATS_SPCTMR_HEALING} eq "ENABLE")
				{
$ats_Sw_Class_Instance .= "                   <SW-SYSTEMCONST-REF>" . $loop . "_SpcHealTme</SW-SYSTEMCONST-REF>";
				}
			}
        }
    }
}


$ats_Sw_Class_Instance .= <<"ATS_PAVAST_9J";
<SW-SYSTEMCONST-REF>ATS_SPCTMR_SC</SW-SYSTEMCONST-REF>
<SW-SYSTEMCONST-REF>ATS_RCCACT_SC</SW-SYSTEMCONST-REF>
<SW-SYSTEMCONST-REF>ATS_RCCSUPPORT</SW-SYSTEMCONST-REF>
                </SW-SYSTEMCONST-REFS>
ATS_PAVAST_9J

$ats_Sw_Class_Instance .= <<"ATS_PAVAST_9Gb";
               	<SW-VARIABLE-REFS>
ATS_PAVAST_9Gb

if($platform eq "CVP")
{

if($ats_rcc_enable_s eq "TRUE")
	{	
$ats_Sw_Class_Instance .= <<"ATS_PAVAST_9Gcd";
						<SW-VARIABLE-REF>ATS_ctCurRunTstRCC</SW-VARIABLE-REF>
ATS_PAVAST_9Gcd

$ats_Sw_Class_Instance .= <<"ATS_PAVAST_9Gc";
						<SW-VARIABLE-REF>ATS_stRCC</SW-VARIABLE-REF>
ATS_PAVAST_9Gc

	}
}

if ($SpcTmrEleCount > 0)
{
$ats_Sw_Class_Instance .= <<"ATS_PAVAST_9J_A";

						<SW-VARIABLE-REF>ATS_stMonTimeLimitSpc</SW-VARIABLE-REF>

ATS_PAVAST_9J_A
}
$ats_Sw_Class_Instance .= <<"ATS_PAVAST_9Gd";
				</SW-VARIABLE-REFS>
ATS_PAVAST_9Gd


$ats_Sw_Class_Instance .= <<"ATS_PAVAST_9K";
              </SW-FEATURE-ELEMENTS>
            </SW-FEATURE-OWNED-ELEMENTS>
            <SW-FEATURE-INTERFACES>
              <SW-FEATURE-INTERFACE>
                <SHORT-NAME>ATS_Std_Ex</SHORT-NAME>
                <CATEGORY>EXPORT</CATEGORY>
                <SW-INTERFACE-EXPORTS>
                  <SW-INTERFACE-EXPORT>
                    <SW-INTERFACE-EXPORT-SCOPE>
                      <SW-INTERFACE-EXPORT-LEVEL>Global</SW-INTERFACE-EXPORT-LEVEL>
                          </SW-INTERFACE-EXPORT-SCOPE>
                      <SW-FEATURE-ELEMENTS>
ATS_PAVAST_9K


    if(($ats_config_h{type} eq "VT" ) || ($ats_config_h{type} eq "V_VT_MIXED"))
    {
$ats_Sw_Class_Instance .= <<"ATS_PAVAST_10";
                      <SW-CALPRM-REFS>
                        <SW-CALPRM-REF>ATS_TstDemMaxEngN_C</SW-CALPRM-REF>
                        <SW-CALPRM-REF>ATS_tiTstDemHeal_C</SW-CALPRM-REF>
                        <SW-CALPRM-REF>ATS_tiTstDemMax_C</SW-CALPRM-REF>
                        <SW-CALPRM-REF>ATS_TstDemMaxVSSCDV_C</SW-CALPRM-REF>
                        <SW-CALPRM-REF>ATS_TmrBehaviour_C</SW-CALPRM-REF>
                        <SW-CALPRM-REF>ATS_Standby_Disabled_C</SW-CALPRM-REF>
                      </SW-CALPRM-REFS>
ATS_PAVAST_10
    }

$ats_Sw_Class_Instance .= <<"ATS_PAVAST_11";

                      <SW-CLASS-INSTANCE-REFS>
ATS_PAVAST_11

    foreach $loop (sort keys %{$valid_ats_element_name_ptr})
    {
        my $tmp_loop = Convert_Name($loop,$platform);

        if(($valid_ats_element_name_ptr->{$loop}->{type} eq "VT" ) ||
           ($valid_ats_element_name_ptr->{$loop}->{type} eq "V_VT_MIXED"))
        {
            $ats_Sw_Class_Instance .= " " x 6 . "<SW-CLASS-INSTANCE-REF>" . $tmp_loop . "</SW-CLASS-INSTANCE-REF>" . "\n";
			if(($ats_rcc_enable_s eq "TRUE")&&($platform eq "CVP"))
			{
				my $tmp_rcc_loop = Convert_RCC_Name($loop,$platform);

				$ats_Sw_Class_Instance .= " " x 6 . "<SW-CLASS-INSTANCE-REF>" . $tmp_rcc_loop . "</SW-CLASS-INSTANCE-REF>" . "\n";
			}
        }

        if(($ats_rcc_enable_s eq "TRUE")&&($platform eq "PCP"))
        {
            my $tmp_rcc_loop = Convert_RCC_Name($loop,$platform);

            $ats_Sw_Class_Instance .= " " x 6 . "<SW-CLASS-INSTANCE-REF>" . $tmp_rcc_loop . "</SW-CLASS-INSTANCE-REF>" . "\n";
        }

    }

    foreach $loop (sort keys %{$valid_ats_sensor_element_name_ptr})
    {
        my $tmp_loop = Convert_Name($loop,$platform);

        if(($valid_ats_sensor_element_name_ptr->{$loop}->{type} eq "VT" ) ||
           ($valid_ats_sensor_element_name_ptr->{$loop}->{type} eq "V_VT_MIXED"))
        {
            $ats_Sw_Class_Instance .= " " x 6 . "<SW-CLASS-INSTANCE-REF>" . $tmp_loop . "</SW-CLASS-INSTANCE-REF>" . "\n";
			if(($ats_rcc_enable_s eq "TRUE")&&($platform eq "CVP"))
			{
				my $tmp_rcc_loop = Convert_RCC_Name($loop,$platform);

				$ats_Sw_Class_Instance .= " " x 6 . "<SW-CLASS-INSTANCE-REF>" . $tmp_rcc_loop . "</SW-CLASS-INSTANCE-REF>" . "\n";
			}
        }

       if(($ats_rcc_enable_s eq "TRUE")&&($platform eq "PCP"))
        {
            my $tmp_rcc_loop = Convert_RCC_Name($loop,$platform);

            $ats_Sw_Class_Instance .= " " x 6 . "<SW-CLASS-INSTANCE-REF>" . $tmp_rcc_loop . "</SW-CLASS-INSTANCE-REF>" . "\n";
        }
    }

$ats_Sw_Class_Instance .= <<"ATS_PAVAST_12";
                      </SW-CLASS-INSTANCE-REFS>
                      <SW-CLASS-REFS>
ATS_PAVAST_12

if(($ats_S16_s eq "TRUE")||($ats_rcc_enable_s eq "TRUE"))
{
$ats_Sw_Class_Instance .= <<"ATS_PAVAST_12A";
                        <SW-CLASS-REF>ATS_CfgData_s</SW-CLASS-REF>
ATS_PAVAST_12A
}

if($ats_U16_s eq "TRUE")
{
$ats_Sw_Class_Instance .= <<"ATS_PAVAST_12B";
                        <SW-CLASS-REF>ATS_CfgDataUint16_s</SW-CLASS-REF>
ATS_PAVAST_12B
}

#superset structure always exported
$ats_Sw_Class_Instance .= <<"ATS_PAVAST_12B_a";
                  <SW-CLASS-REF>ATS_CfgDataSINT16TimerHeal_s</SW-CLASS-REF>
ATS_PAVAST_12B_a

if($ats_S16_SpcNoHeal_s eq "TRUE")
{
$ats_Sw_Class_Instance .= <<"ATS_PAVAST_12B_b";
                  <SW-CLASS-REF>ATS_CfgDataSINT16TimerNoHeal_s</SW-CLASS-REF>
ATS_PAVAST_12B_b
}
if($ats_U16_SpcHeal_s eq "TRUE")
{
$ats_Sw_Class_Instance .= <<"ATS_PAVAST_12B_c";
                  <SW-CLASS-REF>ATS_CfgDataUINT16TimerHeal_s</SW-CLASS-REF>
ATS_PAVAST_12B_c
}
if($ats_U16_SpcNoHeal_s eq "TRUE")
{
$ats_Sw_Class_Instance .= <<"ATS_PAVAST_12B_d";
                  <SW-CLASS-REF>ATS_CfgDataUINT16TimerNoHeal_s</SW-CLASS-REF>
ATS_PAVAST_12B_d
}
if($ats_rcc_enable_s eq "TRUE")
{
$ats_Sw_Class_Instance .= <<"ATS_PAVAST_12B1";
                        <SW-CLASS-REF>ATS_RCCData_s</SW-CLASS-REF>
ATS_PAVAST_12B1
}


$ats_Sw_Class_Instance .= <<"ATS_PAVAST_12C";
                      </SW-CLASS-REFS>
ATS_PAVAST_12C

$ats_Sw_Class_Instance .= <<"ATS_PAVAST_12D";
                <SW-SERVICE-REFS>
						<SW-SERVICE-REF>ATS_CallBackFunc_monitoring</SW-SERVICE-REF>
				</SW-SERVICE-REFS>
ATS_PAVAST_12D

$ats_Sw_Class_Instance .= <<"ATS_PAVAST_10A";
            <SW-SYSTEMCONST-REFS>
ATS_PAVAST_10A
#removed the sensors part and added the specific timer system constants
    if($ats_num_sysconst_s > 0)
    {
    foreach $loop (sort keys %{$valid_ats_element_name_ptr})
    {
        if($valid_ats_element_name_ptr->{$loop}->{ATS_SYS_CONST_GEN} eq "TRUE")
        {

$ats_Sw_Class_Instance .= "               <SW-SYSTEMCONST-REF>" . $loop . "_LimTypeMsk</SW-SYSTEMCONST-REF>";
$ats_Sw_Class_Instance .= "               <SW-SYSTEMCONST-REF>" . $loop . "_CnvNorm</SW-SYSTEMCONST-REF>";
$ats_Sw_Class_Instance .= "               <SW-SYSTEMCONST-REF>" . $loop . "_LowLim</SW-SYSTEMCONST-REF>";
$ats_Sw_Class_Instance .= "               <SW-SYSTEMCONST-REF>" . $loop . "_UpLim</SW-SYSTEMCONST-REF>";
$ats_Sw_Class_Instance .= "               <SW-SYSTEMCONST-REF>" . $loop . "_CnvFac</SW-SYSTEMCONST-REF>";
$ats_Sw_Class_Instance .= "               <SW-SYSTEMCONST-REF>" . $loop . "_CnvOfs</SW-SYSTEMCONST-REF>";
$ats_Sw_Class_Instance .= "               <SW-SYSTEMCONST-REF>" . $loop . "_StByDflt</SW-SYSTEMCONST-REF>";
			if($valid_ats_element_name_ptr->{$loop}->{ATS_SPC_TMR} eq "ENABLE")
			{
$ats_Sw_Class_Instance .= "                   <SW-SYSTEMCONST-REF>" . $loop . "_SpcThdTme</SW-SYSTEMCONST-REF>";
$ats_Sw_Class_Instance .= "                   <SW-SYSTEMCONST-REF>" . $loop . "_SpcTmrBehvr</SW-SYSTEMCONST-REF>";
				if($valid_ats_element_name_ptr->{$loop}->{ATS_SPCTMR_HEALING} eq "ENABLE")
				{
$ats_Sw_Class_Instance .= "                   <SW-SYSTEMCONST-REF>" . $loop . "_SpcHealTme</SW-SYSTEMCONST-REF>";
				}
			}
        }
    }
}
    $ats_Sw_Class_Instance .= <<"ATS_PAVAST_10B";
          <SW-SYSTEMCONST-REF>ATS_SPCTMR_SC</SW-SYSTEMCONST-REF>
		  <SW-SYSTEMCONST-REF>ATS_RCCACT_SC</SW-SYSTEMCONST-REF>
		  <SW-SYSTEMCONST-REF>ATS_RCCSUPPORT</SW-SYSTEMCONST-REF>
                </SW-SYSTEMCONST-REFS>
ATS_PAVAST_10B

$ats_Sw_Class_Instance .= <<"ATS_PAVAST_12F";
              			<SW-VARIABLE-REFS>
ATS_PAVAST_12F

if($platform eq "CVP")
{
   if($ats_rcc_enable_s eq "TRUE")
	{	
$ats_Sw_Class_Instance .= <<"ATS_PAVAST_12E";
						<SW-VARIABLE-REF>ATS_ctCurRunTstRCC</SW-VARIABLE-REF>
ATS_PAVAST_12E

$ats_Sw_Class_Instance .= <<"ATS_PAVAST_12F";
						<SW-VARIABLE-REF>ATS_stRCC</SW-VARIABLE-REF>
ATS_PAVAST_12F
	}
}

if ($SpcTmrEleCount > 0)
{
$ats_Sw_Class_Instance .= <<"ATS_PAVAST_10C";
		<SW-VARIABLE-REF>ATS_stMonTimeLimitSpc</SW-VARIABLE-REF>
ATS_PAVAST_10C
}


$ats_Sw_Class_Instance .= <<"ATS_PAVAST_12G";
				</SW-VARIABLE-REFS>
ATS_PAVAST_12G


$ats_Sw_Class_Instance .= <<"ATS_PAVAST_12Z_a";
                    </SW-FEATURE-ELEMENTS>
                  </SW-INTERFACE-EXPORT>
                </SW-INTERFACE-EXPORTS>
              </SW-FEATURE-INTERFACE>
ATS_PAVAST_12Z_a

if(($ats_mcop_enable_s ne "FALSE")&&($callback_defined eq "TRUE"))
{
$ats_Sw_Class_Instance .= <<"ATS_PAVAST_12Z_a";
                   <SW-FEATURE-INTERFACE>
				    <SHORT-NAME>ATS_Std_Im</SHORT-NAME>
					 <CATEGORY>IMPORT</CATEGORY>
					  <SW-INTERFACE-IMPORTS>
						<SW-INTERFACE-IMPORT>
						 <SW-FEATURE-ELEMENTS>
						  <SW-SERVICE-REFS>
ATS_PAVAST_12Z_a

for ($i=0;$i <= $ats_numOfElements_s;$i++)
    {
        if($ats_callback_func_array[$i] ne "NULL")
        {
			my $index;
		    my $cbk = $ats_callback_func_array[$i];
			my $alreadyexsists = "FALSE";
			for($index=0;$index < $i;$index++)
			{
				if($ats_callback_func_array[$index] eq $cbk)
				{
					$alreadyexsists = "TRUE";
				}
			}
		    $callback_defined = "TRUE";
			if(($alreadyexsists eq "FALSE")&&($ats_callback_func_array[$i] ne "ATS_RCC_Funk"))
			{
$ats_Sw_Class_Instance .= <<"ATS_PAVAST_12Z_b";
								<SW-SERVICE-REF>$ats_callback_func_array[$i]</SW-SERVICE-REF>
ATS_PAVAST_12Z_b
            }
        }
	}
$ats_Sw_Class_Instance .= <<"ATS_PAVAST_12Z_c";
								</SW-SERVICE-REFS>
							</SW-FEATURE-ELEMENTS>
						</SW-INTERFACE-IMPORT>
					</SW-INTERFACE-IMPORTS>
				  </SW-FEATURE-INTERFACE>
ATS_PAVAST_12Z_c
}
$ats_Sw_Class_Instance .= <<"ATS_PAVAST_12Z_e";
            </SW-FEATURE-INTERFACES>
          </SW-FEATURE>
        </SW-COMPONENTS>
      </SW-COMPONENT-SPEC>
      ##SW-INSTANCE-TREE##
	  ##SW-COLLECTION-TREE##
    </SW-SYSTEM>
  </SW-SYSTEMS>
</MSRSW>
ATS_PAVAST_12Z_e

$PaVaSt = $ats_Sw_Class_Instance;


#--------------------------   P a V a L a   --------------------------------------------------------

foreach $lang ("de", "en", "fr", "it")
{
$ats_PaVaLa_Instance{$lang} = <<"ATS_PAVALA_0";
<?xml version="1.0" encoding="ISO-8859-1"?>
    <!DOCTYPE MSRSW PUBLIC "-//MSR//DTD MSR SOFTWARE DTD:V2.2.2:RB17:LAI:IAI:XML:MSRSW.DTD//EN"
    "msrsw_v222_rb17.xml.dtd">
    <MSRSW>
      <CATEGORY>PaVaLa</CATEGORY>
      <SW-SYSTEMS>
      <SW-SYSTEM ID="ID48226248894364">
         <LONG-NAME>EDC/ME(D) 17</LONG-NAME>
         <SHORT-NAME>MEDC17</SHORT-NAME>
         <SW-DATA-DICTIONARY-SPEC>
ATS_PAVALA_0

#Since the global configuration calibration variables are already defined in Label Database, it is removed

#------------------------ S W    S Y S T E M    C O N S T A N T S   --------------------------------#

#long names of system constants generated due to ATS_SYS_CONST_GEN feature

    if($ats_num_sysconst_s > 0)
	{
$ats_PaVaLa_Instance{$lang} .= <<"ATS_PAVALA_2A";
           <SW-SYSTEMCONSTS>
ATS_PAVALA_2A
		foreach $loop (sort keys %{$valid_ats_element_name_ptr})
		{
			if($valid_ats_element_name_ptr->{$loop}->{ATS_SYS_CONST_GEN} eq "TRUE")
			{
$ats_PaVaLa_Instance{$lang} .="     <SW-SYSTEMCONST ID=\"ID_SW-SYSTEMCONST_".$loop."_LimTypeMsk\">";
				if ($lang eq "en")
				{
					$ats_PaVaLa_Instance{$lang} .= "               <LONG-NAME>Tester demand monitoring enable mask for actuator test ".$loop."</LONG-NAME>\n"
				}
$ats_PaVaLa_Instance{$lang} .="<SHORT-NAME>".$loop."_LimTypeMsk</SHORT-NAME>";
$ats_PaVaLa_Instance{$lang} .="</SW-SYSTEMCONST>";

$ats_PaVaLa_Instance{$lang} .="     <SW-SYSTEMCONST ID=\"ID_SW-SYSTEMCONST_".$loop."_CnvNorm\">";
				if ($lang eq "en")
				{
					$ats_PaVaLa_Instance{$lang} .= "               <LONG-NAME>Conversion norm used for conversion to/from internal scaling for actuator test ".$loop."</LONG-NAME>\n"
				}
$ats_PaVaLa_Instance{$lang} .="<SHORT-NAME>".$loop."_CnvNorm</SHORT-NAME>";
$ats_PaVaLa_Instance{$lang} .="</SW-SYSTEMCONST>";

$ats_PaVaLa_Instance{$lang} .="     <SW-SYSTEMCONST ID=\"ID_SW-SYSTEMCONST_".$loop."_LowLim\">";
				if ($lang eq "en")
				{
					$ats_PaVaLa_Instance{$lang} .= "               <LONG-NAME>Lower limit for monitoring for actuator test ".$loop."</LONG-NAME>\n"
				}
$ats_PaVaLa_Instance{$lang} .="<SHORT-NAME>".$loop."_LowLim</SHORT-NAME>";
$ats_PaVaLa_Instance{$lang} .="</SW-SYSTEMCONST>";

$ats_PaVaLa_Instance{$lang} .="     <SW-SYSTEMCONST ID=\"ID_SW-SYSTEMCONST_".$loop."_UpLim\">";
				if ($lang eq "en")
				{
					$ats_PaVaLa_Instance{$lang} .= "               <LONG-NAME>Upper limit for monitoring for actuator test ".$loop."</LONG-NAME>\n"
				}
$ats_PaVaLa_Instance{$lang} .="<SHORT-NAME>".$loop."_UpLim</SHORT-NAME>";
$ats_PaVaLa_Instance{$lang} .="</SW-SYSTEMCONST>";

$ats_PaVaLa_Instance{$lang} .="     <SW-SYSTEMCONST ID=\"ID_SW-SYSTEMCONST_".$loop."_CnvFac\">";
				if ($lang eq "en")
				{
					$ats_PaVaLa_Instance{$lang} .= "               <LONG-NAME>Factor used for conversion to/from internal scaling for actuator test ".$loop."</LONG-NAME>\n"
				}
$ats_PaVaLa_Instance{$lang} .="<SHORT-NAME>".$loop."_CnvFac</SHORT-NAME>";
$ats_PaVaLa_Instance{$lang} .="</SW-SYSTEMCONST>";

$ats_PaVaLa_Instance{$lang} .="     <SW-SYSTEMCONST ID=\"ID_SW-SYSTEMCONST_".$loop."_CnvOfs\">";
				if ($lang eq "en")
				{
					$ats_PaVaLa_Instance{$lang} .= "               <LONG-NAME>Offset used for conversion to/from internal scaling for actuator test ".$loop."</LONG-NAME>\n"
				}
$ats_PaVaLa_Instance{$lang} .="<SHORT-NAME>".$loop."_CnvOfs</SHORT-NAME>";
$ats_PaVaLa_Instance{$lang} .="</SW-SYSTEMCONST>";

$ats_PaVaLa_Instance{$lang} .="     <SW-SYSTEMCONST ID=\"ID_SW-SYSTEMCONST_".$loop."_StByDflt\">";
				if ($lang eq "en")
				{
					$ats_PaVaLa_Instance{$lang} .= "               <LONG-NAME>Default value for standbytest for actuator test ".$loop."</LONG-NAME>\n"
				}
$ats_PaVaLa_Instance{$lang} .="<SHORT-NAME>".$loop."_StByDflt</SHORT-NAME>";
$ats_PaVaLa_Instance{$lang} .="</SW-SYSTEMCONST>";

				if($valid_ats_element_name_ptr->{$loop}->{ATS_SPC_TMR} eq "ENABLE")
				{
$ats_PaVaLa_Instance{$lang} .="     <SW-SYSTEMCONST ID=\"ID_SW-SYSTEMCONST_".$loop."_SpcThdTme\">";
					if ($lang eq "en")
					{
						$ats_PaVaLa_Instance{$lang} .= "               <LONG-NAME>Threshold Value for specific timer for actuator test ".$loop."</LONG-NAME>\n"
					}
$ats_PaVaLa_Instance{$lang} .="<SHORT-NAME>".$loop."_SpcThdTme</SHORT-NAME>";
$ats_PaVaLa_Instance{$lang} .="</SW-SYSTEMCONST>";

$ats_PaVaLa_Instance{$lang} .="     <SW-SYSTEMCONST ID=\"ID_SW-SYSTEMCONST_".$loop."_SpcTmrBehvr\">";
					if ($lang eq "en")
					{
						$ats_PaVaLa_Instance{$lang} .= "               <LONG-NAME>Timer Behaviour for specific timer for actuator test ".$loop."</LONG-NAME>\n"
					}
$ats_PaVaLa_Instance{$lang} .="<SHORT-NAME>".$loop."_SpcTmrBehvr</SHORT-NAME>";
$ats_PaVaLa_Instance{$lang} .="</SW-SYSTEMCONST>";

					if($valid_ats_element_name_ptr->{$loop}->{ATS_SPCTMR_HEALING} eq "ENABLE")
					{
$ats_PaVaLa_Instance{$lang} .="     <SW-SYSTEMCONST ID=\"ID_SW-SYSTEMCONST_".$loop."_SpcHealTme\">";
						if ($lang eq "en")
						{
							$ats_PaVaLa_Instance{$lang} .= "               <LONG-NAME>Healing time for specific timer for actuator test ".$loop."</LONG-NAME>\n"
						}
$ats_PaVaLa_Instance{$lang} .="<SHORT-NAME>".$loop."_SpcHealTme</SHORT-NAME>";
$ats_PaVaLa_Instance{$lang} .="</SW-SYSTEMCONST>";
					}

				}
			}
		}
$ats_PaVaLa_Instance{$lang} .= <<"ATS_PAVALA_2D";
           </SW-SYSTEMCONSTS>
ATS_PAVALA_2D
	}


$ats_PaVaLa_Instance{$lang} .= <<"ATS_PAVALA_2";
           <SW-CLASS-INSTANCES>
ATS_PAVALA_2

    foreach $loop (sort keys %{$valid_ats_element_name_ptr})
    {
        if(($valid_ats_element_name_ptr->{$loop}->{type} eq "VT") ||
           ($valid_ats_element_name_ptr->{$loop}->{type} eq "V_VT_MIXED"))
        {

        my $tmp_loop = Convert_Name($loop,$platform);


#--------------------------   S W   C l a s s   I n s t a n c e  A c t u a t o r s  ---------------------------------

$ats_PaVaLa_Instance{$lang} .= <<"ATS_PAVALA_3_1";
             <SW-CLASS-INSTANCE ID="ID_SW-CLASS-INSTANCE_$tmp_loop">
ATS_PAVALA_3_1
            if ($lang eq "en")
            {
                $ats_PaVaLa_Instance{$lang} .= "                <LONG-NAME>Actuator test $tmp_loop</LONG-NAME>\n";
            }
            elsif ($lang eq "de")
            {
                $ats_PaVaLa_Instance{$lang} .= "                <LONG-NAME>Steller Test $tmp_loop</LONG-NAME>\n";
            }
            elsif ($lang eq "fr")
            {
                $ats_PaVaLa_Instance{$lang} .= "                <LONG-NAME>Test des actuateurs $tmp_loop</LONG-NAME>\n";
            }
            elsif ($lang eq "it")
            {
               $ats_PaVaLa_Instance{$lang} .= "                <LONG-NAME>Test dell\'attuatore $tmp_loop</LONG-NAME>\n";
            }
$ats_PaVaLa_Instance{$lang} .= <<"ATS_PAVALA_3_2";
                <SHORT-NAME>$tmp_loop</SHORT-NAME>
                <CATEGORY>STRUCTURE</CATEGORY>
             </SW-CLASS-INSTANCE>
ATS_PAVALA_3_2

        } # if ("VT or "V_VT_MIXED")
    } # foreach


if($ats_rcc_enable_s eq "TRUE")
{
    foreach $loop (sort keys %{$valid_ats_sensor_element_name_ptr})
    {
        if(($valid_ats_sensor_element_name_ptr->{$loop}->{type} eq "VT") ||
           ($valid_ats_sensor_element_name_ptr->{$loop}->{type} eq "V_VT_MIXED"))
        {

        my $tmp_loop = Convert_Name($loop,$platform);


#--------------------------   S W   C l a s s   I n s t a n c e  S e n s o r s ---------------------------------

$ats_PaVaLa_Instance{$lang} .= <<"ATS_PAVALA_3_1";
             <SW-CLASS-INSTANCE ID="ID_SW-CLASS-INSTANCE_$tmp_loop">
ATS_PAVALA_3_1
            if ($lang eq "en")
            {
                $ats_PaVaLa_Instance{$lang} .= "                <LONG-NAME>Sensor test $tmp_loop</LONG-NAME>\n";
            }
            elsif ($lang eq "de")
            {
                $ats_PaVaLa_Instance{$lang} .= "                <LONG-NAME>Sensor Test $tmp_loop</LONG-NAME>\n";
            }
            elsif ($lang eq "fr")
            {
                $ats_PaVaLa_Instance{$lang} .= "                <LONG-NAME>Test des capteur $tmp_loop</LONG-NAME>\n";
            }
            elsif ($lang eq "it")
            {
               $ats_PaVaLa_Instance{$lang} .= "                 <LONG-NAME>Test dell\'sensore $tmp_loop</LONG-NAME>\n";
            }
$ats_PaVaLa_Instance{$lang} .= <<"ATS_PAVALA_3_2";
                <SHORT-NAME>$tmp_loop</SHORT-NAME>
                <CATEGORY>STRUCTURE</CATEGORY>
             </SW-CLASS-INSTANCE>
ATS_PAVALA_3_2

        } # if ("VT or "V_VT_MIXED")
    } # foreach
}

$ats_PaVaLa_Instance{$lang} .= <<"ATS_PAVALA_4";
          </SW-CLASS-INSTANCES>
ATS_PAVALA_4




#--------------------------   S W   C l a s s   ----------------------------------------------------
$ats_PaVaLa_Instance{$lang} .= <<"ATS_PAVAST_5";
          <SW-CLASSES>
ATS_PAVAST_5
#ID of the tags is of class name instead of dummy names for readability
$ats_PaVaLa_Instance{$lang} .= <<"ATS_PAVALA_5_0";
             <SW-CLASS ID="ID_SW-CLASS_ATS_CfgData_s">
ATS_PAVALA_5_0
            if ($lang eq "en")
            {
               $ats_PaVaLa_Instance{$lang} .= "                <LONG-NAME>ATS configuration data</LONG-NAME>\n"
            }
            elsif ($lang eq "de")
            {
               $ats_PaVaLa_Instance{$lang} .= "                <LONG-NAME>ATS Konfigurationsdaten</LONG-NAME>\n"
            }
            elsif ($lang eq "fr")
            {
               $ats_PaVaLa_Instance{$lang} .= "                <LONG-NAME>ATS Donn�es de configuration</LONG-NAME>\n"
            }
            elsif ($lang eq "it")
            {
               $ats_PaVaLa_Instance{$lang} .= "                <LONG-NAME>ATS dati di configurazione</LONG-NAME>\n"
            }
$ats_PaVaLa_Instance{$lang} .= <<"ATS_PAVALA_5_1";
                <SHORT-NAME>ATS_CfgData_s</SHORT-NAME>
                <CATEGORY>STRUCTURE_MODEL</CATEGORY>
                <SW-CLASS-ATTR>
                  <SW-CALPRM-PROTOTYPES>
ATS_PAVALA_5_1

my $classname = "ATS_CfgData_s";

#long names for class variables are updated by calling PrintClassMembers subroutine for re-usability.
$ats_PaVaLa_Instance{$lang} = PrintClassMembers($ats_PaVaLa_Instance{$lang}, $classname, $lang);

$ats_PaVaLa_Instance{$lang} .= <<"ATS_PAVALA_5_9";
                  </SW-CALPRM-PROTOTYPES>
                </SW-CLASS-ATTR>
             </SW-CLASS>
ATS_PAVALA_5_9


# uint16 class

if($ats_U16_s eq "TRUE")
{
$ats_PaVaLa_Instance{$lang} .= <<"ATS_PAVALA_5_A";
             <SW-CLASS ID="ID_SW-CLASS_ATS_CfgDataUint16_s">
ATS_PAVALA_5_A
            if ($lang eq "en")
            {
               $ats_PaVaLa_Instance{$lang} .= "                <LONG-NAME>ATS configuration data for UINT16 elements</LONG-NAME>\n"
            }
            elsif ($lang eq "de")
            {
               $ats_PaVaLa_Instance{$lang} .= "                <LONG-NAME>ATS Konfigurationsdaten</LONG-NAME>\n"
            }
            elsif ($lang eq "fr")
            {
               $ats_PaVaLa_Instance{$lang} .= "                <LONG-NAME>ATS Donn꦳ de configuration</LONG-NAME>\n"
            }
            elsif ($lang eq "it")
            {
               $ats_PaVaLa_Instance{$lang} .= "                <LONG-NAME>ATS dati di configurazione</LONG-NAME>\n"
            }
$ats_PaVaLa_Instance{$lang} .= <<"ATS_PAVALA_5_B";
                <SHORT-NAME>ATS_CfgDataUint16_s</SHORT-NAME>
                <CATEGORY>STRUCTURE_MODEL</CATEGORY>
                <SW-CLASS-ATTR>
                  <SW-CALPRM-PROTOTYPES>
ATS_PAVALA_5_B

my $classname = "ATS_CfgDataUint16_s";

$ats_PaVaLa_Instance{$lang} = PrintClassMembers($ats_PaVaLa_Instance{$lang}, $classname, $lang);

$ats_PaVaLa_Instance{$lang} .= <<"ATS_PAVALA_5_10";
                  </SW-CALPRM-PROTOTYPES>
                </SW-CLASS-ATTR>
             </SW-CLASS>
ATS_PAVALA_5_10
}

if($SpcTmrEleCount>0)
{
#SINT16 class with specific timer with healing
if($ats_S16_SpcHeal_s eq "TRUE")
{
$ats_PaVaLa_Instance{$lang} .= <<"ATS_PAVALA_5_C";
             <SW-CLASS ID="ID_SW-CLASS_ATS_CfgDataSINT16TimerHeal_s">
ATS_PAVALA_5_C
            if ($lang eq "en")
            {
               $ats_PaVaLa_Instance{$lang} .= "                <LONG-NAME>ATS configuration data for SINT16 elements with Specific Timer and Healing</LONG-NAME>\n"
            }
            elsif ($lang eq "de")
            {
               $ats_PaVaLa_Instance{$lang} .= "                <LONG-NAME>ATS Konfigurationsdaten</LONG-NAME>\n"
            }
            elsif ($lang eq "fr")
            {
               $ats_PaVaLa_Instance{$lang} .= "                <LONG-NAME>ATS Donn꦳ de configuration</LONG-NAME>\n"
            }
            elsif ($lang eq "it")
            {
               $ats_PaVaLa_Instance{$lang} .= "                <LONG-NAME>ATS dati di configurazione</LONG-NAME>\n"
            }
$ats_PaVaLa_Instance{$lang} .= <<"ATS_PAVALA_5_D";
                <SHORT-NAME>ATS_CfgDataSINT16TimerHeal_s</SHORT-NAME>
                <CATEGORY>STRUCTURE_MODEL</CATEGORY>
                <SW-CLASS-ATTR>
                  <SW-CALPRM-PROTOTYPES>
ATS_PAVALA_5_D

my $classname = "ATS_CfgDataSINT16TimerHeal_s";

$ats_PaVaLa_Instance{$lang} = PrintClassMembers($ats_PaVaLa_Instance{$lang}, $classname, $lang);

$ats_PaVaLa_Instance{$lang} .= <<"ATS_PAVALA_5_10";
                  </SW-CALPRM-PROTOTYPES>
                </SW-CLASS-ATTR>
             </SW-CLASS>
ATS_PAVALA_5_10
}
#SINT16 class with specific timer without healing
if($ats_S16_SpcNoHeal_s eq "TRUE")
{
$ats_PaVaLa_Instance{$lang} .= <<"ATS_PAVALA_5_C";
             <SW-CLASS ID="ID_SW-CLASS_ATS_CfgDataSINT16TimerNoHeal_s">
ATS_PAVALA_5_C
            if ($lang eq "en")
            {
               $ats_PaVaLa_Instance{$lang} .= "                <LONG-NAME>ATS configuration data for SINT16 elements with Specific Timer and without Healing</LONG-NAME>\n"
            }
            elsif ($lang eq "de")
            {
               $ats_PaVaLa_Instance{$lang} .= "                <LONG-NAME>ATS Konfigurationsdaten</LONG-NAME>\n"
            }
            elsif ($lang eq "fr")
            {
               $ats_PaVaLa_Instance{$lang} .= "                <LONG-NAME>ATS Donn꦳ de configuration</LONG-NAME>\n"
            }
            elsif ($lang eq "it")
            {
               $ats_PaVaLa_Instance{$lang} .= "                <LONG-NAME>ATS dati di configurazione</LONG-NAME>\n"
            }
$ats_PaVaLa_Instance{$lang} .= <<"ATS_PAVALA_5_D";
                <SHORT-NAME>ATS_CfgDataSINT16TimerNoHeal_s</SHORT-NAME>
                <CATEGORY>STRUCTURE_MODEL</CATEGORY>
                <SW-CLASS-ATTR>
                  <SW-CALPRM-PROTOTYPES>
ATS_PAVALA_5_D

my $classname = "ATS_CfgDataSINT16TimerNoHeal_s";

$ats_PaVaLa_Instance{$lang} = PrintClassMembers($ats_PaVaLa_Instance{$lang}, $classname, $lang);

$ats_PaVaLa_Instance{$lang} .= <<"ATS_PAVALA_5_10";
                  </SW-CALPRM-PROTOTYPES>
                </SW-CLASS-ATTR>
             </SW-CLASS>
ATS_PAVALA_5_10
}

#UINT16 class with specific timer without healing
if($ats_U16_SpcNoHeal_s eq "TRUE")
{
$ats_PaVaLa_Instance{$lang} .= <<"ATS_PAVALA_5_C";
             <SW-CLASS ID="ID_SW-CLASS_ATS_CfgDataUINT16TimerNoHeal_s">
ATS_PAVALA_5_C
            if ($lang eq "en")
            {
               $ats_PaVaLa_Instance{$lang} .= "                <LONG-NAME>ATS configuration data for UINT16 elements with Specific Timer and without Healing</LONG-NAME>\n"
            }
            elsif ($lang eq "de")
            {
               $ats_PaVaLa_Instance{$lang} .= "                <LONG-NAME>ATS Konfigurationsdaten</LONG-NAME>\n"
            }
            elsif ($lang eq "fr")
            {
               $ats_PaVaLa_Instance{$lang} .= "                <LONG-NAME>ATS Donn꦳ de configuration</LONG-NAME>\n"
            }
            elsif ($lang eq "it")
            {
               $ats_PaVaLa_Instance{$lang} .= "                <LONG-NAME>ATS dati di configurazione</LONG-NAME>\n"
            }
$ats_PaVaLa_Instance{$lang} .= <<"ATS_PAVALA_5_D";
                <SHORT-NAME>ATS_CfgDataUINT16TimerNoHeal_s</SHORT-NAME>
                <CATEGORY>STRUCTURE_MODEL</CATEGORY>
                <SW-CLASS-ATTR>
                  <SW-CALPRM-PROTOTYPES>
ATS_PAVALA_5_D

my $classname = "ATS_CfgDataUINT16TimerNoHeal_s";

$ats_PaVaLa_Instance{$lang} = PrintClassMembers($ats_PaVaLa_Instance{$lang}, $classname, $lang);

$ats_PaVaLa_Instance{$lang} .= <<"ATS_PAVALA_5_10";
                  </SW-CALPRM-PROTOTYPES>
                </SW-CLASS-ATTR>
             </SW-CLASS>
ATS_PAVALA_5_10
}
#UINT16 class with specific timer with healing
if($ats_S16_SpcHeal_s eq "TRUE")
{
$ats_PaVaLa_Instance{$lang} .= <<"ATS_PAVALA_5_C";
             <SW-CLASS ID="ID_SW-CLASS_ATS_CfgDataUINT16TimerHeal_s">
ATS_PAVALA_5_C
            if ($lang eq "en")
            {
               $ats_PaVaLa_Instance{$lang} .= "                <LONG-NAME>ATS configuration data for UINT16 elements with Specific Timer and with Healing</LONG-NAME>\n"
            }
            elsif ($lang eq "de")
            {
               $ats_PaVaLa_Instance{$lang} .= "                <LONG-NAME>ATS Konfigurationsdaten</LONG-NAME>\n"
            }
            elsif ($lang eq "fr")
            {
               $ats_PaVaLa_Instance{$lang} .= "                <LONG-NAME>ATS Donn꦳ de configuration</LONG-NAME>\n"
            }
            elsif ($lang eq "it")
            {
               $ats_PaVaLa_Instance{$lang} .= "                <LONG-NAME>ATS dati di configurazione</LONG-NAME>\n"
            }
$ats_PaVaLa_Instance{$lang} .= <<"ATS_PAVALA_5_D";
                <SHORT-NAME>ATS_CfgDataUINT16TimerHeal_s</SHORT-NAME>
                <CATEGORY>STRUCTURE_MODEL</CATEGORY>
                <SW-CLASS-ATTR>
                  <SW-CALPRM-PROTOTYPES>
ATS_PAVALA_5_D

my $classname = "ATS_CfgDataUINT16TimerHeal_s";

$ats_PaVaLa_Instance{$lang} = PrintClassMembers($ats_PaVaLa_Instance{$lang}, $classname, $lang);

$ats_PaVaLa_Instance{$lang} .= <<"ATS_PAVALA_5_10";
                  </SW-CALPRM-PROTOTYPES>
                </SW-CLASS-ATTR>
             </SW-CLASS>
ATS_PAVALA_5_10
}
}

if($ats_rcc_enable_s eq "TRUE")
{



$ats_PaVaLa_Instance{$lang} .= <<"ATS_PAVALA_6_0";
             <SW-CLASS ID="ID_SW-CLASS_ATS_PAVAST_6">
ATS_PAVALA_6_0
            if ($lang eq "en")
            {
               $ats_PaVaLa_Instance{$lang} .= "                <LONG-NAME>ATS configuration data</LONG-NAME>\n"
            }
            elsif ($lang eq "de")
            {
               $ats_PaVaLa_Instance{$lang} .= "                <LONG-NAME>ATS Konfigurationsdaten</LONG-NAME>\n"
            }
            elsif ($lang eq "fr")
            {
               $ats_PaVaLa_Instance{$lang} .= "                <LONG-NAME>ATS Donn�es de configuration</LONG-NAME>\n"
            }
            elsif ($lang eq "it")
            {
               $ats_PaVaLa_Instance{$lang} .= "                <LONG-NAME>ATS dati di configurazione</LONG-NAME>\n"
            }
$ats_PaVaLa_Instance{$lang} .= <<"ATS_PAVALA_6_1";
                <SHORT-NAME>ATS_RCCData_s</SHORT-NAME>
                <CATEGORY>STRUCTURE_MODEL</CATEGORY>
                <SW-CLASS-ATTR>
                  <SW-CALPRM-PROTOTYPES>
                     <SW-CALPRM-PROTOTYPE ID="ID_ATS_PAVAST_6_ATS_RCCData_s">
ATS_PAVALA_6_1
            if ($lang eq "en")
            {
                $ats_PaVaLa_Instance{$lang} .= "                       <LONG-NAME>activation of calibration value</LONG-NAME>\n";
            }
            elsif ($lang eq "de")
            {
               $ats_PaVaLa_Instance{$lang} .= "                        <LONG-NAME>Aktivierung des Kalibrierwertes</LONG-NAME>\n";
            }
            elsif ($lang eq "fr")
            {
               $ats_PaVaLa_Instance{$lang} .= "                        <LONG-NAME>Activation de la valeur de calibration</LONG-NAME>\n";
            }
            elsif ($lang eq "it")
            {
               $ats_PaVaLa_Instance{$lang} .= "                        <LONG-NAME>Attivazione del valore di calibrazione</LONG-NAME>\n";
            }
$ats_PaVaLa_Instance{$lang} .= <<"ATS_PAVALA_6_2";
                        <SHORT-NAME>RCCEna_C</SHORT-NAME>
                        <CATEGORY>VALUE</CATEGORY>
                     </SW-CALPRM-PROTOTYPE>
                     <SW-CALPRM-PROTOTYPE ID="ID_ATS_PAVAST_6_CnvNorm_C">
ATS_PAVALA_6_2
            if ($lang eq "en")
            {
               $ats_PaVaLa_Instance{$lang} .= "                        <LONG-NAME>Set value of calibration</LONG-NAME>\n";
            }
            elsif ($lang eq "de")
            {
                $ats_PaVaLa_Instance{$lang} .= "                        <LONG-NAME>Vorgabewert �ber die Kalibrierung</LONG-NAME>\n";
            }
            elsif ($lang eq "fr")
            {
                $ats_PaVaLa_Instance{$lang} .= "                        <LONG-NAME>Valeur de calibration sp�cifi�</LONG-NAME>\n";
            }
            elsif ($lang eq "it")
            {
                $ats_PaVaLa_Instance{$lang} .= "                        <LONG-NAME>Valore di calibrazione</LONG-NAME>\n";
            }
$ats_PaVaLa_Instance{$lang} .= <<"ATS_PAVALA_6_3";
                        <SHORT-NAME>RCCVal_C</SHORT-NAME>
                        <CATEGORY>VALUE</CATEGORY>
                     </SW-CALPRM-PROTOTYPE>
                  </SW-CALPRM-PROTOTYPES>
                </SW-CLASS-ATTR>
             </SW-CLASS>
ATS_PAVALA_6_3
}


$ats_PaVaLa_Instance{$lang} .= <<"ATS_PAVAST_6_4";
          </SW-CLASSES>
        </SW-DATA-DICTIONARY-SPEC>
     </SW-SYSTEM>
  </SW-SYSTEMS>
</MSRSW>
ATS_PAVAST_6_4

$PaVaLa{$lang} = $ats_PaVaLa_Instance{$lang};
}



#--------------------------  further P a C o I n   -------------------------------------------------

$ats_pacoin .= <<"ATS_PACOIN_0";
   <SW-INSTANCE-SPEC>
     <SW-INSTANCE-TREE ID="ID91882387651768"><SHORT-NAME>MEDC17</SHORT-NAME>
        <CATEGORY>PaCoIn</CATEGORY>
ATS_PACOIN_0

   if(($ats_config_h{type} eq "VT" ) || ($ats_config_h{type} eq "V_VT_MIXED"))
   {

$ats_pacoin .= <<"ATS_PACOIN_1";
             <SW-INSTANCE>
                <SHORT-NAME>ATS_TstDemMaxEngN_C</SHORT-NAME>
                <CATEGORY>VALUE</CATEGORY>
                <SW-INSTANCE-PROPS-VARIANTS>
                  <SW-INSTANCE-PROPS-VARIANT>
                     <SW-AXIS-CONTS>
                        <SW-AXIS-CONT>
                          <SW-UNIT-REF>rpm</SW-UNIT-REF>
                          <SW-AXIS-INDEX>0</SW-AXIS-INDEX>
                          <SW-VALUES-PHYS>
                             <V>$ats_config_h{"ATS_MAX_ENGINE_SPEED"}</V>
                          </SW-VALUES-PHYS>
                        </SW-AXIS-CONT>
                     </SW-AXIS-CONTS>
                  </SW-INSTANCE-PROPS-VARIANT>
                </SW-INSTANCE-PROPS-VARIANTS>
             </SW-INSTANCE>
             <SW-INSTANCE>
                <SHORT-NAME>ATS_tiTstDemHeal_C</SHORT-NAME>
                <CATEGORY>VALUE</CATEGORY>
                <SW-INSTANCE-PROPS-VARIANTS>
                  <SW-INSTANCE-PROPS-VARIANT>
                     <SW-AXIS-CONTS>
                        <SW-AXIS-CONT>
                          <SW-UNIT-REF>s</SW-UNIT-REF>
                          <SW-AXIS-INDEX>0</SW-AXIS-INDEX>
                          <SW-VALUES-PHYS>
                             <V>$ats_config_h{"ATS_HEALING_TIME"}</V>
                          </SW-VALUES-PHYS>
                        </SW-AXIS-CONT>
                     </SW-AXIS-CONTS>
                  </SW-INSTANCE-PROPS-VARIANT>
                </SW-INSTANCE-PROPS-VARIANTS>
             </SW-INSTANCE>
             <SW-INSTANCE>
                <SHORT-NAME>ATS_tiTstDemMax_C</SHORT-NAME>
                <CATEGORY>VALUE</CATEGORY>
                <SW-INSTANCE-PROPS-VARIANTS>
                  <SW-INSTANCE-PROPS-VARIANT>
                     <SW-AXIS-CONTS>
                        <SW-AXIS-CONT>
                          <SW-UNIT-REF>s</SW-UNIT-REF>
                          <SW-AXIS-INDEX>0</SW-AXIS-INDEX>
                          <SW-VALUES-PHYS>
                             <V>$ats_config_h{"ATS_MAX_INTERVENTION_TIME"}</V>
                          </SW-VALUES-PHYS>
                        </SW-AXIS-CONT>
                     </SW-AXIS-CONTS>
                  </SW-INSTANCE-PROPS-VARIANT>
                </SW-INSTANCE-PROPS-VARIANTS>
             </SW-INSTANCE>
             <SW-INSTANCE>
                <SHORT-NAME>ATS_TstDemMaxVSSCDV_C</SHORT-NAME>
                <CATEGORY>VALUE</CATEGORY>
                <SW-INSTANCE-PROPS-VARIANTS>
                  <SW-INSTANCE-PROPS-VARIANT>
                     <SW-AXIS-CONTS>
                        <SW-AXIS-CONT>
                          <SW-UNIT-REF>km_057h</SW-UNIT-REF>
                          <SW-AXIS-INDEX>0</SW-AXIS-INDEX>
                          <SW-VALUES-PHYS>
                             <V>$ats_config_h{"ATS_MAX_VEHICLE_SPEED"}</V>
                          </SW-VALUES-PHYS>
                        </SW-AXIS-CONT>
                     </SW-AXIS-CONTS>
                  </SW-INSTANCE-PROPS-VARIANT>
                </SW-INSTANCE-PROPS-VARIANTS>
             </SW-INSTANCE>
             <SW-INSTANCE>
                <SHORT-NAME>ATS_TmrBehaviour_C</SHORT-NAME>
                <CATEGORY>VALUE</CATEGORY>
                <SW-INSTANCE-PROPS-VARIANTS>
                  <SW-INSTANCE-PROPS-VARIANT>
                     <SW-AXIS-CONTS>
                        <SW-AXIS-CONT>
                          <SW-UNIT-REF>_055</SW-UNIT-REF>
                          <SW-AXIS-INDEX>0</SW-AXIS-INDEX>
                          <SW-VALUES-PHYS>
                             <V>$ats_config_h{"ATS_TIMER_BEHAVIOUR"}</V>
                          </SW-VALUES-PHYS>
                        </SW-AXIS-CONT>
                     </SW-AXIS-CONTS>
                  </SW-INSTANCE-PROPS-VARIANT>
                </SW-INSTANCE-PROPS-VARIANTS>
             </SW-INSTANCE>
             <SW-INSTANCE>
                <SHORT-NAME>ATS_Standby_Disabled_C</SHORT-NAME>
                <CATEGORY>VALUE</CATEGORY>
                <SW-INSTANCE-PROPS-VARIANTS>
                  <SW-INSTANCE-PROPS-VARIANT>
                     <SW-AXIS-CONTS>
                        <SW-AXIS-CONT>
                          <SW-UNIT-REF>_055</SW-UNIT-REF>
                          <SW-AXIS-INDEX>0</SW-AXIS-INDEX>
                          <SW-VALUES-PHYS>
                             <V>$ats_config_h{"ATS_STANDBY_DISABLED"}</V>
                          </SW-VALUES-PHYS>
                        </SW-AXIS-CONT>
                     </SW-AXIS-CONTS>
                  </SW-INSTANCE-PROPS-VARIANT>
                </SW-INSTANCE-PROPS-VARIANTS>
             </SW-INSTANCE>
ATS_PACOIN_1
    }
	if(($platform eq "CVP")&&($ats_rcc_enable_s eq "TRUE"))
    {
$ats_pacoin .= <<"ATS_PACOIN_1a";
			 <SW-INSTANCE>
				<SHORT-NAME>ATS_stRCCToolOn_C</SHORT-NAME>
				<CATEGORY>VALUE</CATEGORY>
				<SW-INSTANCE-PROPS-VARIANTS>
				  <SW-INSTANCE-PROPS-VARIANT>
					 <SW-AXIS-CONTS>
						<SW-AXIS-CONT>
						  <SW-AXIS-INDEX>0</SW-AXIS-INDEX>
						  <SW-VALUES-CODED>
							 <V>0</V>
						  </SW-VALUES-CODED>
						</SW-AXIS-CONT>
					 </SW-AXIS-CONTS>
				  </SW-INSTANCE-PROPS-VARIANT>
				</SW-INSTANCE-PROPS-VARIANTS>
			 </SW-INSTANCE>
ATS_PACOIN_1a
	}

    foreach $loop (sort keys %{$valid_ats_element_name_ptr})
    {

        my $tmp_loop = Convert_Name($loop,$platform);

        my $tmp_rcc_loop = Convert_RCC_Name($loop,$platform);

        if(($valid_ats_element_name_ptr->{$loop}->{type} eq "VT") ||
           ($valid_ats_element_name_ptr->{$loop}->{type} eq "V_VT_MIXED"))
        {

            #convert value of ATS_LIMIT_TYPE_MASK from hex to dez
            my $ats_limit_type_mask_s;

            $ats_limit_type_mask_s = $valid_ats_element_name_ptr->{$loop}->{ATS_LIMIT_TYPE_MASK};

            $ats_limit_type_mask_s = Hex2Dez($ats_limit_type_mask_s);

$ats_pacoin .= <<"ATS_PACOIN_2";
             <SW-INSTANCE ID="ID_SW-INSTANCE_$tmp_loop">
                <LONG-NAME>$tmp_loop</LONG-NAME>
                <SHORT-NAME>$tmp_loop</SHORT-NAME>
                <DESC><?xm-replace_text {DESC}?></DESC>
                <CATEGORY>STRUCTURE</CATEGORY>
                <SW-INSTANCE ID="ID_SW-INSTANCE_LimitTypeMsk_C_$tmp_loop">
                  <LONG-NAME>$tmp_loop.LimitTypeMsk_C</LONG-NAME>
                  <SHORT-NAME>LimitTypeMsk_C</SHORT-NAME>
                  <DESC><?xm-replace_text {DESC}?></DESC>
                  <CATEGORY>VALUE</CATEGORY>
                  <SW-INSTANCE-PROPS-VARIANTS>
                     <SW-INSTANCE-PROPS-VARIANT>
                        <SW-AXIS-CONTS>
                          <SW-AXIS-CONT>
                             <SW-AXIS-INDEX>0</SW-AXIS-INDEX>
                             <SW-VALUES-PHYS>
                                <VF>$ats_limit_type_mask_s</VF>
                             </SW-VALUES-PHYS>
                          </SW-AXIS-CONT>
                        </SW-AXIS-CONTS>
                     </SW-INSTANCE-PROPS-VARIANT>
                  </SW-INSTANCE-PROPS-VARIANTS>
                </SW-INSTANCE>
                <SW-INSTANCE ID="ID_SW-INSTANCE_CnvNorm_C_$tmp_loop">
                  <LONG-NAME>$tmp_loop.CnvNorm_C</LONG-NAME>
                  <SHORT-NAME>CnvNorm_C</SHORT-NAME>
                  <DESC><?xm-replace_text {DESC}?></DESC>
                  <CATEGORY>VALUE</CATEGORY>
                  <SW-INSTANCE-PROPS-VARIANTS>
                     <SW-INSTANCE-PROPS-VARIANT>
                        <SW-AXIS-CONTS>
                          <SW-AXIS-CONT>
                             <SW-AXIS-INDEX>0</SW-AXIS-INDEX>
                             <SW-VALUES-PHYS>
                                <VF>$valid_ats_element_name_ptr->{$loop}->{ATS_CONV_NORM}</VF>
                             </SW-VALUES-PHYS>
                          </SW-AXIS-CONT>
                        </SW-AXIS-CONTS>
                     </SW-INSTANCE-PROPS-VARIANT>
                  </SW-INSTANCE-PROPS-VARIANTS>
                </SW-INSTANCE>
                <SW-INSTANCE ID="ID_SW-INSTANCE_LowLim_C_$tmp_loop">
                  <LONG-NAME>$tmp_loop.LowLim_C</LONG-NAME>
                  <SHORT-NAME>LowLim_C</SHORT-NAME>
                  <DESC><?xm-replace_text {DESC}?></DESC>
                  <CATEGORY>VALUE</CATEGORY>
                  <SW-INSTANCE-PROPS-VARIANTS>
                     <SW-INSTANCE-PROPS-VARIANT>
                        <SW-AXIS-CONTS>
                          <SW-AXIS-CONT>
                             <SW-AXIS-INDEX>0</SW-AXIS-INDEX>
                             <SW-VALUES-PHYS>
                                <VF>$valid_ats_element_name_ptr->{$loop}->{ATS_LOWER_LIMIT}</VF>
                             </SW-VALUES-PHYS>
                          </SW-AXIS-CONT>
                        </SW-AXIS-CONTS>
                     </SW-INSTANCE-PROPS-VARIANT>
                  </SW-INSTANCE-PROPS-VARIANTS>
                </SW-INSTANCE>
                <SW-INSTANCE ID="ID_SW-INSTANCE_UpLim_C_$tmp_loop">
                  <LONG-NAME>$tmp_loop.UpLim_C</LONG-NAME>
                  <SHORT-NAME>UpLim_C</SHORT-NAME>
                  <DESC><?xm-replace_text {DESC}?></DESC>
                  <CATEGORY>VALUE</CATEGORY>
                  <SW-INSTANCE-PROPS-VARIANTS>
                     <SW-INSTANCE-PROPS-VARIANT>
                        <SW-AXIS-CONTS>
                          <SW-AXIS-CONT>
                             <SW-AXIS-INDEX>0</SW-AXIS-INDEX>
                             <SW-VALUES-PHYS>
                                <VF>$valid_ats_element_name_ptr->{$loop}->{ATS_UPPER_LIMIT}</VF>
                             </SW-VALUES-PHYS>
                          </SW-AXIS-CONT>
                        </SW-AXIS-CONTS>
                     </SW-INSTANCE-PROPS-VARIANT>
                  </SW-INSTANCE-PROPS-VARIANTS>
                </SW-INSTANCE>
                <SW-INSTANCE ID="ID_SW-INSTANCE_CnvFac_C_$tmp_loop">
                  <LONG-NAME>$tmp_loop.CnvFac_C</LONG-NAME>
                  <SHORT-NAME>CnvFac_C</SHORT-NAME>
                  <DESC><?xm-replace_text {DESC}?></DESC>
                  <CATEGORY>VALUE</CATEGORY>
                  <SW-INSTANCE-PROPS-VARIANTS>
                     <SW-INSTANCE-PROPS-VARIANT>
                        <SW-AXIS-CONTS>
                          <SW-AXIS-CONT>
                             <SW-AXIS-INDEX>0</SW-AXIS-INDEX>
                             <SW-VALUES-PHYS>
                                <VF>$valid_ats_element_name_ptr->{$loop}->{ATS_CONV_FACTOR}</VF>
                             </SW-VALUES-PHYS>
                          </SW-AXIS-CONT>
                        </SW-AXIS-CONTS>
                     </SW-INSTANCE-PROPS-VARIANT>
                  </SW-INSTANCE-PROPS-VARIANTS>
                </SW-INSTANCE>
                <SW-INSTANCE ID="ID_SW-INSTANCE_CnvOfs_C_$tmp_loop">
                  <LONG-NAME>$tmp_loop.CnvOfs_C</LONG-NAME>
                  <SHORT-NAME>CnvOfs_C</SHORT-NAME>
                  <DESC><?xm-replace_text {DESC}?></DESC>
                  <CATEGORY>VALUE</CATEGORY>
                  <SW-INSTANCE-PROPS-VARIANTS>
                     <SW-INSTANCE-PROPS-VARIANT>
                        <SW-AXIS-CONTS>
                          <SW-AXIS-CONT>
                             <SW-AXIS-INDEX>0</SW-AXIS-INDEX>
                             <SW-VALUES-PHYS>
                                <VF>$valid_ats_element_name_ptr->{$loop}->{ATS_CONV_OFFSET}</VF>
                             </SW-VALUES-PHYS>
                          </SW-AXIS-CONT>
                        </SW-AXIS-CONTS>
                     </SW-INSTANCE-PROPS-VARIANT>
                  </SW-INSTANCE-PROPS-VARIANTS>
                </SW-INSTANCE>
                <SW-INSTANCE ID="ID_SW-INSTANCE_DfltVal_C_$tmp_loop">
                  <LONG-NAME>$tmp_loop.DfltVal_C</LONG-NAME>
                  <SHORT-NAME>DfltVal_C</SHORT-NAME>
                  <DESC><?xm-replace_text {DESC}?></DESC>
                  <CATEGORY>VALUE</CATEGORY>
                  <SW-INSTANCE-PROPS-VARIANTS>
                     <SW-INSTANCE-PROPS-VARIANT>
                        <SW-AXIS-CONTS>
                          <SW-AXIS-CONT>
                             <SW-AXIS-INDEX>0</SW-AXIS-INDEX>
                             <SW-VALUES-PHYS>
                                <VF>$valid_ats_element_name_ptr->{$loop}->{ATS_STANDBY_DEFAULT_VALUE}</VF>
                             </SW-VALUES-PHYS>
                          </SW-AXIS-CONT>
                        </SW-AXIS-CONTS>
                     </SW-INSTANCE-PROPS-VARIANT>
                  </SW-INSTANCE-PROPS-VARIANTS>
                </SW-INSTANCE>

ATS_PACOIN_2

			if(($ats_rcc_enable_s eq "TRUE")&&($platform eq "CVP"))
			{
	$ats_pacoin .= <<"ATS_PACOIN_2A";
				 <SW-INSTANCE ID="ID_SW-INSTANCE2_$tmp_rcc_loop">
					<LONG-NAME>$tmp_rcc_loop</LONG-NAME>
					<SHORT-NAME>$tmp_rcc_loop</SHORT-NAME>
					<DESC><?xm-replace_text {DESC}?></DESC>
					<CATEGORY>STRUCTURE</CATEGORY>
					<SW-INSTANCE ID="ID_SW-INSTANCE_RCCEna_C_$tmp_rcc_loop">
					  <LONG-NAME>$tmp_rcc_loop.RCCEna_C</LONG-NAME>
					  <SHORT-NAME>RCCEna_C</SHORT-NAME>
					  <DESC><?xm-replace_text {DESC}?></DESC>
					  <CATEGORY>VALUE</CATEGORY>
					  <SW-INSTANCE-PROPS-VARIANTS>
						 <SW-INSTANCE-PROPS-VARIANT>
							<SW-AXIS-CONTS>
							  <SW-AXIS-CONT>
								 <SW-AXIS-INDEX>0</SW-AXIS-INDEX>
								 <SW-VALUES-PHYS>
									<VF>0</VF>
								 </SW-VALUES-PHYS>
							  </SW-AXIS-CONT>
							</SW-AXIS-CONTS>
						 </SW-INSTANCE-PROPS-VARIANT>
					  </SW-INSTANCE-PROPS-VARIANTS>
					</SW-INSTANCE>
					<SW-INSTANCE ID="ID_SW-INSTANCE_RCCVal_C_$tmp_rcc_loop">
					  <LONG-NAME>$tmp_rcc_loop.RCCVal_C</LONG-NAME>
					  <SHORT-NAME>RCCVal_C</SHORT-NAME>
					  <DESC><?xm-replace_text {DESC}?></DESC>
					  <CATEGORY>VALUE</CATEGORY>
					  <SW-INSTANCE-PROPS-VARIANTS>
						 <SW-INSTANCE-PROPS-VARIANT>
							<SW-AXIS-CONTS>
							  <SW-AXIS-CONT>
								 <SW-AXIS-INDEX>0</SW-AXIS-INDEX>
								 <SW-VALUES-PHYS>
									<VF>0</VF>
								 </SW-VALUES-PHYS>
							  </SW-AXIS-CONT>
							</SW-AXIS-CONTS>
						 </SW-INSTANCE-PROPS-VARIANT>
					  </SW-INSTANCE-PROPS-VARIANTS>
					</SW-INSTANCE>
				 </SW-INSTANCE>
ATS_PACOIN_2A
			}


#healing is disabled
			if(exists($valid_ats_element_name_ptr->{$loop}->{ATS_SPCTMR_HEALING}))
			{
				if(uc($valid_ats_element_name_ptr->{$loop}->{ATS_SPCTMR_HEALING} eq "DISABLE")||($valid_ats_element_name_ptr->{$loop}->{ATS_SPCTMR_HEALING} eq ""))
				{
$ats_pacoin .= <<"ATS_PACOIN_2_b";
					 <SW-INSTANCE ID="ID_SW-INSTANCE_TmrThrshld_C_$tmp_loop">
                  <LONG-NAME>$tmp_loop.TmrThrshld_C</LONG-NAME>
                  <SHORT-NAME>TmrThrshld_C</SHORT-NAME>
                  <DESC><?xm-replace_text {DESC}?></DESC>
                  <CATEGORY>VALUE</CATEGORY>
                  <SW-INSTANCE-PROPS-VARIANTS>
                     <SW-INSTANCE-PROPS-VARIANT>
                        <SW-AXIS-CONTS>
                          <SW-AXIS-CONT>
                             <SW-AXIS-INDEX>0</SW-AXIS-INDEX>
                             <SW-VALUES-PHYS>
                                <VF>$valid_ats_element_name_ptr->{$loop}->{ATS_SPCTMR_THD_TIME}</VF>
                             </SW-VALUES-PHYS>
                          </SW-AXIS-CONT>
                        </SW-AXIS-CONTS>
                     </SW-INSTANCE-PROPS-VARIANT>
                  </SW-INSTANCE-PROPS-VARIANTS>
                </SW-INSTANCE>
			   <SW-INSTANCE ID="ID_SW-INSTANCE_TmrBehvr_C_$tmp_loop">
                  <LONG-NAME>$tmp_loop.TmrBehvr_C</LONG-NAME>
                  <SHORT-NAME>TmrBehvr_C</SHORT-NAME>
                  <DESC><?xm-replace_text {DESC}?></DESC>
                  <CATEGORY>VALUE</CATEGORY>
                  <SW-INSTANCE-PROPS-VARIANTS>
                     <SW-INSTANCE-PROPS-VARIANT>
                        <SW-AXIS-CONTS>
                          <SW-AXIS-CONT>
                             <SW-AXIS-INDEX>0</SW-AXIS-INDEX>
                             <SW-VALUES-PHYS>
                                <VF>$valid_ats_element_name_ptr->{$loop}->{ATS_SPCTMR_TMRBEHVR}</VF>
                             </SW-VALUES-PHYS>
                          </SW-AXIS-CONT>
                        </SW-AXIS-CONTS>
                     </SW-INSTANCE-PROPS-VARIANT>
                  </SW-INSTANCE-PROPS-VARIANTS>
                </SW-INSTANCE>
ATS_PACOIN_2_b
				}
			}
#healing enabled
			if(uc($valid_ats_element_name_ptr->{$loop}->{ATS_SPCTMR_HEALING}) eq "ENABLE")
			{
$ats_pacoin .= <<"ATS_PACOIN_2_c";
					 <SW-INSTANCE ID="ID_SW-INSTANCE_TmrThrshld_C_$tmp_loop">
                  <LONG-NAME>$tmp_loop.TmrThrshld_C</LONG-NAME>
                  <SHORT-NAME>TmrThrshld_C</SHORT-NAME>
                  <DESC><?xm-replace_text {DESC}?></DESC>
                  <CATEGORY>VALUE</CATEGORY>
                  <SW-INSTANCE-PROPS-VARIANTS>
                     <SW-INSTANCE-PROPS-VARIANT>
                        <SW-AXIS-CONTS>
                          <SW-AXIS-CONT>
                             <SW-AXIS-INDEX>0</SW-AXIS-INDEX>
                             <SW-VALUES-PHYS>
                                <VF>$valid_ats_element_name_ptr->{$loop}->{ATS_SPCTMR_THD_TIME}</VF>
                             </SW-VALUES-PHYS>
                          </SW-AXIS-CONT>
                        </SW-AXIS-CONTS>
                     </SW-INSTANCE-PROPS-VARIANT>
                  </SW-INSTANCE-PROPS-VARIANTS>
                </SW-INSTANCE>
			   <SW-INSTANCE ID="ID_SW-INSTANCE_TmrBehvr_C_$tmp_loop">
                  <LONG-NAME>$tmp_loop.TmrBehvr_C</LONG-NAME>
                  <SHORT-NAME>TmrBehvr_C</SHORT-NAME>
                  <DESC><?xm-replace_text {DESC}?></DESC>
                  <CATEGORY>VALUE</CATEGORY>
                  <SW-INSTANCE-PROPS-VARIANTS>
                     <SW-INSTANCE-PROPS-VARIANT>
                        <SW-AXIS-CONTS>
                          <SW-AXIS-CONT>
                             <SW-AXIS-INDEX>0</SW-AXIS-INDEX>
                             <SW-VALUES-PHYS>
                                <VF>$valid_ats_element_name_ptr->{$loop}->{ATS_SPCTMR_TMRBEHVR}</VF>
                             </SW-VALUES-PHYS>
                          </SW-AXIS-CONT>
                        </SW-AXIS-CONTS>
                     </SW-INSTANCE-PROPS-VARIANT>
                  </SW-INSTANCE-PROPS-VARIANTS>
                </SW-INSTANCE>
				<SW-INSTANCE ID="ID_SW-INSTANCE_TmrHeal_C_$tmp_loop">
                  <LONG-NAME>$tmp_loop.TmrHeal_C</LONG-NAME>
                  <SHORT-NAME>TmrHeal_C</SHORT-NAME>
                  <DESC><?xm-replace_text {DESC}?></DESC>
                  <CATEGORY>VALUE</CATEGORY>
                  <SW-INSTANCE-PROPS-VARIANTS>
                     <SW-INSTANCE-PROPS-VARIANT>
                        <SW-AXIS-CONTS>
                          <SW-AXIS-CONT>
                             <SW-AXIS-INDEX>0</SW-AXIS-INDEX>
                             <SW-VALUES-PHYS>
                                <VF>$valid_ats_element_name_ptr->{$loop}->{ATS_SPCTMR_HEALING_TIME}</VF>
                             </SW-VALUES-PHYS>
                          </SW-AXIS-CONT>
                        </SW-AXIS-CONTS>
                     </SW-INSTANCE-PROPS-VARIANT>
                  </SW-INSTANCE-PROPS-VARIANTS>
                </SW-INSTANCE>
ATS_PACOIN_2_c
			}
$ats_pacoin .= <<"ATS_PACOIN_2_d";
             </SW-INSTANCE>
ATS_PACOIN_2_d
        }
        if(($ats_rcc_enable_s eq "TRUE")&&($platform eq "PCP"))
        {
$ats_pacoin .= <<"ATS_PACOIN_2A";
             <SW-INSTANCE ID="ID_SW-INSTANCE2_$tmp_rcc_loop">
                <LONG-NAME>$tmp_rcc_loop</LONG-NAME>
                <SHORT-NAME>$tmp_rcc_loop</SHORT-NAME>
                <DESC><?xm-replace_text {DESC}?></DESC>
                <CATEGORY>STRUCTURE</CATEGORY>
                <SW-INSTANCE ID="ID_SW-INSTANCE_RCCEna_C_$tmp_rcc_loop">
                  <LONG-NAME>$tmp_rcc_loop.RCCEna_C</LONG-NAME>
                  <SHORT-NAME>RCCEna_C</SHORT-NAME>
                  <DESC><?xm-replace_text {DESC}?></DESC>
                  <CATEGORY>VALUE</CATEGORY>
                  <SW-INSTANCE-PROPS-VARIANTS>
                     <SW-INSTANCE-PROPS-VARIANT>
                        <SW-AXIS-CONTS>
                          <SW-AXIS-CONT>
                             <SW-AXIS-INDEX>0</SW-AXIS-INDEX>
                             <SW-VALUES-PHYS>
                                <VF>0</VF>
                             </SW-VALUES-PHYS>
                          </SW-AXIS-CONT>
                        </SW-AXIS-CONTS>
                     </SW-INSTANCE-PROPS-VARIANT>
                  </SW-INSTANCE-PROPS-VARIANTS>
                </SW-INSTANCE>
                <SW-INSTANCE ID="ID_SW-INSTANCE_RCCVal_C_$tmp_rcc_loop">
                  <LONG-NAME>$tmp_rcc_loop.RCCVal_C</LONG-NAME>
                  <SHORT-NAME>RCCVal_C</SHORT-NAME>
                  <DESC><?xm-replace_text {DESC}?></DESC>
                  <CATEGORY>VALUE</CATEGORY>
                  <SW-INSTANCE-PROPS-VARIANTS>
                     <SW-INSTANCE-PROPS-VARIANT>
                        <SW-AXIS-CONTS>
                          <SW-AXIS-CONT>
                             <SW-AXIS-INDEX>0</SW-AXIS-INDEX>
                             <SW-VALUES-PHYS>
                                <VF>0</VF>
                             </SW-VALUES-PHYS>
                          </SW-AXIS-CONT>
                        </SW-AXIS-CONTS>
                     </SW-INSTANCE-PROPS-VARIANT>
                  </SW-INSTANCE-PROPS-VARIANTS>
                </SW-INSTANCE>
             </SW-INSTANCE>
ATS_PACOIN_2A
        }
    }

    foreach $loop (sort keys %{$valid_ats_sensor_element_name_ptr})
    {

        my $tmp_loop = Convert_Name($loop,$platform);

        my $tmp_rcc_loop = Convert_RCC_Name($loop,$platform);

        if(($valid_ats_sensor_element_name_ptr->{$loop}->{type} eq "VT") ||
           ($valid_ats_sensor_element_name_ptr->{$loop}->{type} eq "V_VT_MIXED"))
        {

            #convert value of ATS_LIMIT_TYPE_MASK from hex to dez
            my $ats_limit_type_mask_s;

            $ats_limit_type_mask_s = $valid_ats_sensor_element_name_ptr->{$loop}->{ATS_LIMIT_TYPE_MASK};

            $ats_limit_type_mask_s = Hex2Dez($ats_limit_type_mask_s);

$ats_pacoin .= <<"ATS_PACOIN_2B";
             <SW-INSTANCE ID="ID_SW-INSTANCE_$tmp_loop">
                <LONG-NAME>$tmp_loop</LONG-NAME>
                <SHORT-NAME>$tmp_loop</SHORT-NAME>
                <DESC><?xm-replace_text {DESC}?></DESC>
                <CATEGORY>STRUCTURE</CATEGORY>
                <SW-INSTANCE ID="ID_SW-INSTANCE_LimitTypeMsk_C_$tmp_loop">
                  <LONG-NAME>$tmp_loop.LimitTypeMsk_C</LONG-NAME>
                  <SHORT-NAME>LimitTypeMsk_C</SHORT-NAME>
                  <DESC><?xm-replace_text {DESC}?></DESC>
                  <CATEGORY>VALUE</CATEGORY>
                  <SW-INSTANCE-PROPS-VARIANTS>
                     <SW-INSTANCE-PROPS-VARIANT>
                        <SW-AXIS-CONTS>
                          <SW-AXIS-CONT>
                             <SW-AXIS-INDEX>0</SW-AXIS-INDEX>
                             <SW-VALUES-PHYS>
                                <VF>$ats_limit_type_mask_s</VF>
                             </SW-VALUES-PHYS>
                          </SW-AXIS-CONT>
                        </SW-AXIS-CONTS>
                     </SW-INSTANCE-PROPS-VARIANT>
                  </SW-INSTANCE-PROPS-VARIANTS>
                </SW-INSTANCE>
                <SW-INSTANCE ID="ID_SW-INSTANCE_CnvNorm_C_$tmp_loop">
                  <LONG-NAME>$tmp_loop.CnvNorm_C</LONG-NAME>
                  <SHORT-NAME>CnvNorm_C</SHORT-NAME>
                  <DESC><?xm-replace_text {DESC}?></DESC>
                  <CATEGORY>VALUE</CATEGORY>
                  <SW-INSTANCE-PROPS-VARIANTS>
                     <SW-INSTANCE-PROPS-VARIANT>
                        <SW-AXIS-CONTS>
                          <SW-AXIS-CONT>
                             <SW-AXIS-INDEX>0</SW-AXIS-INDEX>
                             <SW-VALUES-PHYS>
                                <VF>$valid_ats_sensor_element_name_ptr->{$loop}->{ATS_CONV_NORM}</VF>
                             </SW-VALUES-PHYS>
                          </SW-AXIS-CONT>
                        </SW-AXIS-CONTS>
                     </SW-INSTANCE-PROPS-VARIANT>
                  </SW-INSTANCE-PROPS-VARIANTS>
                </SW-INSTANCE>
                <SW-INSTANCE ID="ID_SW-INSTANCE_LowLim_C_$tmp_loop">
                  <LONG-NAME>$tmp_loop.LowLim_C</LONG-NAME>
                  <SHORT-NAME>LowLim_C</SHORT-NAME>
                  <DESC><?xm-replace_text {DESC}?></DESC>
                  <CATEGORY>VALUE</CATEGORY>
                  <SW-INSTANCE-PROPS-VARIANTS>
                     <SW-INSTANCE-PROPS-VARIANT>
                        <SW-AXIS-CONTS>
                          <SW-AXIS-CONT>
                             <SW-AXIS-INDEX>0</SW-AXIS-INDEX>
                             <SW-VALUES-PHYS>
                                <VF>$valid_ats_sensor_element_name_ptr->{$loop}->{ATS_LOWER_LIMIT}</VF>
                             </SW-VALUES-PHYS>
                          </SW-AXIS-CONT>
                        </SW-AXIS-CONTS>
                     </SW-INSTANCE-PROPS-VARIANT>
                  </SW-INSTANCE-PROPS-VARIANTS>
                </SW-INSTANCE>
                <SW-INSTANCE ID="ID_SW-INSTANCE_UpLim_C_$tmp_loop">
                  <LONG-NAME>$tmp_loop.UpLim_C</LONG-NAME>
                  <SHORT-NAME>UpLim_C</SHORT-NAME>
                  <DESC><?xm-replace_text {DESC}?></DESC>
                  <CATEGORY>VALUE</CATEGORY>
                  <SW-INSTANCE-PROPS-VARIANTS>
                     <SW-INSTANCE-PROPS-VARIANT>
                        <SW-AXIS-CONTS>
                          <SW-AXIS-CONT>
                             <SW-AXIS-INDEX>0</SW-AXIS-INDEX>
                             <SW-VALUES-PHYS>
                                <VF>$valid_ats_sensor_element_name_ptr->{$loop}->{ATS_UPPER_LIMIT}</VF>
                             </SW-VALUES-PHYS>
                          </SW-AXIS-CONT>
                        </SW-AXIS-CONTS>
                     </SW-INSTANCE-PROPS-VARIANT>
                  </SW-INSTANCE-PROPS-VARIANTS>
                </SW-INSTANCE>
                <SW-INSTANCE ID="ID_SW-INSTANCE_CnvFac_C_$tmp_loop">
                  <LONG-NAME>$tmp_loop.CnvFac_C</LONG-NAME>
                  <SHORT-NAME>CnvFac_C</SHORT-NAME>
                  <DESC><?xm-replace_text {DESC}?></DESC>
                  <CATEGORY>VALUE</CATEGORY>
                  <SW-INSTANCE-PROPS-VARIANTS>
                     <SW-INSTANCE-PROPS-VARIANT>
                        <SW-AXIS-CONTS>
                          <SW-AXIS-CONT>
                             <SW-AXIS-INDEX>0</SW-AXIS-INDEX>
                             <SW-VALUES-PHYS>
                                <VF>$valid_ats_sensor_element_name_ptr->{$loop}->{ATS_CONV_FACTOR}</VF>
                             </SW-VALUES-PHYS>
                          </SW-AXIS-CONT>
                        </SW-AXIS-CONTS>
                     </SW-INSTANCE-PROPS-VARIANT>
                  </SW-INSTANCE-PROPS-VARIANTS>
                </SW-INSTANCE>
                <SW-INSTANCE ID="ID_SW-INSTANCE_CnvOfs_C_$tmp_loop">
                  <LONG-NAME>$tmp_loop.CnvOfs_C</LONG-NAME>
                  <SHORT-NAME>CnvOfs_C</SHORT-NAME>
                  <DESC><?xm-replace_text {DESC}?></DESC>
                  <CATEGORY>VALUE</CATEGORY>
                  <SW-INSTANCE-PROPS-VARIANTS>
                     <SW-INSTANCE-PROPS-VARIANT>
                        <SW-AXIS-CONTS>
                          <SW-AXIS-CONT>
                             <SW-AXIS-INDEX>0</SW-AXIS-INDEX>
                             <SW-VALUES-PHYS>
                                <VF>$valid_ats_sensor_element_name_ptr->{$loop}->{ATS_CONV_OFFSET}</VF>
                             </SW-VALUES-PHYS>
                          </SW-AXIS-CONT>
                        </SW-AXIS-CONTS>
                     </SW-INSTANCE-PROPS-VARIANT>
                  </SW-INSTANCE-PROPS-VARIANTS>
                </SW-INSTANCE>
                <SW-INSTANCE ID="ID_SW-INSTANCE_DfltVal_C_$tmp_loop">
                  <LONG-NAME>$tmp_loop.DfltVal_C</LONG-NAME>
                  <SHORT-NAME>DfltVal_C</SHORT-NAME>
                  <DESC><?xm-replace_text {DESC}?></DESC>
                  <CATEGORY>VALUE</CATEGORY>
                  <SW-INSTANCE-PROPS-VARIANTS>
                     <SW-INSTANCE-PROPS-VARIANT>
                        <SW-AXIS-CONTS>
                          <SW-AXIS-CONT>
                             <SW-AXIS-INDEX>0</SW-AXIS-INDEX>
                             <SW-VALUES-PHYS>
                                <VF>$valid_ats_sensor_element_name_ptr->{$loop}->{ATS_STANDBY_DEFAULT_VALUE}</VF>
                             </SW-VALUES-PHYS>
                          </SW-AXIS-CONT>
                        </SW-AXIS-CONTS>
                     </SW-INSTANCE-PROPS-VARIANT>
                  </SW-INSTANCE-PROPS-VARIANTS>
                </SW-INSTANCE>

ATS_PACOIN_2B

            if(($ats_rcc_enable_s eq "TRUE")&&($platform eq "CVP"))
			{
	$ats_pacoin .= <<"ATS_PACOIN_2C";
				 <SW-INSTANCE ID="ID_SW-INSTANCE2_$tmp_rcc_loop">
					<LONG-NAME>$tmp_rcc_loop</LONG-NAME>
					<SHORT-NAME>$tmp_rcc_loop</SHORT-NAME>
					<DESC><?xm-replace_text {DESC}?></DESC>
					<CATEGORY>STRUCTURE</CATEGORY>
					<SW-INSTANCE ID="ID_SW-INSTANCE_RCCEna_C_$tmp_rcc_loop">
					  <LONG-NAME>$tmp_rcc_loop.RCCEna_C</LONG-NAME>
					  <SHORT-NAME>RCCEna_C</SHORT-NAME>
					  <DESC><?xm-replace_text {DESC}?></DESC>
					  <CATEGORY>VALUE</CATEGORY>
					  <SW-INSTANCE-PROPS-VARIANTS>
						 <SW-INSTANCE-PROPS-VARIANT>
							<SW-AXIS-CONTS>
							  <SW-AXIS-CONT>
								 <SW-AXIS-INDEX>0</SW-AXIS-INDEX>
								 <SW-VALUES-PHYS>
									<VF>0</VF>
								 </SW-VALUES-PHYS>
							  </SW-AXIS-CONT>
							</SW-AXIS-CONTS>
						 </SW-INSTANCE-PROPS-VARIANT>
					  </SW-INSTANCE-PROPS-VARIANTS>
					</SW-INSTANCE>
					<SW-INSTANCE ID="ID_SW-INSTANCE_RCCVal_C_$tmp_rcc_loop">
					  <LONG-NAME>$tmp_rcc_loop.RCCVal_C</LONG-NAME>
					  <SHORT-NAME>RCCVal_C</SHORT-NAME>
					  <DESC><?xm-replace_text {DESC}?></DESC>
					  <CATEGORY>VALUE</CATEGORY>
					  <SW-INSTANCE-PROPS-VARIANTS>
						 <SW-INSTANCE-PROPS-VARIANT>
							<SW-AXIS-CONTS>
							  <SW-AXIS-CONT>
								 <SW-AXIS-INDEX>0</SW-AXIS-INDEX>
								 <SW-VALUES-PHYS>
									<VF>0</VF>
								 </SW-VALUES-PHYS>
							  </SW-AXIS-CONT>
							</SW-AXIS-CONTS>
						 </SW-INSTANCE-PROPS-VARIANT>
					  </SW-INSTANCE-PROPS-VARIANTS>
					</SW-INSTANCE>
				 </SW-INSTANCE>
ATS_PACOIN_2C
			}


#healing is disabled
			if(exists($valid_ats_sensor_element_name_ptr->{$loop}->{ATS_SPCTMR_HEALING}))
			{
				if(uc($valid_ats_sensor_element_name_ptr->{$loop}->{ATS_SPCTMR_HEALING} eq "DISABLE")||($valid_ats_sensor_element_name_ptr->{$loop}->{ATS_SPCTMR_HEALING} eq ""))
				{
$ats_pacoin .= <<"ATS_PACOIN_2B_b";
					 <SW-INSTANCE ID="ID_SW-INSTANCE_TmrThrshld_C_$tmp_loop">
                  <LONG-NAME>$tmp_loop.TmrThrshld_C</LONG-NAME>
                  <SHORT-NAME>TmrThrshld_C</SHORT-NAME>
                  <DESC><?xm-replace_text {DESC}?></DESC>
                  <CATEGORY>VALUE</CATEGORY>
                  <SW-INSTANCE-PROPS-VARIANTS>
                     <SW-INSTANCE-PROPS-VARIANT>
                        <SW-AXIS-CONTS>
                          <SW-AXIS-CONT>
                             <SW-AXIS-INDEX>0</SW-AXIS-INDEX>
                             <SW-VALUES-PHYS>
                                <VF>$valid_ats_sensor_element_name_ptr->{$loop}->{ATS_SPCTMR_THD_TIME}</VF>
                             </SW-VALUES-PHYS>
                          </SW-AXIS-CONT>
                        </SW-AXIS-CONTS>
                     </SW-INSTANCE-PROPS-VARIANT>
                  </SW-INSTANCE-PROPS-VARIANTS>
                </SW-INSTANCE>
			   <SW-INSTANCE ID="ID_SW-INSTANCE_TmrBehvr_C_$tmp_loop">
                  <LONG-NAME>$tmp_loop.TmrBehvr_C</LONG-NAME>
                  <SHORT-NAME>TmrBehvr_C</SHORT-NAME>
                  <DESC><?xm-replace_text {DESC}?></DESC>
                  <CATEGORY>VALUE</CATEGORY>
                  <SW-INSTANCE-PROPS-VARIANTS>
                     <SW-INSTANCE-PROPS-VARIANT>
                        <SW-AXIS-CONTS>
                          <SW-AXIS-CONT>
                             <SW-AXIS-INDEX>0</SW-AXIS-INDEX>
                             <SW-VALUES-PHYS>
                                <VF>$valid_ats_sensor_element_name_ptr->{$loop}->{ATS_SPCTMR_TMRBEHVR}</VF>
                             </SW-VALUES-PHYS>
                          </SW-AXIS-CONT>
                        </SW-AXIS-CONTS>
                     </SW-INSTANCE-PROPS-VARIANT>
                  </SW-INSTANCE-PROPS-VARIANTS>
                </SW-INSTANCE>
ATS_PACOIN_2B_b
				}
			}
#healing enabled
			if(uc($valid_ats_sensor_element_name_ptr->{$loop}->{ATS_SPCTMR_HEALING}) eq "ENABLE")
			{
$ats_pacoin .= <<"ATS_PACOIN_2B_c";
					 <SW-INSTANCE ID="ID_SW-INSTANCE_TmrThrshld_C_$tmp_loop">
                  <LONG-NAME>$tmp_loop.TmrThrshld_C</LONG-NAME>
                  <SHORT-NAME>TmrThrshld_C</SHORT-NAME>
                  <DESC><?xm-replace_text {DESC}?></DESC>
                  <CATEGORY>VALUE</CATEGORY>
                  <SW-INSTANCE-PROPS-VARIANTS>
                     <SW-INSTANCE-PROPS-VARIANT>
                        <SW-AXIS-CONTS>
                          <SW-AXIS-CONT>
                             <SW-AXIS-INDEX>0</SW-AXIS-INDEX>
                             <SW-VALUES-PHYS>
                                <VF>$valid_ats_sensor_element_name_ptr->{$loop}->{ATS_SPCTMR_THD_TIME}</VF>
                             </SW-VALUES-PHYS>
                          </SW-AXIS-CONT>
                        </SW-AXIS-CONTS>
                     </SW-INSTANCE-PROPS-VARIANT>
                  </SW-INSTANCE-PROPS-VARIANTS>
             </SW-INSTANCE>
			   <SW-INSTANCE ID="ID_SW-INSTANCE_TmrBehvr_C_$tmp_loop">
                  <LONG-NAME>$tmp_loop.TmrBehvr_C</LONG-NAME>
                  <SHORT-NAME>TmrBehvr_C</SHORT-NAME>
                  <DESC><?xm-replace_text {DESC}?></DESC>
                  <CATEGORY>VALUE</CATEGORY>
                  <SW-INSTANCE-PROPS-VARIANTS>
                     <SW-INSTANCE-PROPS-VARIANT>
                        <SW-AXIS-CONTS>
                          <SW-AXIS-CONT>
                             <SW-AXIS-INDEX>0</SW-AXIS-INDEX>
                             <SW-VALUES-PHYS>
                                <VF>$valid_ats_sensor_element_name_ptr->{$loop}->{ATS_SPCTMR_TMRBEHVR}</VF>
                             </SW-VALUES-PHYS>
                          </SW-AXIS-CONT>
                        </SW-AXIS-CONTS>
                     </SW-INSTANCE-PROPS-VARIANT>
                  </SW-INSTANCE-PROPS-VARIANTS>
                </SW-INSTANCE>
			 <SW-INSTANCE ID="ID_SW-INSTANCE_TmrHeal_C_$tmp_loop">
                  <LONG-NAME>$tmp_loop.TmrHeal_C</LONG-NAME>
                  <SHORT-NAME>TmrHeal_C</SHORT-NAME>
                  <DESC><?xm-replace_text {DESC}?></DESC>
                  <CATEGORY>VALUE</CATEGORY>
                  <SW-INSTANCE-PROPS-VARIANTS>
                     <SW-INSTANCE-PROPS-VARIANT>
                        <SW-AXIS-CONTS>
                          <SW-AXIS-CONT>
                             <SW-AXIS-INDEX>0</SW-AXIS-INDEX>
                             <SW-VALUES-PHYS>
                                <VF>$valid_ats_sensor_element_name_ptr->{$loop}->{ATS_SPCTMR_HEALING_TIME}</VF>
                             </SW-VALUES-PHYS>
                          </SW-AXIS-CONT>
                        </SW-AXIS-CONTS>
                     </SW-INSTANCE-PROPS-VARIANT>
                  </SW-INSTANCE-PROPS-VARIANTS>
                </SW-INSTANCE>
ATS_PACOIN_2B_c
			}
$ats_pacoin .= <<"ATS_PACOIN_2B_d";
             </SW-INSTANCE>
ATS_PACOIN_2B_d
        }

        if(($ats_rcc_enable_s eq "TRUE")&&($platform eq "PCP"))
        {
$ats_pacoin .= <<"ATS_PACOIN_2C";
             <SW-INSTANCE ID="ID_SW-INSTANCE2_$tmp_rcc_loop">
                <LONG-NAME>$tmp_rcc_loop</LONG-NAME>
                <SHORT-NAME>$tmp_rcc_loop</SHORT-NAME>
                <DESC><?xm-replace_text {DESC}?></DESC>
                <CATEGORY>STRUCTURE</CATEGORY>
                <SW-INSTANCE ID="ID_SW-INSTANCE_RCCEna_C_$tmp_rcc_loop">
                  <LONG-NAME>$tmp_rcc_loop.RCCEna_C</LONG-NAME>
                  <SHORT-NAME>RCCEna_C</SHORT-NAME>
                  <DESC><?xm-replace_text {DESC}?></DESC>
                  <CATEGORY>VALUE</CATEGORY>
                  <SW-INSTANCE-PROPS-VARIANTS>
                     <SW-INSTANCE-PROPS-VARIANT>
                        <SW-AXIS-CONTS>
                          <SW-AXIS-CONT>
                             <SW-AXIS-INDEX>0</SW-AXIS-INDEX>
                             <SW-VALUES-PHYS>
                                <VF>0</VF>
                             </SW-VALUES-PHYS>
                          </SW-AXIS-CONT>
                        </SW-AXIS-CONTS>
                     </SW-INSTANCE-PROPS-VARIANT>
                  </SW-INSTANCE-PROPS-VARIANTS>
                </SW-INSTANCE>
                <SW-INSTANCE ID="ID_SW-INSTANCE_RCCVal_C_$tmp_rcc_loop">
                  <LONG-NAME>$tmp_rcc_loop.RCCVal_C</LONG-NAME>
                  <SHORT-NAME>RCCVal_C</SHORT-NAME>
                  <DESC><?xm-replace_text {DESC}?></DESC>
                  <CATEGORY>VALUE</CATEGORY>
                  <SW-INSTANCE-PROPS-VARIANTS>
                     <SW-INSTANCE-PROPS-VARIANT>
                        <SW-AXIS-CONTS>
                          <SW-AXIS-CONT>
                             <SW-AXIS-INDEX>0</SW-AXIS-INDEX>
                             <SW-VALUES-PHYS>
                                <VF>0</VF>
                             </SW-VALUES-PHYS>
                          </SW-AXIS-CONT>
                        </SW-AXIS-CONTS>
                     </SW-INSTANCE-PROPS-VARIANT>
                  </SW-INSTANCE-PROPS-VARIANTS>
                </SW-INSTANCE>
             </SW-INSTANCE>
ATS_PACOIN_2C
        }
    }


$ats_pacoin .= <<"ATS_PACOIN_3";
     </SW-INSTANCE-TREE>
   </SW-INSTANCE-SPEC>
ATS_PACOIN_3

$PaVaSt =~ s/##SW-INSTANCE-TREE##/$ats_pacoin/g;


    $PaCoIn = $ats_pacoin;


#---------------------------------Software Collections-------------------------------------

my @elements_shifted;					# Array that stores the list of all actuators and sensors that are shiftviewed
my @elements_invalid_module;			# Array that stores the list of all actuators and sensors that have invalid module name

if(exists ($PtHash->{ATS}->{ATS_SHIFTVIEW}->{content}))
{
	if($PtHash->{ATS}->{ATS_SHIFTVIEW}->{content} eq 'ENABLED' )	#Shiftview is enabled via the configuration tag DIABAS_SHIFTVIEW->ENABLE
	{

		my %hash_ats_shiftview = ();					# Hash that will contain keys as modules and values as elements configured for the respective module

		# pushes the modules and actuators into the hash where the modules are keys and actuators as values
		foreach my $temp_act (sort keys %{$valid_ats_element_name_ptr})
		{
			# check if the actuator is of VT or V-VT type
			if ($$valid_ats_element_name_ptr{$temp_act}->{type} ne "V")
			{
				#Push the actuators that have vt or v-vt configuration into the hash
				push(@{$hash_ats_shiftview{$$valid_ats_element_name_ptr{$temp_act}->{Module}}},Convert_Name($temp_act));

			}
		}


		#pushes the modules ane sensors into a hash for sensor element configuration
		foreach my $temp_sens (sort keys %{$valid_ats_sensor_element_name_ptr})
		{
			# check if the sensor is of VT or V-VT type
			if ($$valid_ats_sensor_element_name_ptr{$temp_sens}->{type} ne "V")
			{
				#Push the sensors that have vt or v-vt configuration into the hash
				push(@{$hash_ats_shiftview{$$valid_ats_sensor_element_name_ptr{$temp_sens}->{Module}}},Convert_Name($temp_sens));

			}
		}




 $ats_sw_collection .= <<"ATS_SW_COLLECTION_8";
  <SW-COLLECTION-SPEC>
	<SW-COLLECTIONS>

ATS_SW_COLLECTION_8

			foreach  $loop(sort keys (%hash_ats_shiftview))
			{
				if ($loop=~/^[A-Za-z][_0-9a-zA-Z]*$/)	#check if the module name is alphanumeric and not empty
					{
						push(@elements_shifted,@{$hash_ats_shiftview{$loop}});
						my $var = "ATS_".$loop."_ShiftView";

$ats_sw_collection .= <<"ATS_SW_COLLECTION_1";
					<SW-COLLECTION>
						<SHORT-NAME>$var</SHORT-NAME>
						<CATEGORY>PROCOL_SHIFTVIEW</CATEGORY>
						<SW-COLLECTION-CONT>
						<SW-FEATURE-REFS>
							<SW-FEATURE-REF>$loop</SW-FEATURE-REF>
						</SW-FEATURE-REFS>
						<SW-CALPRM-REFS>
ATS_SW_COLLECTION_1


						foreach my $ats_element_shiftview(@{$hash_ats_shiftview{$loop}})
						{

$ats_sw_collection .= <<"ATS_SW_COLLECTION_2";
							<SW-CALPRM-REF>$ats_element_shiftview/LimitTypeMsk_C</SW-CALPRM-REF>
							<SW-CALPRM-REF>$ats_element_shiftview/CnvNorm_C</SW-CALPRM-REF>
							<SW-CALPRM-REF>$ats_element_shiftview/LowLim_C</SW-CALPRM-REF>
							<SW-CALPRM-REF>$ats_element_shiftview/UpLim_C</SW-CALPRM-REF>
							<SW-CALPRM-REF>$ats_element_shiftview/CnvFac_C</SW-CALPRM-REF>
							<SW-CALPRM-REF>$ats_element_shiftview/CnvOfs_C</SW-CALPRM-REF>
							<SW-CALPRM-REF>$ats_element_shiftview/DfltVal_C</SW-CALPRM-REF>
ATS_SW_COLLECTION_2
							if($ats_rcc_enable_s eq "TRUE")
								{
$ats_sw_collection .= <<"ATS_SW_COLLECTION_2a";
							<SW-CALPRM-REF>$ats_element_shiftview/RCCVal_C</SW-CALPRM-REF>
							<SW-CALPRM-REF>$ats_element_shiftview/RCCEna_C</SW-CALPRM-REF>

ATS_SW_COLLECTION_2a
								}

							foreach my $temp_act (sort keys %{$valid_ats_element_name_ptr})
							{
								if($ats_element_shiftview eq Convert_Name($temp_act))
								{


								#Shiftview for the callibrations of actuators that have specific timers configured
									if( uc($$valid_ats_element_name_ptr{$temp_act}->{ATS_SPC_TMR}) eq 'ENABLE' )
									{

$ats_sw_collection .= <<"ATS_SW_COLLECTION_2b";

							<SW-CALPRM-REF>$ats_element_shiftview/TmrThrshld_C</SW-CALPRM-REF>
							<SW-CALPRM-REF>$ats_element_shiftview/TmrBehvr_C</SW-CALPRM-REF>

ATS_SW_COLLECTION_2b
										if ( uc($$valid_ats_element_name_ptr{$temp_act}->{ATS_SPCTMR_HEALING}) eq 'ENABLE' )
										{

$ats_sw_collection .= <<"ATS_SW_COLLECTION_2c";

							<SW-CALPRM-REF>$ats_element_shiftview/TmrHeal_C</SW-CALPRM-REF>

ATS_SW_COLLECTION_2c

										}
									}
								}
							}

							#Shiftview for the callibrations of sensors that have specific timers configured
							foreach my $temp_sens (sort keys %{$valid_ats_sensor_element_name_ptr})
							{
								if($ats_element_shiftview eq Convert_Name($temp_sens))
								{
									if ( uc($$valid_ats_sensor_element_name_ptr{$temp_sens}->{ATS_SPC_TMR}) eq 'ENABLE')
										{

$ats_sw_collection .= <<"ATS_SW_COLLECTION_2d";

							<SW-CALPRM-REF>$ats_element_shiftview/TmrThrshld_C</SW-CALPRM-REF>
							<SW-CALPRM-REF>$ats_element_shiftview/TmrBehvr_C</SW-CALPRM-REF>

ATS_SW_COLLECTION_2d
											if ( uc($$valid_ats_sensor_element_name_ptr{$temp_sens}->{ATS_SPCTMR_HEALING}) eq 'ENABLE' )
												{

$ats_sw_collection .= <<"ATS_SW_COLLECTION_2e";

							<SW-CALPRM-REF>$ats_element_shiftview/TmrHeal_C</SW-CALPRM-REF>

ATS_SW_COLLECTION_2e
												}
										}
								}
							}

						}
$ats_sw_collection .= <<"ATS_SW_COLLECTION_3";
						</SW-CALPRM-REFS>
						</SW-COLLECTION-CONT>
					</SW-COLLECTION>
ATS_SW_COLLECTION_3

					}

					else

					{
						push(@elements_invalid_module,@{$hash_ats_shiftview{$loop}});
					}

				}
			}

$ats_sw_collection .= <<"ATS_SW_COLLECTION_8";

  </SW-COLLECTIONS>
</SW-COLLECTION-SPEC>
ATS_SW_COLLECTION_8
	}

if(defined($ats_sw_collection))
{
	$PaVaSt =~ s/##SW-COLLECTION-TREE##/$ats_sw_collection/g;
}
else
{
	$PaVaSt =~ s/##SW-COLLECTION-TREE##/ /g;
}
$PaCoIn =$ats_sw_collection;

#--------------------------   E x p o r t   F i l e   ----------------------------------------------
my $ComDia_ATS = {};
if($platform eq "PCP")
{

    #this array includes a) all actuators and b) only those sensors, who have corresponding freeze elements
    $ComDia_ATS->{COMDIA_ATS_ACTUATOR_ELEMENTS} = [];
}

    $exportfile .=
    "<?xml version=\"1.0\" encoding=\"ISO-8859-1\" standalone=\"no\"\?>" . "\n\n" .

    "<!DOCTYPE CONF PUBLIC \"-//Robert Bosch GmbH//DTD CONF V 1.0//EN\" \"medc17_auto_export.dtd\">" . "\n" .
    "<CONF>" . "\n" .
    " " x 2 . "<CFGEXP>" . "\n" .
    " " x 4 . "<CFGEXP_ACTUATORS>" . "\n";

    foreach $loop (sort keys %{$valid_ats_element_name_ptr})
    {
        my $tmp_loop = Convert_Name($loop,$platform);

        $exportfile .=
        " " x 6 . "<CFGEXP_ACTUATOR>" . "\n" .
        " " x 8 . "<CFGEXP_ACTUATOR_TYPE>" . $valid_ats_element_name_ptr->{$loop}->{ATS_CLASS} . "</CFGEXP_ACTUATOR_TYPE>" . "\n\n" .

        " " x 8 . "<CFGEXP_ACTUATOR_NUMBER>" . $valid_ats_element_name_ptr->{$loop}->{ATS_NUMBER} . "</CFGEXP_ACTUATOR_NUMBER>" . "\n\n" .

        " " x 8 . "<CFGEXP_ACTUATOR_NAME>" . $tmp_loop . "</CFGEXP_ACTUATOR_NAME>" . "\n\n" .

        " " x 8 . "<CFGEXP_ACTUATOR_DESC>" . $valid_ats_element_name_ptr->{$loop}->{ATS_DESC} . "</CFGEXP_ACTUATOR_DESC>" . "\n\n" .

        " " x 8 . "<CFGEXP_ACTUATOR_MAX_INTERVENTION_TIME>" . $ats_config_h{"ATS_MAX_INTERVENTION_TIME"} . "</CFGEXP_ACTUATOR_MAX_INTERVENTION_TIME>" . "\n\n" . #<!-- direkter Wert oder Label, entspricht ATS_MAX_INTERVENTION_TIME -->

        " " x 8 . "<CFGEXP_ACTUATOR_VEHICLE_SPEED>" . $ats_config_h{"ATS_MAX_VEHICLE_SPEED"} . "</CFGEXP_ACTUATOR_VEHICLE_SPEED>" . "\n\n" . #<!-- direkter Wert oder Label, entspricht ATS_MAX_VEHICLE_SPEED -->

        " " x 8 . "<CFGEXP_ACTUATOR_ENGINE_SPEED>" . $ats_config_h{"ATS_MAX_ENGINE_SPEED"} . "</CFGEXP_ACTUATOR_ENGINE_SPEED>" . "\n\n" .   #<!-- direkter Wert oder Label, entspricht MAX_ENGINE_SPEED -->

        " " x 8 . "<CFGEXP_ACTUATOR_DEACTIVATED>" . $valid_ats_element_name_ptr->{$loop}->{ATS_TEST_DEACTIVATED} . "</CFGEXP_ACTUATOR_DEACTIVATED>" . "\n\n" .

        " " x 8 . "<CFGEXP_ACTUATOR_LIMIT_TYPE_MASK>" . $valid_ats_element_name_ptr->{$loop}->{ATS_LIMIT_TYPE_MASK} . "</CFGEXP_ACTUATOR_LIMIT_TYPE_MASK>" . "\n\n" .

        " " x 8 . "<CFGEXP_ACTUATOR_COMPU_METHOD>" . $valid_ats_element_name_ptr->{$loop}->{ATS_COMPU_METHOD} . "</CFGEXP_ACTUATOR_COMPU_METHOD>" . "\n\n" .

        " " x 8 . "<CFGEXP_ACTUATOR_LOWER_LIMIT>" . $valid_ats_element_name_ptr->{$loop}->{ATS_LOWER_LIMIT} . "</CFGEXP_ACTUATOR_LOWER_LIMIT>" . "\n\n" .

        " " x 8 . "<CFGEXP_ACTUATOR_UPPER_LIMIT>" . $valid_ats_element_name_ptr->{$loop}->{ATS_UPPER_LIMIT} . "</CFGEXP_ACTUATOR_UPPER_LIMIT>" . "\n\n" .

        " " x 8 . "<CFGEXP_ACTUATOR_STANDBY_DEFAULT_VALUE>" . $valid_ats_element_name_ptr->{$loop}->{ATS_STANDBY_DEFAULT_VALUE} . "</CFGEXP_ACTUATOR_STANDBY_DEFAULT_VALUE>" . "\n\n" .

        " " x 8 . "<CFGEXP_ACTUATOR_POS_SIGNUM>" . $valid_ats_element_name_ptr->{$loop}->{ATS_POS_SIGNUM} . "</CFGEXP_ACTUATOR_POS_SIGNUM>" . "\n\n";

        if(($valid_ats_element_name_ptr->{$loop}->{ATS_CLASS}) eq "digital")
        {
            if(exists($valid_ats_element_name_ptr->{$loop}->{ATS_DIGITAL_ACTUATOR}->{ATS_OFF_VALUE}))
            {
                $exportfile .=
                " " x 8 . "<CFGEXP_ACTUATOR_ATS_OFF_VALUE>" . $valid_ats_element_name_ptr->{$loop}->{ATS_DIGITAL_ACTUATOR}->{ATS_OFF_VALUE} . "</CFGEXP_ACTUATOR_ATS_OFF_VALUE>" . "\n\n";

            }

            if(exists($valid_ats_element_name_ptr->{$loop}->{ATS_DIGITAL_ACTUATOR}->{ATS_ON_VALUE}))
            {
                foreach $loop1 (sort {$a <=> $b} @{$valid_ats_element_name_ptr->{$loop}->{ATS_DIGITAL_ACTUATOR}->{ATS_ON_VALUE}})
                {
                    $exportfile .=
                    " " x 8 . "<CFGEXP_ACTUATOR_ATS_ON_VALUE>" . $loop1 . "</CFGEXP_ACTUATOR_ATS_ON_VALUE>" . "\n\n";
                };
            }
        }

        $exportfile .=
        " " x 8 . "<CFGEXP_ACTUATOR_ATS_DATA_TYPE>" . $valid_ats_element_name_ptr->{$loop}->{ATS_DATA_TYPE} . "</CFGEXP_ACTUATOR_ATS_DATA_TYPE>" . "\n\n" .

        " " x 6 . "</CFGEXP_ACTUATOR>" . "\n\n";
	if($platform eq "PCP")
		{

        #ComDia part for actuators
        my $comdia = {};
        $comdia->{COMDIA_ATS_NAME}->{content} = $loop;
        $comdia->{COMDIA_ATS_ACTUATOR_EXPORT}->{CFGEXP_ACTUATOR_TYPE}->{content} = $valid_ats_element_name_ptr->{$loop}->{ATS_CLASS};
        $comdia->{COMDIA_ATS_ACTUATOR_EXPORT}->{CFGEXP_ACTUATOR_NUMBER}->{content} = $valid_ats_element_name_ptr->{$loop}->{ATS_NUMBER};
        $comdia->{COMDIA_ATS_ACTUATOR_EXPORT}->{CFGEXP_ACTUATOR_NAME}->{content} = $loop;
        $comdia->{COMDIA_ATS_ACTUATOR_EXPORT}->{CFGEXP_ACTUATOR_DESC}->{content} = $valid_ats_element_name_ptr->{$loop}->{ATS_DESC};
        $comdia->{COMDIA_ATS_ACTUATOR_EXPORT}->{CFGEXP_ACTUATOR_MAX_INTERVENTION_TIME}->{content} = $valid_ats_element_name_ptr->{$loop}->{ATS_CLASS};
        $comdia->{COMDIA_ATS_ACTUATOR_EXPORT}->{CFGEXP_ACTUATOR_VEHICLE_SPEED}->{content} = $ats_config_h{"ATS_MAX_VEHICLE_SPEED"};
        $comdia->{COMDIA_ATS_ACTUATOR_EXPORT}->{CFGEXP_ACTUATOR_ENGINE_SPEED}->{content} = $ats_config_h{"ATS_MAX_ENGINE_SPEED"};
        $comdia->{COMDIA_ATS_ACTUATOR_EXPORT}->{CFGEXP_ACTUATOR_DEACTIVATED}->{content} = $valid_ats_element_name_ptr->{$loop}->{ATS_TEST_DEACTIVATED};
        $comdia->{COMDIA_ATS_ACTUATOR_EXPORT}->{CFGEXP_ACTUATOR_LIMIT_TYPE_MASK}->{content} = $valid_ats_element_name_ptr->{$loop}->{ATS_LIMIT_TYPE_MASK};
        $comdia->{COMDIA_ATS_ACTUATOR_EXPORT}->{CFGEXP_ACTUATOR_COMPU_METHOD}->{content} = $valid_ats_element_name_ptr->{$loop}->{ATS_COMPU_METHOD};
        $comdia->{COMDIA_ATS_ACTUATOR_EXPORT}->{CFGEXP_ACTUATOR_LOWER_LIMIT}->{content} = $valid_ats_element_name_ptr->{$loop}->{ATS_LOWER_LIMIT};
        $comdia->{COMDIA_ATS_ACTUATOR_EXPORT}->{CFGEXP_ACTUATOR_UPPER_LIMIT}->{content} = $valid_ats_element_name_ptr->{$loop}->{ATS_UPPER_LIMIT};
        $comdia->{COMDIA_ATS_ACTUATOR_EXPORT}->{CFGEXP_ACTUATOR_STANDBY_DEFAULT_VALUE}->{content} = $valid_ats_element_name_ptr->{$loop}->{ATS_STANDBY_DEFAULT_VALUE};
        $comdia->{COMDIA_ATS_ACTUATOR_EXPORT}->{CFGEXP_ACTUATOR_POS_SIGNUM}->{content} = $valid_ats_element_name_ptr->{$loop}->{ATS_POS_SIGNUM};
        $comdia->{COMDIA_ATS_ACTUATOR_EXPORT}->{CFGEXP_ACTUATOR_ATS_DATA_TYPE}->{content} = $valid_ats_element_name_ptr->{$loop}->{ATS_DATA_TYPE};
        if(($valid_ats_element_name_ptr->{$loop}->{ATS_CLASS}) eq "digital")
        {
            if(exists($valid_ats_element_name_ptr->{$loop}->{ATS_DIGITAL_ACTUATOR}->{ATS_OFF_VALUE}))
            {
                $comdia->{COMDIA_ATS_ACTUATOR_EXPORT}->{CFGEXP_ACTUATOR_ATS_OFF_VALUE}->{content} = $valid_ats_element_name_ptr->{$loop}->{ATS_DIGITAL_ACTUATOR}->{ATS_OFF_VALUE};
            }

            if(exists($valid_ats_element_name_ptr->{$loop}->{ATS_DIGITAL_ACTUATOR}->{ATS_ON_VALUE}))
            {
                foreach $loop1 (sort {$a <=> $b} @{$valid_ats_element_name_ptr->{$loop}->{ATS_DIGITAL_ACTUATOR}->{ATS_ON_VALUE}})
                {
                    $comdia->{COMDIA_ATS_ACTUATOR_EXPORT}->{CFGEXP_ACTUATOR_ATS_ON_VALUE}->{content} = $loop1;
                };
            }
        }

        my $href = getFreezeActuatorSdCaption($PtHash, $loop);
        if(defined $href)
        {
            $comdia->{COMDIA_ATS_ACTUATOR_FREEZE}->{content} = $href;
        }

        push @{$ComDia_ATS->{COMDIA_ATS_ACTUATOR_ELEMENTS}}, $comdia;
		}
    }
if($platform eq "PCP")
	{

    #ComDia part for sensors
    my $aref = getSensorFreezeARef($valid_ats_sensor_element_name_ptr, $PtHash);
    if(defined $aref)
    {
        $ComDia_ATS->{COMDIA_ATS_SENSOR_ELEMENTS}->{content} = $aref;
    }
    #at this point ComDia_ATS is ready
    if (conf_process::IsModuleExistent('ComDia_ATS'))
    {
        conf_process::Push( WhoAmI(), ['ComDia_ATS', 'COMDIA_ATS_ACTUATOR_ELEMENTS'], $ComDia_ATS->{COMDIA_ATS_ACTUATOR_ELEMENTS} );
        conf_process::Push( WhoAmI(), ['ComDia_ATS', 'COMDIA_ATS_SENSOR_ELEMENTS'],   $ComDia_ATS->{COMDIA_ATS_SENSOR_ELEMENTS} );
    }
	}

    $exportfile .=
    " " x 4 . "</CFGEXP_ACTUATORS>" . "\n" .
    " " x 2 . "</CFGEXP>" . "\n" .
    "</CONF>";

#--------------------------   R e p o r t   F i l e   ----------------------------------------------

#Generate the string for the report file

if($platform eq "PCP")
{
    # create new pointer for report file with information of TAGs that are overwritten by freeze configuration
    %valid_ats_element_name_report_hash = %{$valid_ats_element_name_ptr};

    # loop over all actuators
    foreach $name (@hashAtsCfg)
    {
       # write actuator element name in variable
       $ats_element_name = $name->{ATS_ELEMENT_NAME}->{content};

            # search for all keys inside a certain actuator
            foreach my $elmName  (sort(keys(%{$name})))
            {
				 if( ($elmName eq "DESC") and defined($name->{$elmName}->{overwritten}) and ($name->{$elmName}->{overwritten} eq "1"))
                 {
                    $valid_ats_element_name_report_hash{$ats_element_name}{$elmName} = $valid_ats_element_name_report_hash{$ats_element_name}{ATS_DESC}." - value overwritten by freeze configuration!!";
                    $valid_ats_element_name_report_hash{$ats_element_name}{ATS_DESC} = $valid_ats_element_name_report_hash{$ats_element_name}{$elmName};
                 }
                 else
                 {
                     # exclude replace of some special keys
                     if( ($elmName !~ /(FileRef_Freeze)|(FileRef)|(Module)|(ATS_DIGITAL_ACTUATOR)/) and (ref($name) eq "HASH"))
                     {
                         # check if the element is marked
						 if ((defined($name->{$elmName}->{VT}->{overwritten}) and ($name->{$elmName}->{VT}->{overwritten} eq "1"))||
							(defined($name->{$elmName}->{V}->{overwritten}) and ($name->{$elmName}->{V}->{overwritten} eq "1")))
                        {
                             # add mark to the element if necessary
                             $valid_ats_element_name_report_hash{$ats_element_name}{$elmName} = $valid_ats_element_name_report_hash{$ats_element_name}{$elmName}." - value overwritten by freeze configuration!!";
                         }
						 if(defined($name->{$elmName}->{overwritten}) and ($name->{$elmName}->{overwritten} eq "1"))
							{
								if ($elmName eq "ATS_TSTCOMBRKN")
								{
									$valid_ats_element_name_report_hash{$ats_element_name}{$elmName} = $valid_ats_element_name_report_hash{$ats_element_name}{$elmName}." - value overwritten by freeze configuration!!";
									$valid_ats_element_name_report_hash{$ats_element_name}{Behavior} = $valid_ats_element_name_report_hash{$ats_element_name}{Behavior}." - value overwritten by freeze configuration!!";
								}
							}
                     }
                     if( ($elmName =~ /(ATS_DIGITAL_ACTUATOR)/) and (ref($name) eq "HASH"))
                     {
                      if (defined($name->{$elmName}->{ATS_OFF_VALUE}->{overwritten}) and ($name->{$elmName}->{ATS_OFF_VALUE}->{overwritten} eq "1"))
                       {
                          $valid_ats_element_name_report_hash{$ats_element_name}{$elmName}{ATS_OFF_VALUE} = $valid_ats_element_name_report_hash{$ats_element_name}{$elmName}{ATS_OFF_VALUE}." - value overwritten by freeze configuration!!";
                       }
                       if (defined($name->{$elmName}->{ATS_ON_VALUES}))
                       {
                           if (defined($name->{$elmName}->{ATS_ON_VALUES}->{ATS_ON_VALUE}))
                           {
                             my $ptr = $name->{$elmName}->{ATS_ON_VALUES}->{ATS_ON_VALUE};
                             my $valid_ptr =  $valid_ats_element_name_report_hash{$ats_element_name}{$elmName}{ATS_ON_VALUE};
                             foreach my $loop(@$ptr)
                             {
                                my $cnt = 0;
								if (defined($loop->{overwritten}) and $loop->{overwritten} eq "1")
                                  {
                                    while ($cnt < scalar(@{$valid_ptr}))
                                         {
                                           if($loop->{content} == ${$valid_ptr}[$cnt])
                                           {
                                             ${$valid_ptr}[$cnt] = ${$valid_ptr}[$cnt]." - value overwritten by freeze configuration!!";
                                           }
                                           $cnt++;
                                         }
                                  }
                             }
                           }
                       }
                     }
                 }
            }
    }



    # create new pointer for report file with information of TAGs that are overwritten by freeze configuration
    %valid_ats_sensor_element_name_report_hash = %{$valid_ats_sensor_element_name_ptr};

    # loop over all sensors
    foreach $name (@hashAtsSensorCfg)
    {
       # write actuator element name in variable
       $ats_sensor_element_name = $name->{ATS_SENSOR_ELEMENT_NAME}->{content};

            # search for all keys inside a certain sensor
            foreach my $elmName  (sort(keys(%{$name})))
            {

				 if(($elmName eq "DESC") and defined($name->{$elmName}->{overwritten}) and ($name->{$elmName}->{overwritten} eq "1"))
				 #if(($elmName eq "DESC") and defined($name->{$elmName}->{overwritten}) and ($name->{$elmName}->{overwritten} eq "1"))
                 {
                    $valid_ats_sensor_element_name_report_hash{$ats_sensor_element_name}{$elmName} = $valid_ats_sensor_element_name_report_hash{$ats_sensor_element_name}{ATS_DESC}." - value overwritten by freeze configuration!!";
                    $valid_ats_sensor_element_name_report_hash{$ats_sensor_element_name}{ATS_DESC} = $valid_ats_sensor_element_name_report_hash{$ats_sensor_element_name}{$elmName};
                 }
                 else
                 {
                     # exclude replace of some special keys
                     if( ($elmName !~ /(FileRef_Freeze)|(FileRef)|(Module)/) and (ref($name) eq "HASH"))
                     {
                         # check if the element is marked
						 if ((defined($name->{$elmName}->{VT}->{overwritten}) and ($name->{$elmName}->{VT}->{overwritten} eq "1"))||
								(defined($name->{$elmName}->{V}->{overwritten}) and ($name->{$elmName}->{V}->{overwritten} eq "1")))
                         {
                             # add mark to the element if necessary
                             $valid_ats_sensor_element_name_report_hash{$ats_sensor_element_name}{$elmName} = $valid_ats_sensor_element_name_report_hash{$ats_sensor_element_name}{$elmName}." - value overwritten by freeze configuration!!";
                         }
						 if(defined($name->{$elmName}->{overwritten}) and ($name->{$elmName}->{overwritten} eq "1"))
							{
								if ($elmName eq "ATS_TSTCOMBRKN")
								{
									$valid_ats_sensor_element_name_report_hash{$ats_sensor_element_name}{$elmName} = $valid_ats_sensor_element_name_report_hash{$ats_sensor_element_name}{$elmName}." - value overwritten by freeze configuration!!";
									$valid_ats_sensor_element_name_report_hash{$ats_sensor_element_name}{Behavior} = $valid_ats_sensor_element_name_report_hash{$ats_sensor_element_name}{Behavior}." - value overwritten by freeze configuration!!";
								}
							}
                     }
                 }
            }
    }
}



$Report_ph->{number_total} = $ats_numOfElements_s;

$Report_ph->{number_spctmr} = $SpcTmrEleCount;


if($platform eq "PCP")
{

$Report_ph->{number_actor} = keys %valid_ats_element_name_report_hash;
#$Report_ph->{number_actor} = keys %{$valid_ats_element_name_ptr};
}
if($platform eq "CVP")
{
	$Report_ph->{number_actor} = keys %{$valid_ats_element_name_ptr};
}

if($platform eq "PCP")
{
	$Report_ph->{number_sensor} = keys %valid_ats_sensor_element_name_report_hash;
	#$Report_ph->{number_sensor} = keys %{$valid_ats_sensor_element_name_ptr};
}
if($platform eq "CVP")
{
	$Report_ph->{number_sensor} = keys %{$valid_ats_sensor_element_name_ptr};
}

$Report_ph->{valid_ats_element_name} = $valid_ats_element_name_ptr;

$Report_ph->{invalid_ats_element_name} = $invalid_ats_element_name;

$Report_ph->{warning_ats_element_name} = $warning_ats_element_name;

$Report_ph->{valid_ats_sensor_element_name} = $valid_ats_sensor_element_name_ptr;

$Report_ph->{invalid_ats_sensor_element_name} = $invalid_ats_sensor_element_name;

$Report_ph->{warning_ats_sensor_element_name} = $warning_ats_sensor_element_name;
push(@{$Report_ph->{elements_shifted}},@elements_shifted);
push (@{$Report_ph->{elements_invalid_module}},@elements_invalid_module);
if($platform eq "PCP")
{

my $fr = undef;
if(exists $PtHash->{ATS}->{ATS_FREEZE_ELEMENT})
{
    $fr = $PtHash->{ATS}->{ATS_FREEZE_ELEMENT};
}
$Report_ph->{freeze_actuator} = $fr;

$fr = undef;
if(exists $PtHash->{ATS}->{ATS_FREEZE_SENSOR_ELEMENTS} and exists $PtHash->{ATS}->{ATS_FREEZE_SENSOR_ELEMENTS}->{ATS_FREEZE_SENSOR_ELEMENT})
{
    $fr = $PtHash->{ATS}->{ATS_FREEZE_SENSOR_ELEMENTS}->{ATS_FREEZE_SENSOR_ELEMENT};
}
$Report_ph->{freeze_sensor} = $fr;
}

ats_report::CreateReport($Report_ph, $Report, $platform, WhoAmI());


#--------------------------------------------------------------------------------------------------#
## prepare a hash to generate files, which will be passed over to the function "Generate"
    @hashGenerateFiles = (
        {
           FILENAME => $$PtIncDir . $gen_files{"headers"}[0],       #generate ats_auto_conf.h
           CONTENT => $hfile,
        },
        {
           FILENAME => $$PtSrcDir . $gen_files{"csources"}[0],      #generate ats_auto_conf.c
           CONTENT => $cfile,
        },

        {
           FILENAME => $$PtSrcDir . $gen_files{"pavastvariant"}[0],        #generate ats_auto_pavast.xml
           CONTENT => $PaVaSt,
        },
#
#           {
#              FILENAME => $$PtSrcDir . $gen_files{"pacoin"}[0],        #generate ats_auto_pacoin.xml
#              CONTENT => $PaCoIn,
#           },
        {
           FILENAME => $$PtSrcDir . $gen_files{"pavala"}[0],        #generate ats_auto_pacoin.xml
           CONTENT => $PaVaLa{de},
        },
        {
           FILENAME => $$PtSrcDir . $gen_files{"pavala"}[1],        #generate ats_auto_pacoin.xml
           CONTENT => $PaVaLa{en},
        },
        {
           FILENAME => $$PtSrcDir . $gen_files{"pavala"}[2],        #generate ats_auto_pacoin.xml
           CONTENT => $PaVaLa{it},
        },
        {
           FILENAME => $$PtSrcDir . $gen_files{"pavala"}[3],        #generate ats_auto_pacoin.xml
           CONTENT => $PaVaLa{fr},
        },
        {
           FILENAME => $$PtExportDir . $gen_files{"exports"}[0],    #generate ats_export.xml
           CONTENT => $exportfile,
        },
        {
           FILENAME => $$PtReportDir . "/ats_report.txt",           #generate ats_report.txt
           CONTENT => $Report->{report}->{content},
        },


    );


}
 #END of sub processDefinitions


#---------------------------------------------------------------------------------------------------
# STEP 4:
# - Store the values passed over by the call of processDefinition (see comments behind "$_[x]")
# - Define variables to store the string for the file-generation
#---------------------------------------------------------------------------------------------------

#---------------------------------------------------------------------------------------------------
# STEP 5:
# - Define variables to store the configured values
# - Put all the elements, which are currently stored in a hash, to an array
# - Loop through all elements, which have been configured
# - Read out configured values (in this example just one value (AVS_ELEMENT_NAME) is read out)
#---------------------------------------------------------------------------------------------------

#---------------------------------------------------------------------------------------------------
# STEP 6:
# - Put all the elements, which are currently stored in a hash, to an array
# - Loop through all elements, which have been configured
# - Read out configured values (in this example just one value (AVS_ELEMENT_NAME) is read out)
#---------------------------------------------------------------------------------------------------

} #END of sub Forward




#--------------------------------------   S E C T I O N   1 2   ------------------------------------

# Function Generate
# -----------------


#---------------------------------------------------------------------------------------------------
# Generate
#
# Generate all files here.
#---------------------------------------------------------------------------------------------------
sub Generate
{
    my $name;

    conf_process::Log("# begin generate phase for " . WhoAmI() . "\n");

# Compute data you want to write to the output files and generate the output files here.
# Please use the method conf_process::GenerateFile($filename, $filecontent) to generate the
# output files;
#

    # loop through all files which have to be generated
    foreach $name (@hashGenerateFiles)
    {
        conf_process::GenerateFile($name->{FILENAME},
                                   $name->{CONTENT});
    }
}



#--------------------------------------   S E C T I O N   1 3   ------------------------------------


####################################################################################################
# Hex2Dez
# Checks wether the given parameter is a hexadecimal value and converts it to decimal in case it is.
# $_[0] Value
# Returns the decimal representation of the value
####################################################################################################
sub Hex2Dez
{
  my  $temp = $_[0];
  if($temp =~ /0x/i)
  {
    #Value seems to be hexadecimal and needs to be converted
    $temp = hex("$temp");
  }
  return $temp;
}

####################################################################################################
# Dez2Hex
# Checks wether the given parameter is a hexadecimal value and converts it to decimal in case it is.
# $_[0] Value
# Returns the decimal representation of the value
####################################################################################################
sub Dez2Hex
{
  return (sprintf("0x%02x", $_[0]));
}

####################################################################################################
# Get_Value_of_tags
#
# $_[0] hash
# $_[1] tag
# $_[2] warning
#
# Returns array with the type and with the content
# type, content
####################################################################################################
sub Get_Value_of_tags
{
    my $name_hash   =  $_[0];
    my $tag         =  $_[1];
    my $warning     =  $_[2];
    my @RetVal;
    my $Type;
    my $Content;
    my $tmp;

 #remove whitespaces in front of and after the text
	if(exists ($name_hash->{$tag}->{content}))
    {
	    $name_hash->{$tag}->{content} =~ s/\s*(\w+)\s*/$1/g;
    }

    if(exists $name_hash->{$tag}->{V})
    {
        $Type = "V";
		$Content = $name_hash->{$tag}->{V}->{content};
    }
    else
    {
        $Type = "VT";
		$Content = $name_hash->{$tag}->{VT}->{content};
    }
     push @RetVal, $Type, $Content;
     return @RetVal;
}

####################################################################################################
# Get_Value_of_sensor_tags
#
# $_[0] hash
# $_[1] tag
# $_[2] warning
#
# Returns array with the type and with the content
# type, content
####################################################################################################
sub Get_Value_of_sensor_tags
{
    my $name_hash   =  $_[0];
    my $tag         =  $_[1];
    my $warning     =  $_[2];
    my @RetVal;
    my $Type;
    my $Content;
    my $tmp;

    #remove whitespaces in front of and after the text
    if(exists ($name_hash->{$tag}->{content}))
    {
   	 	$name_hash->{$tag}->{content} =~ s/\s*(\w+)\s*/$1/g;
	}

    if(exists $name_hash->{$tag}->{V})
    {
        $Type = "V";

        $Content = $name_hash->{$tag}->{V}->{content};
    }
    else
    {
        $Type = "VT";

        $Content = $name_hash->{$tag}->{VT}->{content};
    }

     push @RetVal, $Type, $Content;
     return @RetVal;
}

####################################################################################################
# Convert_Name
#
# Get the name converts it and give it converted back.
#
# Returns converted name
####################################################################################################
sub Convert_Name
{
    my ($name)  = $_[0];
    my $platform_local = $_[1];
    my $repl_name;
    my $conv_name = $name;

    if($name =~ m/(.*_O_D_.*)|(.*_O_P_.*)/)
    {
        #remove _O_D oder _O_P
        $conv_name =~ s/_O_[DP]//g;
    }
    else
    {
        #append _ATS
        $conv_name .= "_ATS";
    }
    if($platform_local eq "CVP")
	{
		# check if an replacement for the name is available
		foreach $repl_name (@ats_std_process::hashAtsReplace)
		{
			my $tmp_elemname_s;

			if(!defined($repl_name->{ATS_ELEMENT_NAME}->{content}) || $repl_name->{ATS_ELEMENT_NAME}->{content} eq "")
			{
				conf_process::Exit("Element Name not existing" . $repl_name->{FileRef});
			}

			$tmp_elemname_s = $repl_name->{ATS_ELEMENT_NAME}->{content};

			#Remove whitespaces
			$tmp_elemname_s  =~ s/\s*(\w+)\s*/$1/g;
			#compare the element names
			if($name eq $tmp_elemname_s)
			{
				if($tmp_elemname_s eq $repl_name->{ATS_NEW_ATS_NAME}->{content})
				{
					conf_process::Exit("New configured name must be different to old element name" . $repl_name->{FileRef} . " Element: " . $tmp_elemname_s);
				}
				# match -> replace the element name with the new one
				$conv_name = $repl_name->{ATS_NEW_ATS_NAME}->{content};
				last;
			}
		}
	}
    return $conv_name;
}

####################################################################################################
# Convert_RCC_Name
#
# Get the name converts it and give it converted back.
#
# Returns converted name
####################################################################################################
sub Convert_RCC_Name
{
    my ($name)  = $_[0];
    my $platform_local = $_[1];
    my $repl_name;
    my $conv_name = $name."_RCC";

	if($platform_local eq "CVP")
	{
		# check if an replacement for the name is available
		foreach $repl_name (@ats_std_process::hashAtsReplace)
		{
			my $tmp_elemname_s;

			if(!defined($repl_name->{ATS_ELEMENT_NAME}->{content}) || $repl_name->{ATS_ELEMENT_NAME}->{content} eq "")
			{
				conf_process::Exit("Element Name not existing" . $repl_name->{FileRef});
			}

			$tmp_elemname_s = $repl_name->{ATS_ELEMENT_NAME}->{content};

			#Remove whitespaces
			$tmp_elemname_s  =~ s/\s*(\w+)\s*/$1/g;
			#compare the element names
			if($name eq $tmp_elemname_s)
			{
				if($tmp_elemname_s eq $repl_name->{ATS_NEW_RCC_NAME}->{content})
				{
					conf_process::Exit("New configured name must be different to old element name" . $repl_name->{FileRef} . " Element: " . $tmp_elemname_s);
				}
				# match -> replace the element name with the new one
				$conv_name = $repl_name->{ATS_NEW_RCC_NAME}->{content};
				last;
			}
		}
	}
    return $conv_name;
}

####################################################################################################
# PrintClassMembers
#   appends the class members to pavala file
#  parameters: pavala file and class name
####################################################################################################
sub PrintClassMembers
{
	 my  ($ats_PaVaLa_Instance, $classname, $lang) = @_;
	$ats_PaVaLa_Instance .= "<SW-CALPRM-PROTOTYPE ID=\"".$classname."_LimitTypeMsk_C\">";

            if ($lang eq "en")
            {
                $ats_PaVaLa_Instance .= "                        <LONG-NAME>Tester demand monitoring enable mask for actuators</LONG-NAME>\n";
            }
            elsif ($lang eq "de")
            {
               $ats_PaVaLa_Instance .= "                        <LONG-NAME>Tester Anforderungs Überwachungs Maske für Steller</LONG-NAME>\n";
            }
            elsif ($lang eq "fr")
            {
               $ats_PaVaLa_Instance .= "                        <LONG-NAME>Masque surveillance de demande du testeur pour les actuateurs</LONG-NAME>\n";
            }
            elsif ($lang eq "it")
            {
               $ats_PaVaLa_Instance .= "                        <LONG-NAME>Attivare/disattivare standbytest</LONG-NAME>\n";
            }
$ats_PaVaLa_Instance .= <<"ATS_PAVALA_5_2";
                        <SHORT-NAME>LimitTypeMsk_C</SHORT-NAME>
                        <CATEGORY>VALUE</CATEGORY>
                     </SW-CALPRM-PROTOTYPE>
ATS_PAVALA_5_2

	$ats_PaVaLa_Instance .= "<SW-CALPRM-PROTOTYPE ID=\"".$classname."_CnvNorm_C\">";

            if ($lang eq "en")
            {
               $ats_PaVaLa_Instance .= "                        <LONG-NAME>Conversion norm used for conversion to/from internal scaling</LONG-NAME>\n";
            }
            elsif ($lang eq "de")
            {
                $ats_PaVaLa_Instance .= "                        <LONG-NAME>Normierung für die Umrechnung</LONG-NAME>\n";
            }
            elsif ($lang eq "fr")
            {
                $ats_PaVaLa_Instance .= "                        <LONG-NAME>Normalisation pour la conversion</LONG-NAME>\n";
            }
            elsif ($lang eq "it")
            {
                $ats_PaVaLa_Instance .= "                        <LONG-NAME>Maschera del monitoraggio della attivazione delle richieste del tester per gli attuatori</LONG-NAME>\n";
            }
$ats_PaVaLa_Instance .= <<"ATS_PAVALA_5_3";
                        <SHORT-NAME>CnvNorm_C</SHORT-NAME>
                        <CATEGORY>VALUE</CATEGORY>
                     </SW-CALPRM-PROTOTYPE>
ATS_PAVALA_5_3

	$ats_PaVaLa_Instance .= "<SW-CALPRM-PROTOTYPE ID=\"".$classname."_LowLim_C\">";

            if ($lang eq "en")
            {
                $ats_PaVaLa_Instance .= "                        <LONG-NAME>Lower limit for monitoring</LONG-NAME>\n";
            }
            elsif ($lang eq "de")
            {
                $ats_PaVaLa_Instance .= "                        <LONG-NAME>Untere Grenze für das Monitoring</LONG-NAME>\n";
            }
            elsif ($lang eq "fr")
            {
               $ats_PaVaLa_Instance .= "                        <LONG-NAME>Limite inférieure de la surveillance</LONG-NAME>\n";
            }
            elsif ($lang eq "it")
            {
               $ats_PaVaLa_Instance .= "                        <LONG-NAME>Limite inferiore per il monitoring</LONG-NAME>\n";
            }

$ats_PaVaLa_Instance .= <<"ATS_PAVALA_5_4";
                        <SHORT-NAME>LowLim_C</SHORT-NAME>
                        <CATEGORY>VALUE</CATEGORY>
                     </SW-CALPRM-PROTOTYPE>
ATS_PAVALA_5_4

	$ats_PaVaLa_Instance .= "<SW-CALPRM-PROTOTYPE ID=\"".$classname."_UpLim_C\">";

                if ($lang eq "en")
                {
                    $ats_PaVaLa_Instance .= "                        <LONG-NAME>Upper limit for monitoring</LONG-NAME>\n";
                }
                elsif ($lang eq "de")
                {
                    $ats_PaVaLa_Instance .= "                        <LONG-NAME>Obere Grenze für das Monitoring</LONG-NAME>\n";
                }
                elsif ($lang eq "fr")
                {
                    $ats_PaVaLa_Instance .= "                        <LONG-NAME>Limite supérieure de la surveillance</LONG-NAME>\n";
                }
                elsif ($lang eq "it")
                {
                    $ats_PaVaLa_Instance .= "                        <LONG-NAME>Limite superiore per il monitoring</LONG-NAME>\n";
                }
$ats_PaVaLa_Instance .= <<"ATS_PAVALA_5_5";
                        <SHORT-NAME>UpLim_C</SHORT-NAME>
                        <CATEGORY>VALUE</CATEGORY>
                     </SW-CALPRM-PROTOTYPE>
ATS_PAVALA_5_5
	$ats_PaVaLa_Instance .= "<SW-CALPRM-PROTOTYPE ID=\"".$classname."_CnvFac_C\">";

                if ($lang eq "en")
                {
                    $ats_PaVaLa_Instance .= "                        <LONG-NAME>Factor used for conversion to/from internal scaling</LONG-NAME>\n";
                }
                elsif ($lang eq "de")
                {
                    $ats_PaVaLa_Instance .= "                        <LONG-NAME>Faktor für die Umrechnung</LONG-NAME>\n";
                }
                elsif ($lang eq "fr")
                {
                    $ats_PaVaLa_Instance .= "                        <LONG-NAME>Facteur de conversion</LONG-NAME>\n";
                }
                elsif ($lang eq "it")
                {
                    $ats_PaVaLa_Instance .= "                        <LONG-NAME>Fattore usato per la conversione a/da scala interna</LONG-NAME>\n";
                }
$ats_PaVaLa_Instance .= <<"ATS_PAVALA_5_6";
                        <SHORT-NAME>CnvFac_C</SHORT-NAME>
                        <CATEGORY>VALUE</CATEGORY>
                     </SW-CALPRM-PROTOTYPE>
ATS_PAVALA_5_6

	$ats_PaVaLa_Instance .= "<SW-CALPRM-PROTOTYPE ID=\"".$classname."_CnvOfs_C\">";

                if ($lang eq "en")
                {
                    $ats_PaVaLa_Instance .= "                        <LONG-NAME>Offset used for conversion to/from internal scaling</LONG-NAME>\n";
                }
                elsif ($lang eq "de")
                {
                    $ats_PaVaLa_Instance .= "                        <LONG-NAME>Offset für die Umrechnung</LONG-NAME>\n";
                }
                elsif ($lang eq "fr")
                {
                    $ats_PaVaLa_Instance .= "                        <LONG-NAME>Offset pour la conversion</LONG-NAME>\n" ;
                }
                elsif ($lang eq "it")
                {
                    $ats_PaVaLa_Instance .= "                        <LONG-NAME>Offset usato per la conversione a/da scala interna</LONG-NAME>\n";
                }
$ats_PaVaLa_Instance .= <<"ATS_PAVALA_5_7";
                        <SHORT-NAME>CnvOfs_C</SHORT-NAME>
                        <CATEGORY>VALUE</CATEGORY>
                     </SW-CALPRM-PROTOTYPE>
ATS_PAVALA_5_7

	$ats_PaVaLa_Instance .= "<SW-CALPRM-PROTOTYPE ID=\"".$classname."_DfltVal_C\">";
                if ($lang eq "en")
                {
                    $ats_PaVaLa_Instance .= "                        <LONG-NAME>Default value for standbytest</LONG-NAME>\n";
                }
                elsif ($lang eq "de")
                {
                   $ats_PaVaLa_Instance .= "                        <LONG-NAME>Vorgabewert für standbytest</LONG-NAME>\n";
                }
                elsif ($lang eq "fr")
                {
                    $ats_PaVaLa_Instance .= "                        <LONG-NAME>Valeur prédite pour le test de stand-by</LONG-NAME>\n";
                }
                elsif ($lang eq "it")
                {
                    $ats_PaVaLa_Instance .= "                        <LONG-NAME>Valore die default per lo standbytest</LONG-NAME>\n";
                }
$ats_PaVaLa_Instance .= <<"ATS_PAVALA_5_8";
                        <SHORT-NAME>DfltVal_C</SHORT-NAME>
                        <CATEGORY>VALUE</CATEGORY>
                     </SW-CALPRM-PROTOTYPE>
ATS_PAVALA_5_8

#if timer class
if(($classname eq "ATS_CfgDataSINT16TimerNoHeal_s")||($classname eq "ATS_CfgDataSINT16TimerHeal_s")||($classname eq "ATS_CfgDataUINT16TimerNoHeal_s")||($classname eq "ATS_CfgDataUINT16TimerHeal_s"))
{
$ats_PaVaLa_Instance .= "<SW-CALPRM-PROTOTYPE ID=\"".$classname."TmrThrshld_C\">";
                if ($lang eq "en")
                {
                    $ats_PaVaLa_Instance .= "                        <LONG-NAME>Threshold Value for specific timer</LONG-NAME>\n";
                }
                elsif ($lang eq "de")
                {
                   $ats_PaVaLa_Instance .= "                        <LONG-NAME></LONG-NAME>\n";
                }
                elsif ($lang eq "fr")
                {
                    $ats_PaVaLa_Instance .= "                        <LONG-NAME></LONG-NAME>\n";
                }
                elsif ($lang eq "it")
                {
                    $ats_PaVaLa_Instance .= "                        <LONG-NAME></LONG-NAME>\n";
                }
$ats_PaVaLa_Instance .= <<"ATS_PAVALA_5_Z";
                        <SHORT-NAME>TmrThrshld_C</SHORT-NAME>
                        <CATEGORY>VALUE</CATEGORY>
                     </SW-CALPRM-PROTOTYPE>
ATS_PAVALA_5_Z

$ats_PaVaLa_Instance .= "<SW-CALPRM-PROTOTYPE ID=\"".$classname."_TmrBehvr_C\">";
                if ($lang eq "en")
                {
                    $ats_PaVaLa_Instance .= "                        <LONG-NAME>Timer behaviour for specific timer</LONG-NAME>\n";
                }
                elsif ($lang eq "de")
                {
                   $ats_PaVaLa_Instance .= "                        <LONG-NAME></LONG-NAME>\n";
                }
                elsif ($lang eq "fr")
                {
                    $ats_PaVaLa_Instance .= "                        <LONG-NAME></LONG-NAME>\n";
                }
                elsif ($lang eq "it")
                {
                    $ats_PaVaLa_Instance .= "                        <LONG-NAME></LONG-NAME>\n";
                }
$ats_PaVaLa_Instance .= <<"ATS_PAVALA_5_X";
                        <SHORT-NAME>TmrBehvr_C</SHORT-NAME>
                        <CATEGORY>VALUE</CATEGORY>
                     </SW-CALPRM-PROTOTYPE>
ATS_PAVALA_5_X

	if(($classname eq "ATS_CfgDataSINT16TimerHeal_s")||($classname eq "ATS_CfgDataUINT16TimerHeal_s"))
	{
$ats_PaVaLa_Instance .= "<SW-CALPRM-PROTOTYPE ID=\"".$classname."_TmrHeal_C\">";
                if ($lang eq "en")
                {
                    $ats_PaVaLa_Instance .= "                        <LONG-NAME>Healing time for specific timer</LONG-NAME>\n";
                }
                elsif ($lang eq "de")
                {
                   $ats_PaVaLa_Instance .= "                        <LONG-NAME>t</LONG-NAME>\n";
                }
                elsif ($lang eq "fr")
                {
                    $ats_PaVaLa_Instance .= "                        <LONG-NAME></LONG-NAME>\n";
                }
                elsif ($lang eq "it")
                {
                    $ats_PaVaLa_Instance .= "                        <LONG-NAME></LONG-NAME>\n";
                }
$ats_PaVaLa_Instance .= <<"ATS_PAVALA_5_Y";
                        <SHORT-NAME>TmrHeal_C</SHORT-NAME>
                        <CATEGORY>VALUE</CATEGORY>
                     </SW-CALPRM-PROTOTYPE>
ATS_PAVALA_5_Y
	}

}

	return $ats_PaVaLa_Instance;
}

####################################################################################################
# Replace_Compu_Name
#
# Checks if an replacement is available for the given tester element
#
# Returns new computation name
####################################################################################################
sub Replace_Compu_Name
{
    my ($name)  =  $_[0];              # name of the element
    my ($PtElem)=  $_[1];              # Hash containing the element

    my $repl_name;

    # get the original computation
    my $new_compu   = $PtElem->{ATS_COMPU_METHOD};
    # get the name of the ATS element
    my $elem_name_s = $name;

    # check if an replacement for the name is available
    foreach $repl_name (@ats_std_process::hashAtsReplace)
    {
        my $tmp_elemname_s;

        if(!defined($repl_name->{ATS_ELEMENT_NAME}->{content}) || $repl_name->{ATS_ELEMENT_NAME}->{content} eq "")
        {
            conf_process::Exit("Element Name not existing" . $repl_name->{FileRef});
        }

        $tmp_elemname_s = $repl_name->{ATS_ELEMENT_NAME}->{content};

        #Remove whitespaces
        $tmp_elemname_s  =~ s/\s*(\w+)\s*/$1/g;
        #compare the element names
        if($elem_name_s eq $tmp_elemname_s)
        {
            if(defined($repl_name->{ATS_NEW_COMPU_METHOD}->{content}))
            {
                # match -> replace the compu method with the new one
                $new_compu = $repl_name->{ATS_NEW_COMPU_METHOD}->{content};
            }
            last;
        }
    }

    return $new_compu;
}

####################################################################################################
# Replace_Type
#
# Checks if an replacement is available for the given tester element
#
# Returns new parameter type
####################################################################################################
sub Replace_Type
{
    my ($name)    =  $_[0];              # name of the element
    my ($old_type)=  $_[1];              # old parameter type

    my $repl_name;

    # get the original computation
    my $new_type   = $old_type;
    # get the name of the ATS element
    my $elem_name_s = $name;

    # check if an replacement for the name is available
    foreach $repl_name (@ats_std_process::hashAtsReplace)
    {
        my $tmp_elemname_s;

        if(!defined($repl_name->{ATS_ELEMENT_NAME}->{content}) || $repl_name->{ATS_ELEMENT_NAME}->{content} eq "")
        {
            conf_process::Exit("Element Name not existing" . $repl_name->{FileRef});
        }

        $tmp_elemname_s = $repl_name->{ATS_ELEMENT_NAME}->{content};

        #Remove whitespaces
        $tmp_elemname_s  =~ s/\s*(\w+)\s*/$1/g;
        #compare the element names
        if($elem_name_s eq $tmp_elemname_s)
        {
            if(defined($repl_name->{ATS_NEW_APPL_TYPE}->{content}))
            {
                # match -> replace the compu method with the new one
                my $tmp_type = $repl_name->{ATS_NEW_APPL_TYPE}->{content};
                if($tmp_type ne "V" && $tmp_type ne "VT")
                {
                    conf_process::Exit("Only V or VT is allowed for ATS_NEW_APPL_TYPE " . $repl_name->{FileRef});
                }
                $new_type = $repl_name->{ATS_NEW_APPL_TYPE}->{content};
            }
            last;
        }
    }

    return $new_type;
}

####################################################################################################
# Replace_Limits
#
# Checks if an replacement is available for the given tester element
#
# Returns new parameter type
####################################################################################################
sub Replace_Limits
{
    my ($PtName)    =  $_[0];              # Pointer to the hash element

    my $elem_name_s = $PtName->{ATS_ELEMENT_NAME}->{content};
    my $repl_name;

    # check if an replacement for the name is available
    foreach $repl_name (@ats_std_process::hashAtsReplace)
    {
        my $tmp_elemname_s;

        if(!defined($repl_name->{ATS_ELEMENT_NAME}->{content}) || $repl_name->{ATS_ELEMENT_NAME}->{content} eq "")
        {
            conf_process::Exit("Element Name not existing" . $repl_name->{FileRef});
        }

        $tmp_elemname_s = $repl_name->{ATS_ELEMENT_NAME}->{content};

        #Remove whitespaces
        $tmp_elemname_s  =~ s/\s*(\w+)\s*/$1/g;
        #compare the element names
        if($elem_name_s eq $tmp_elemname_s)
        {
            if(exists ($PtName->{ATS_LOWER_LIMIT}->{V}))
            {
                if(exists ($repl_name->{ATS_LOWLIM_REPLACE}))
                {
                    $PtName->{ATS_LOWER_LIMIT}->{V}->{content} = $repl_name->{ATS_LOWLIM_REPLACE}->{content};
                }
            }
            if(exists ($PtName->{ATS_LOWER_LIMIT}->{VT}))
            {
                if(exists ($repl_name->{ATS_LOWLIM_REPLACE}))
                {
                    $PtName->{ATS_LOWER_LIMIT}->{VT}->{content} = $repl_name->{ATS_LOWLIM_REPLACE}->{content};
                }
            }

            if(exists ($PtName->{ATS_UPPER_LIMIT}->{V}))
            {
                if(exists ($repl_name->{ATS_UPPLIM_REPLACE}))
                {
                    $PtName->{ATS_UPPER_LIMIT}->{V}->{content} = $repl_name->{ATS_UPPLIM_REPLACE}->{content};
                }
            }
            if(exists ($PtName->{ATS_UPPER_LIMIT}->{VT}))
            {
                if(exists ($repl_name->{ATS_UPPLIM_REPLACE}))
                {
                    $PtName->{ATS_UPPER_LIMIT}->{VT}->{content} = $repl_name->{ATS_UPPLIM_REPLACE}->{content};
                }
            }
            last;
        }
    }
}


####################################################################################################
# GetDate
#   Returns the actual date and time, depending on parameter
# $_[0] Option parameter:
#         1: Return Date
#         2: Return Time
#         3: Return Date + Time
####################################################################################################
sub GetDate
{
  my $opt  =  $_[0];
  my @Date = localtime(time());

  my $TimeStamp;

  if(($opt & 1) eq 1)
  {
    $TimeStamp =
                  ($Date[5]+1900). "-".
                  TwoDigits($Date[4]+1). "-".
                  TwoDigits($Date[3]);
  }
  if((($opt >> 1) & 1) eq 1)
  {
    $TimeStamp .= " " .
                  TwoDigits($Date[2]). ":".
                  TwoDigits($Date[1]). ":".
                  TwoDigits($Date[0]);
  }

  return $TimeStamp;
}

####################################################################################################
# TwoDigits
#   Expands a date or time to two digits, if it's single digit.
# $_[0] Date or time
####################################################################################################
sub TwoDigits{ return "0" x (2 - length($_[0])) . $_[0]; }




####################################################################################################
# CleanArray
#   Cleans the elements of an array of leading and trailing spaces
# $_ Array
#   Returns the clean array
####################################################################################################
sub CleanArray
{
    my  @arATS  = @_;

    foreach my $element (@arATS)
    {
        CleanHash($element);
    }

    return @arATS;
}


####################################################################################################
# CleanElement
#   Cleans the elements of an array of leading and trailing spaces
# $_[0] Hash
#   Returns the clean array
####################################################################################################
sub CleanHash
{
    my $pt = shift;

    foreach my $key (keys %{$pt})
    {
        if($key eq 'DESC') {next;} # description element should not be cleaned

        if(ref $pt->{$key} eq 'HASH')
        {
            CleanHash($pt->{$key});
        }
        elsif(ref $pt->{$key} eq 'ARRAY')
        {
            CleanArray(@{$pt->{$key}});
        }
        else
        {
            $pt->{$key} =~ s/\s*(\w+)\s*/$1/g;
        }

    }
}

####################################################################################################
# MakTagsEql
#   Introduces new tags in base hash for timer calibrations when timer is enabled in freeze
#   configuration. Dummy meaningful values are substituted for now and will be replaced anyhow
# @_ Array
####################################################################################################
sub MakTagsEql
{
	my ($ptfreeze, $ptDest) = @_;
	$ptDest->{ATS_SPC_TMR}->{content} = "DISABLE";				#just for now; will be replaced as per Freeze Configuration
	$ptDest->{ATS_SPCTMR_HEALING}->{content} = "DISABLE";		#just for now; will be replaced as per Freeze Configuration
	$ptDest->{ATS_SPCTMR_TMRBEHVR}->{content} = 0; 	 			#just for now; will be replaced as per Freeze Configuration
	if(exists ($ptfreeze->{ATS_FREEZE_SPCTMR_THD_TIME}->{V}))
	{
		$ptDest->{ATS_SPCTMR_THD_TIME}->{V}->{content} = 30;	#just for now; will be replaced as per Freeze Configuration
	}
	if(exists ($ptfreeze->{ATS_FREEZE_SPCTMR_THD_TIME}->{VT}))
	{
		$ptDest->{ATS_SPCTMR_THD_TIME}->{VT}->{content} = 30;	#just for now; will be replaced as per Freeze Configuration
	}

	if(defined($ptfreeze->{ATS_FREEZE_SPCTMR_HEALING}->{content}))
	{
		if($ptfreeze->{ATS_FREEZE_SPCTMR_HEALING}->{content} eq "ENABLE")
		{
			if(exists($ptfreeze->{ATS_FREEZE_SPCTMR_HEALING_TIME}->{V}))
			{
				$ptDest->{ATS_SPCTMR_HEALING_TIME}->{V}->{content} = 0;	#just for now; will be replaced as per Freeze Configuration
			}
			if(exists($ptfreeze->{ATS_FREEZE_SPCTMR_HEALING_TIME}->{VT}))
			{
				$ptDest->{ATS_SPCTMR_HEALING_TIME}->{VT}->{content} = 0;	#just for now; will be replaced as per Freeze Configuration
			}
		}
	}
}

####################################################################################################
# CopyHash
#   Substitutes the elements that are changed by freeze configuration (ptFreeze) in base
#   configuration (ptDest)
# @_ Array
####################################################################################################
sub CopyHash
{
  my  ($ptFreeze, $ptDest, $DEBUG) = @_;
  my  $newKey;

  $DEBUG = 0 if(!defined($DEBUG));

  print STDOUT  ">> " . ref($ptDest) . "\n" if($DEBUG);



  #This is the acutal copy process - check if a content on the root exists on both elements
  #If yes, copy it...


  if(defined($ptDest->{content}) and defined($ptFreeze->{content}) and $ptFreeze->{content} ne "")
  {

    # clean freeze element
    $ptDest->{content} = $ptFreeze->{content};

    #set a marker, that the content was overwritten...
    $ptDest->{overwritten} = 1;
  }

  #Check if the root element contains a fileref and store this with the key word "FileRef_Freeze"
  #for reporting...
  if(defined($ptFreeze->{FileRef}))
  {
    $ptDest->{FileRef_Freeze} = $ptFreeze->{FileRef}
  }

  if(defined($ptFreeze->{Module}))
  {
    $ptDest->{Module_Freeze} = $ptFreeze->{Module}
  }

  if(ref($ptDest) eq "HASH")
  {

    #If the root is a hash, loop all keys in it...
    print STDOUT  "HASH\n" if($DEBUG);
    foreach my $key (sort keys%{$ptDest})
    {
      print STDOUT  "  $key\n" if($DEBUG);
      #Ignore some keys...
      if($key !~ /(ATS_ELEMENT_NAME)|(ATS_SENSOR_ELEMENT_NAME)|(FileRef)|(content)|(Module)|(overwritten)/)
      {
        #Build the New key, which ALWAYS shall be called like this:
        #ATS_FREEZE_<name of old key minus ATS>
        #But ignore V and VT for that!!
        $newKey = $key;

        if($newKey !~ /^(V)|(VT)$/)
        {
                 $newKey =~ s/^ATS_/ATS_FREEZE_/;
        }
        else
        {

            # base and freeze hashes must have the same elements V or VT
            if ($key eq "V")
            {
                if (defined($ptFreeze->{VT}))
                {
                    # base and freeze hashes must have the same elements
                    # delete hash element "V" in base hash
                    delete($ptDest->{V});
                    # create hash element "VT" in base hash
                    $ptDest->{VT}{content} = '';
                    # set key of base hash to VT
                    $key = "VT";
                    # set key of freeze hash to VT
                    $newKey = "VT";
                }
            }
            elsif ($key eq "VT")
            {
                if (defined($ptFreeze->{V}))
                {
                    # base and freeze hashes must have the same elements
                    # delete hash element "VT" in base hash
                    delete($ptDest->{VT});
                    # create hash element "V" in base hash
                    $ptDest->{V}{content} =  '';
                    # set key of base hash to V
                    $key = "V";
                    # set key of freeze hash to V
                    $newKey = "V";
                }
            }
            else
            {
                ;
            }
        }

        if(ref($ptDest->{$key}) eq "HASH")
        {
          #Reference is of type hash, simply call CopyHash itself
          print STDOUT  "Caling key: " . $key . "\n" if($DEBUG);
          CopyHash($ptFreeze->{$newKey}, $ptDest->{$key});
        }
        elsif(ref($ptDest->{$key}) eq "ARRAY")
        {
            print STDOUT "ARRAY call\n";
          #Reference is of type ARRAY, loop all sub elements and call CopyHash for each of them
          #Please note - this only works propery, if the content of each array element is a hash!!
          #(Which is always true in this environment...)
          for (my $i = 0; $i < scalar(@{$ptDest->{$key}}); $i++)
          {

            print STDOUT  "  Copying: " . Dumper($$ptDest{$key}[$i]) . "\n" if($DEBUG);
			CopyHash($$ptFreeze{$newKey}[$i], $$ptDest{$key}[$i], $DEBUG);
          }
        }
        else
        {
          #Should not happen - no idea, what usecase this might be...
        }
      }
    }
  }
  elsif(ref($ptDest) eq "ARRAY")
  {
    #Root is an array, loop all sub element. Each sub element needs to be a hash (see above)
    print STDOUT  "ARRAY\n" if($DEBUG);
    for (my $i = 0; $i < scalar(@{$ptDest}); $i++)
    {
      print STDOUT  "  Copying: " . Dumper(${@{$ptDest}}[$i]) . "\n" if($DEBUG);
      CopyHash(${@{$ptFreeze}}[$i], ${@{$ptDest}}[$i]);
    }
  }

}



####################################################################################################
# package sensor - encapsulates the sensor hash
# Simply bless a hash containing one sensor with "sensor":  <<bless $sensor, "sensor">> and you can
# access all values using the following functions:
# GetName
# GetDesc
# GetLimitTypeMask
# GetLowerLimit
# GetUpperLimit
# GetCallBack
# GetConvFactor
# GetConvOffset
# GetConvNorm
# GetCompuMethod
# IsCalibrateable
####################################################################################################
package sensor;
sub GetName{my ($self) = @_; return $self->{ATS_SENSOR_ELEMENT_NAME}{content};}
sub GetDesc{my ($self) = @_; return $self->{DESC}{content};}
sub GetLimitTypeMask{my ($self) = @_; return ats::GetV_VT_Content($self->{ATS_LIMIT_TYPE_MASK});}
sub GetLowerLimit{my ($self) = @_; return ats::GetV_VT_Content($self->{ATS_LOWER_LIMIT});}
sub GetUpperLimit{my ($self) = @_; return ats::GetV_VT_Content($self->{ATS_UPPER_LIMIT});}
sub GetCallBack{my ($self) = @_; return $self->{ATS_CALLBACK_FUNC}{content};}
sub GetConvFactor{my ($self) = @_; return ats::GetV_VT_Content($self->{ATS_CONV_FACTOR});}
sub GetConvOffset{my ($self) = @_; return ats::GetV_VT_Content($self->{ATS_CONV_OFFSET});}
sub GetConvNorm{my ($self) = @_; return ats::GetV_VT_Content($self->{ATS_CONV_NORM});}
sub GetCompuMethod{my ($self) = @_; return $self->{ATS_COMPU_METHOD}{content};}
sub GetFileRef{my ($self) = @_; return $self->{FileRef};}
sub IsCalibrateable
{
  my  ($self) = @_;
  return ats::IsCalibrateable($self);
}
sub GetKeys4Calibration
{
  my  ($self) = @_;
  return qw(ATS_UPPER_LIMIT ATS_LOWER_LIMIT ATS_LIMIT_TYPE_MASK ATS_CONV_FACTOR ATS_CONV_OFFSET ATS_CONV_NORM)
}

####################################################################################################
# package actuator - encapsulates the actuator hash
# Simply bless a hash containing one actuator with "actuator":  <<bless $actuator, "actuator">>
# and you can access all values using the following functions:
# GetName
# GetDesc
# GetClass
# IsActivated
# GetLimitTypeMask
# GetLowerLimit
# GetUpperLimit
# GetConvFactor
# GetConvOffset
# GetConvNorm
# GetConvLimit
# GetCallBack
# GetStandbyValue
# GetCompuMethod
# GetOnValue
# GetSignalName
# GetDataType
# GetSysConst
# GetFileRef
# IsCalibrateable
####################################################################################################
package actuator;
sub GetName{my ($self) = @_; return $self->{ATS_ELEMENT_NAME}{content};}
sub GetDesc{my ($self) = @_; return $self->{DESC}{content};}
sub GetClass{my ($self) = @_; return $self->{ATS_CLASS}{content};}
sub IsActivated{my ($self) = @_; return ats::GetV_VT_Content($self->{ATS_TEST_DEACTIVATED});}
sub GetLimitTypeMask{my ($self) = @_; return ats::GetV_VT_Content($self->{ATS_LIMIT_TYPE_MASK});}
sub GetLowerLimit{my ($self) = @_; return ats::GetV_VT_Content($self->{ATS_LOWER_LIMIT});}
sub GetUpperLimit{my ($self) = @_; return ats::GetV_VT_Content($self->{ATS_UPPER_LIMIT});}
sub GetConvFactor{my ($self) = @_; return ats::GetV_VT_Content($self->{ATS_CONV_FACTOR});}
sub GetConvOffset{my ($self) = @_; return ats::GetV_VT_Content($self->{ATS_CONV_OFFSET});}
sub GetConvNorm{my ($self) = @_; return ats::GetV_VT_Content($self->{ATS_CONV_NORM});}
sub GetConvLimit{my ($self) = @_; return ats::GetV_VT_Content($self->{ATS_CONV_LIMIT});}
sub GetCallBack{my ($self) = @_; return $self->{ATS_CALLBACK_FUNC}{content};}
sub GetStandbyValue{my ($self) = @_; return ats::GetV_VT_Content($self->{ATS_STANDBY_DEFAULT_VALUE});}
sub GetCompuMethod{my ($self) = @_; return $self->{ATS_COMPU_METHOD}{content};}

sub GetOnValue
{
  my ($self) = @_;
  if($self->GetClass() eq "analogue")
  {
    return [];
  }
  else
  {
    my  @list = ();
    foreach my $onValue (@{$self->{ATS_DIGITAL_ACTUATOR}{ATS_ON_VALUES}{ATS_ON_VALUE}})
    {
      push @list, $onValue->{content};
    }
    return @list;
  }
}
sub GetOffValue
{
  my ($self) = @_;
  if($self->GetClass() eq "analogue")
  {
    return "";
  }
  else
  {
    if(defined($self->{ATS_DIGITAL_ACTUATOR}{ATS_OFF_VALUE}{content}))
    {
      return $self->{ATS_DIGITAL_ACTUATOR}{ATS_OFF_VALUE}{content};
    }
    else
    {
      return "";
    }
  }
}


sub GetSignalName{my ($self) = @_; return $self->{ATS_POS_SIGNUM}{content};}
sub GetDataType{my ($self) = @_; return $self->{ATS_DATA_TYPE}{content};}
sub GetSysConst{my ($self) = @_; return $self->{ATS_SYS_CONST_GEN}{content};}
sub GetFileRef{my ($self) = @_; return $self->{FileRef};}
sub IsCalibrateable
{
  my  ($self) = @_;
  return ats::IsCalibrateable($self);
}
# possible TAG of actuator that could contain "V" or "VT"
sub GetKeys4Calibration
{
  my  ($self) = @_;
  return qw(ATS_UPPER_LIMIT ATS_LOWER_LIMIT ATS_LIMIT_TYPE_MASK ATS_CONV_FACTOR ATS_CONV_OFFSET ATS_CONV_NORM ATS_CONV_LIMIT ATS_STANDBY_DEFAULT_VALUE ATS_TEST_DEACTIVATED )
}



####################################################################################################
# package sensor - encapsulates the sensor hash
# Simply bless a hash containing one freezesensor with "freezesensor":
# <<bless $sensor, "freezesensor">> and you can access all values using the following functions:
# GetName
# GetDesc
# GetLimitTypeMask
# GetLowerLimit
# GetUpperLimit
# GetCallBack
# GetConvFactor
# GetConvOffset
# GetConvNorm
# GetCompuMethod
# IsCalibrateable
####################################################################################################
package freezesensor;
sub GetName{my ($self) = @_; return $self->{ATS_FREEZE_SENSOR_ELEMENT_NAME}{content};}
sub GetDesc{my ($self) = @_; return $self->{DESC}{content};}
sub GetLimitTypeMask{my ($self) = @_; return ats::GetV_VT_Content($self->{ATS_FREEZE_LIMIT_TYPE_MASK});}
sub GetLowerLimit{my ($self) = @_; return ats::GetV_VT_Content($self->{ATS_FREEZE_LOWER_LIMIT});}
sub GetUpperLimit{my ($self) = @_; return ats::GetV_VT_Content($self->{ATS_FREEZE_UPPER_LIMIT});}
sub GetCallBack{my ($self) = @_; return $self->{ATS_FREEZE_CALLBACK_FUNC}{content};}
sub GetConvFactor{my ($self) = @_; return ats::GetV_VT_Content($self->{ATS_FREEZE_CONV_FACTOR});}
sub GetConvOffset{my ($self) = @_; return ats::GetV_VT_Content($self->{ATS_FREEZE_CONV_OFFSET});}
sub GetConvNorm{my ($self) = @_; return ats::GetV_VT_Content($self->{ATS_FREEZE_CONV_NORM});}
sub GetCompuMethod{my ($self) = @_; return $self->{ATS_FREEZE_COMPU_METHOD}{content};}
sub GetFileRef{my ($self) = @_; return $self->{FileRef};}
sub IsCalibrateable
{
  my  ($self) = @_;
  return ats::IsCalibrateable($self);
}
sub GetKeys4Calibration
{
  my  ($self) = @_;
  return qw(ATS_FREEZE_LIMIT_TYPE_MASK ATS_FREEZE_LOWER_LIMIT ATS_FREEZE_UPPER_LIMIT ATS_FREEZE_CONV_FACTOR ATS_FREEZE_CONV_OFFSET ATS_FREEZE_CONV_NORM )
}

####################################################################################################
# package actuator - encapsulates the actuator hash
# Simply bless a hash containing one freezeactuator with "freezeactuator":
# <<bless $actuator, "actuator">> and you can access all values using the following functions:
# GetName
# GetDesc
# GetClass
# IsActivated
# GetLimitTypeMask
# GetLowerLimit
# GetUpperLimit
# GetConvFactor
# GetConvOffset
# GetConvNorm
# GetConvLimit
# GetCallBack
# GetStandbyValue
# GetCompuMethod
# GetOnValue
# GetSignalName
# GetDataType
# GetSysConst
# GetFileRef
# IsCalibrateable
####################################################################################################
package freezeactuator;
sub GetName{my ($self) = @_; return $self->{ATS_FREEZE_ELEMENT_NAME}{content};}
sub GetDesc{my ($self) = @_; return $self->{DESC}{content};}
sub GetClass{my ($self) = @_; return $self->{ATS_FREEZE_CLASS}{content};}
sub IsActivated{my ($self) = @_; return ats::GetV_VT_Content($self->{ATS_FREEZE_TEST_DEACTIVATED});}
sub GetLimitTypeMask{my ($self) = @_; return ats::GetV_VT_Content($self->{ATS_FREEZE_LIMIT_TYPE_MASK});}
sub GetLowerLimit{my ($self) = @_; return ats::GetV_VT_Content($self->{ATS_FREEZE_LOWER_LIMIT});}
sub GetUpperLimit{my ($self) = @_; return ats::GetV_VT_Content($self->{ATS_FREEZE_UPPER_LIMIT});}
sub GetConvFactor{my ($self) = @_; return ats::GetV_VT_Content($self->{ATS_FREEZE_CONV_FACTOR});}
sub GetConvOffset{my ($self) = @_; return ats::GetV_VT_Content($self->{ATS_FREEZE_CONV_OFFSET});}
sub GetConvNorm{my ($self) = @_; return ats::GetV_VT_Content($self->{ATS_FREEZE_CONV_NORM});}
sub GetConvLimit{my ($self) = @_; return ats::GetV_VT_Content($self->{ATS_FREEZE_CONV_LIMIT});}
sub GetCallBack{my ($self) = @_; return $self->{ATS_CALLBACK_FUNC}{content};}
sub GetStandbyValue{my ($self) = @_; return ats::GetV_VT_Content($self->{ATS_FREEZE_STANDBY_DEFAULT_VALUE});}
sub GetCompuMethod{my ($self) = @_; return $self->{ATS_COMPU_METHOD}{content};}

sub GetOnValue
{
  my ($self) = @_;
  if($self->GetClass() eq "analogue")
  {
    return [];
  }
  else
  {
    my  @list = ();
    foreach my $onValue (@{$self->{ATS_DIGITAL_ACTUATOR}{ATS_ON_VALUES}{ATS_ON_VALUE}})
    {
      push @list, $onValue->{content};
    }
    return @list;
  }
}
sub GetOffValue
{
  my ($self) = @_;
  if($self->GetClass() eq "analogue")
  {
    return "";
  }
  else
  {
    if(defined($self->{ATS_DIGITAL_ACTUATOR}{ATS_OFF_VALUE}{content}))
    {
      return $self->{ATS_DIGITAL_ACTUATOR}{ATS_OFF_VALUE}{content};
    }
    else
    {
      return "";
    }
  }
}


sub GetSignalName{my ($self) = @_; return $self->{ATS_POS_SIGNUM}{content};}
sub GetDataType{my ($self) = @_; return $self->{ATS_DATA_TYPE}{content};}
sub GetSysConst{my ($self) = @_; return $self->{ATS_SYS_CONST_GEN}{content};}
sub GetFileRef{my ($self) = @_; return $self->{FileRef};}
sub IsCalibrateable
{
  my  ($self) = @_;
  return ats::IsCalibrateable($self);
}
# possible TAG of actuator that could contain "V" or "VT"
sub GetKeys4Calibration
{
  my  ($self) = @_;
  return qw(ATS_FREEZE_UPPER_LIMIT ATS_FREEZE_LOWER_LIMIT ATS_FREEZE_LIMIT_TYPE_MASK ATS_FREEZE_CONV_FACTOR ATS_FREEZE_CONV_OFFSET ATS_FREEZE_CONV_NORM ATS_FREEZE_CONV_LIMIT ATS_FREEZE_STANDBY_DEFAULT_VALUE ATS_FREEZE_TEST_DEACTIVATED )
}



package ats;
####################################################################################################
# GetV_VT_Content
# Returns the content of one value, irrespective if the content is within "V" or "VT"
# $_[0] Pointer to the value that shall be returned
# Example:
# my  $hash = {
#               ATS_LOWERLIMIT => {V => {content => 42}}
#             }
# Call:
# my $value = GetV_VT_Content($hash->{ATS_LOWERLIMIT});
#
# Returns the content of one value, irrespective if the content is within "V" or "VT"
####################################################################################################
sub GetV_VT_Content
{
  my  ($node) = @_;
  if(defined($node->{V}{content}))
  {
    return $node->{V}{content};
  }
  elsif(defined($node->{VT}{content}))
  {
    return $node->{VT}{content}
  }
  else
  {
    return "";
  }
}

####################################################################################################
# IsCalibrateable
#   Returns whether an actuator or sensor is calibrateable
# $_[0] Pointer to actuator or sensor object
#
# By using <VT>VALUE</VT> a calibration label will be generated via a PaVaSt-File and the value
#    "VALUE" will be generated into the PaVaSt as "SW Phys Value".
# By using <V>VALUE</V> the values "VALUE" will be generated into the ats_auto_conf.h File.
####################################################################################################
sub IsCalibrateable
{
  my  ($self, $type) = @_;
  my  $V = 0;
  my  $VT = 0;
  my  @keys = $self->GetKeys4Calibration();

    foreach my $key (@keys)
    {

        if(defined($self->{$key}{VT}))
        {
          # key contains "V"
          $VT++;
        }
        elsif(defined($self->{$key}{V}))
        {
          # key contains "VT"
          $V++;
        }
        else
        {
          # key don't contain "V" and "VT"
            ;
        }

    }


    if(($V > 0) and ($VT > 0))
    {
        # V and VT mixed
        return 2;
    }
    elsif ($V == 0)
    {
        # calibrateable
        return 1;
    }
    else
    {
        # not calebrateable
        return 0;
    }

}




#---------------------------------------------------------------------------------------------------
# anonymous function
#---------------------------------------------------------------------------------------------------
{
  1;
}
