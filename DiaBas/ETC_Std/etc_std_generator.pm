##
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
# etc_generator - Creates all definitions for ETC configuration
#
####################################################################################################
#
package etc_generator;

#- pragmas and packages
use strict;
#use Data::Dumper;

####################################################################################################
# Global variables
####################################################################################################
my  $SelfStoreDir;
my  $VERSION      = "ETC 1.10.0";

# The array stores the configuration information of communication broken test
# The content of this array is same as Etc_TstComBrkn_a
my  @tempComBrkn_a = ();

sub new
{
    my $class = shift;
    
    my $self = {
    	'path' => shift
    };
        
    return bless $self, $class; 
}

####################################################################################################
# CreateFileContent
#     Creates the content of the _autoconf.* files from the configuration hash
# $_[0] Pointer to configuration hash
# $_[1] Pointer to report hash with content key for _autoconf.c and _autoconf.h
####################################################################################################
sub CreateFileContent
{
    my $PtHash     = shift;
    my $PtReport   = shift;
    my $DblDecl_ph = shift;
    my $aref_fr    = shift;
	#Collecting the conf hash to a temp for the sake of MCOP_CALL_TREE switch
	my $PtConfHash_temp = shift;
  
  my  $constData;
  my  $testData;
  my  $defineData;
  my  $extdecl;
  my  $testIDconsts;
  my  $testIDextdecl;
  my  $testDefineAbortReasonsID;
  my  $testDefineID;
  my  $lockingmatrix;
  my  $commBrokentest; 

  #Create all constant data that is needed
  $constData  = SetConsts($PtHash, $PtReport);

  #Create test data table
  $testData = GetTestData($PtHash);
  $PtReport->{cfile} =~ s/<\/ETC_DATA_TABLES\/>/$testData/;

  #Create external declarations of all component functions
  $extdecl  = GetExtDeclPriv($PtHash);
  $PtReport->{hprivfile} =~ s/<\/ETC_FCT_EXTDECL\/>/$extdecl/;

  #Create list of all test IDs
  ($testIDconsts, $testIDextdecl, $testDefineID) = GetTestIDs($PtHash);

  #replace placeholder in autoconf.c  with list of test IDs
  $PtReport->{cfile}     =~ s/<\/ETC_TESTID_LIST\/>/$testIDconsts/;

  #Replace placeholder for external declarations of test IDs
  $PtReport->{hfile}     =~ s/<\/ETC_TESTIDDECL_LIST\/>/$testIDextdecl/;

  #replace placeholder for interface list of test IDs
  $PtReport->{hfile}     =~ s/<\/ETC_TESTIDINTERFACE_LIST\/>/$testDefineID/;

  #Create list of all abort reason IDs
  ($testDefineAbortReasonsID) = GetAbortReasonIDs($PtHash);
  #replace placeholder for interface list of abort reason IDs
  $PtReport->{hfile}     =~ s/<\/ETC_ABORTREASONS_LIST\/>/$testDefineAbortReasonsID/;

  #Create a list of all external declarations c
  #environmental check
  $extdecl  = GetExtDeclMessages($PtHash);
  $PtReport->{hprivfile}  =~  s/<\/ETC_MESSAGE_EXTDECL\/>/$extdecl/;

  #create the broken communication test array
  $commBrokentest = GetBrokenCommTests($PtHash);
  $PtReport->{cfile}  =~  s/<\/TST_STOP_BRKNCOMM\/>/$commBrokentest/;
	

  #Create the locking matrix
  $lockingmatrix  = GetLockingMatrix($PtHash);
  $PtReport->{cfile}  =~  s/<\/LOCKING_MATRIX\/>/$lockingmatrix/;

  #Create report file
  $PtReport->{report} = CreateReport($PtHash, $DblDecl_ph, $aref_fr);


  #Create PaVaSt and PaCoIn
  CreateMSR($PtHash, $PtReport,$PtConfHash_temp);

  #Create export file
  $PtReport->{export} = CreateExport($PtHash);
}


####################################################################################################
# addExportToComDia
# Creates complete ComDia href, including export and freeze structures
# $_[0] self, using ObjectOriented approach
# $_[1] Pointer to export href, element CFGEXP_ETCTEST of etc_std_export.dtd
# $_[2] Reference to array ot freeze elements (or undef)
# Returns ComDia href
####################################################################################################
sub getComDiaHref
{
	my $self = shift;
	my $exp = shift;
	my $aref_fr = shift;
	
	my $o = {};
	$o->{COMDIA_ETC_ELEMENTS} = [];
	
	foreach my $e (@{$exp->{CFGEXP_ETCTEST}}) 
	{
        my $c = {};
        
        $c->{COMDIA_ETC_NAME}->{content} = $e->{CFGEXP_ETCTEST_NAME};
        $c->{COMDIA_ETC_EXPORT}->{content} = $e;
        
        my $href = $self->getFreezeSdCaption($aref_fr, $e->{CFGEXP_ETCTEST_NAME});
        if(defined $href)
        {
            $c->{COMDIA_ETC_FREEZE}->{content} = $href;  
        }
	   
        push @{$o->{COMDIA_ETC_ELEMENTS}}, $c;  
	}
	
	return $o;
}

####################################################################################################
# getFreezeSdNum
#   get number of freeze sd groups
# $_[0] aref to freeze array
# $_[1] Freeze element name
# Returns
#  number
####################################################################################################
sub getFreezeSdNum
{
    my $aref = shift;
    my $name = shift;
    
    my $num = 0;
    
    if(defined $aref)
    {       
        my $fr = getFreezeByName(undef, $aref, $name);
        if(defined $fr and exists $fr->{ETC_FREEZE_SDS})
        {
            return scalar @{$fr->{ETC_FREEZE_SDS}->{ETC_FREEZE_SD}};
        }
    
    }

    
    return 0;
}

####################################################################################################
# getFreezeSdCaption
#   Get data from freeze hash using freeze element name
# $_[0] aref to freeze array
# $_[1] Freeze element name
# Returns
#  Ref to hash with value-caption pair
####################################################################################################
sub getFreezeSdCaption
{
	my $self = shift;
    my $aref = shift;
    my $name = shift;
    
    my $hash = {};
    
    if(defined $aref)
    {
        my $fr = $self->getFreezeByName($aref, $name);
        if(defined $fr and exists $fr->{ETC_FREEZE_SDS})
        {
            foreach my $sd (@{$fr->{ETC_FREEZE_SDS}->{ETC_FREEZE_SD}})
            {
                my $key = $sd->{ETC_FREEZE_SD_CAPTION}->{content};
                my $value = $sd->{ETC_FREEZE_SD_VALUE}->{content};
                $hash->{$key} = $value;
            }
            
            return $hash;
        }
    }
    
    return undef;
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
	my $self = shift;
    my $aref = shift;
    my $name = shift;
    
    my $num = 0;
    
    foreach my $fr (@{$aref})
    {
        my $fr_name = $fr->{ETC_FREEZE_ELEMENT_NAME}->{content};
        if($fr_name eq $name)
        {
            return $fr;
        }
    }
    
    return undef;
}

####################################################################################################
# GetLockingMatrix
# Creates the locking matrix
# $_[0] Pointer to CTRL hash
# Returns the locking matrix as string
####################################################################################################
sub GetLockingMatrix
{
  my  ($PtCtrl) = @_;
  my  $retString  = "";
  my  $loop;
  my  $loop1;
  my  $loop2;
  my  $maxID;
  my  $lockList;
  my  $lockString = "";
  my  $Cncl       = 0;

  my  @header = ( "Bitfield",         #Bitfield that carries the locking matrix
                );
  my  @data;
  my  $temp;

  $retString  = MakeComment("Locking matrix for storing locking information of tests", 1,100);

  $maxID = $PtCtrl->GetMaxID();
  for ($loop = 1; $loop <= $maxID; $loop++)
  {
    $lockList = $PtCtrl->GetLocksForTest($loop);
    if($lockList == {})
    {
   	   if($tempComBrkn_a[$loop] == 0)
   	   {
		  for($loop2 = 1; $loop2 <= $maxID; $loop2++)
		  {
		    if((($tempComBrkn_a[$loop] == $tempComBrkn_a[$loop2]) && $tempComBrkn_a[$loop]== 0))
			{
			  $lockString .= "1";
			}
			else
			{
			  
			  $lockString .= "0";
			  			
			}
		  
		  }
   	   
   	   }
   	   else
   	   {
   	   	 #Empty locklist - no locking for this test...
		 $lockString .=  "0" x ($loop -1) . "1" . "0" x ($maxID - $loop -1);
   	   
   	   }		 
	   	
     
    }
    else
    {
      for ($loop1 = 1; $loop1 <= $maxID; $loop1++)
      {
        if(($loop1 == $loop) || (($tempComBrkn_a[$loop] == $tempComBrkn_a[$loop1]) && $tempComBrkn_a[$loop]== 0))
        {
		  
          $lockString .= "1";
        }
        elsif(exists($lockList->{$loop1}))
        {
		  
          $lockString .= "1";
        }
        else
        {
          $lockString .= "0";
        }
      }
	  

    }
  }
  $loop = 0;
  while (!$Cncl)
  {
    if(length($lockString) <= 32)
    {
      $lockString .= "0" x (32 - length($lockString));
      push @data, Bin2Hex($lockString);
      $lockString = "";
      $Cncl = 1;
    }
    else
    {
      $temp = substr($lockString,0,32);
      push @data, Bin2Hex($temp);
      $lockString = substr($lockString, 32, (length($lockString) - 32));
    }
  }

  $retString .= etc_constants->TST_LOCKINGMATRIX . "[] =\n\{\n";
  foreach $loop (@data)
  {
    $retString .= "    " . $loop . "UL,\n";
  }
  $retString =~ s/,\n$/\n/;
  $retString .= "\};\n";

  return $retString;
}

####################################################################################################
# Bin2Hex
# Returns a binary value in it's decimal representation
# $_[0] Binary value
# Returns a binary value in it's decimal representation
####################################################################################################
sub Bin2Hex
{
  return "0x" . unpack("H8", pack("B32", substr("0" x 32 . $_[0], -32)));
}


####################################################################################################
# CreateExport
#   Returns a string containing export information
# $_[0] Pointer to CTRL hash
#   Returns a string containing export information
####################################################################################################
sub CreateExport
{
  my  $PtHash = shift;
  my  $test;                #Loop variable
  my  $retStr   = "";       #Return string
  my  $testStr  = "";       #String variable for one test
  my  $param;               #Loop variable
  my  $signal;              #Loop variable
  my  $retVal;              #Loop variable
  my  $abortvalue;          #Loop variable
  my  $abortbit;            #Loop variable
  my  $abortreasonvalue;
  my  $abortreasonbit = "";
  my  $parameters;
  my  $signals;
  my  $retvals;
  my  $testname;
  my  $testid;
  my  $testdesc;
  my  $name;

  require $SelfStoreDir . "etc_std_constants.pm";

  #Init return string
  $retStr  =<<EOT;
<?xml version="1.0" encoding="ISO-8859-1" standalone="no"?>
<!DOCTYPE CONF PUBLIC "-//Robert Bosch GmbH//DTD CONF V 1.0//EN"
"medc17_auto_export.dtd">
<CONF>
  <CFGEXP>
    <CFGEXP_ETC>
      <CFGEXP_ETCTEST_TIMELIMIT>Etc_MaxReqTO_C</CFGEXP_ETCTEST_TIMELIMIT>
      <!--TEST-->
    </CFGEXP_ETC>
  </CFGEXP>
</CONF>
EOT


  foreach $test (@{$PtHash->GetTestList()})
  {
    $abortreasonbit = "";
    $testname = etc_std_process::Clean($test->GetName);
    $testid = etc_std_process::Clean($test->GetID);
    $testdesc = etc_std_process::Clean($test->GetDesc);
    #Build string for one test
    $testStr=<<EOTest;
      <CFGEXP_ETCTEST>
        <CFGEXP_ETCTEST_NAME>$testname</CFGEXP_ETCTEST_NAME>
        <CFGEXP_ETCTEST_ID>$testid</CFGEXP_ETCTEST_ID>
        <CFGEXP_ETCTEST_DESC>$testdesc</CFGEXP_ETCTEST_DESC>
        <CFGEXP_ETCTEST_STD>
          <CFGEXP_ETCTEST_PARAMETERS>
            <!--PARAMETERS-->
          </CFGEXP_ETCTEST_PARAMETERS>
          <CFGEXP_ETCTEST_USED_SIGNALS>
          <CFGEXP_ETCTEST_USED_SIGNALS_REFS>
            <!--SIGNALS-->
          </CFGEXP_ETCTEST_USED_SIGNALS_REFS>
          </CFGEXP_ETCTEST_USED_SIGNALS>
          <CFGEXP_ETCTEST_RETVALS>
            <!--RETVALS-->
          </CFGEXP_ETCTEST_RETVALS>
      <CFGEXP_ETCTEST_ABORTREASONS>
        <CFGEXP_ETCTEST_ABORTREASONS_VALUE>
          <!-- Default value coded abort reasons provided by ETC-->
          <!--ABORTREASONSVALUE-->
      </CFGEXP_ETCTEST_ABORTREASONS_VALUE>
      <CFGEXP_ETCTEST_ABORTREASONS_BITCODED>
              <!--ABORTREASONSBIT-->
      </CFGEXP_ETCTEST_ABORTREASONS_BITCODED>
      </CFGEXP_ETCTEST_ABORTREASONS>
        </CFGEXP_ETCTEST_STD>
      </CFGEXP_ETCTEST>
EOTest

      $abortreasonvalue = "";
      #Create a list of all default value coded abort reasons
      #No ABORT_OFFSET is added right here!!!!
      foreach my $reason (@{$PtHash->Abort_GetDefaultValueReasons()})
      {
        $abortreasonvalue  .=
          "  <CFGEXP_ETCTEST_ABORTREASON_VALUE>\n".
          "   <CFGEXP_ETCTEST_ABORTREASON_VALUE_NAME>" .
            etc_std_process::Clean($reason->{SHORTNAME}) .
          "</CFGEXP_ETCTEST_ABORTREASON_VALUE_NAME>\n".
          "   <CFGEXP_ETCTEST_ABORTREASON_VALUE_VALUE>" .
            etc_std_process::Clean($reason->{VALUE}) .
          "</CFGEXP_ETCTEST_ABORTREASON_VALUE_VALUE>\n".
          "   <CFGEXP_ETCTEST_ABORTREASON_VALUE_DESC>" .
            etc_std_process::Clean($reason->{LONGNAME}) .
          "</CFGEXP_ETCTEST_ABORTREASON_VALUE_DESC>\n".
          "  </CFGEXP_ETCTEST_ABORTREASON_VALUE>\n";
      }

      $abortreasonvalue  .= "<!-- User configured valud coded abort reasons -->\n";
      #Create an entry for each abort reason by value
      #ABORT_OFFSET is added here, as the internal count start at "0" - which is where the default
      #reasons start, also
      foreach $name(@{$test->GetListOfValueAbortReasons()})
      {
        $abortvalue= $PtHash->Abort_GetReasonValueByName($name);
        $abortreasonvalue  .=
          "  <CFGEXP_ETCTEST_ABORTREASON_VALUE>\n".
          "   <CFGEXP_ETCTEST_ABORTREASON_VALUE_NAME>" .
            etc_std_process::Clean($abortvalue->{SHORTNAME}) .
          "</CFGEXP_ETCTEST_ABORTREASON_VALUE_NAME>\n".
          "   <CFGEXP_ETCTEST_ABORTREASON_VALUE_VALUE>" .
            (etc_std_process::Clean($abortvalue->{VALUE}) + etc_constants->ABORT_OFFSET) .
          "</CFGEXP_ETCTEST_ABORTREASON_VALUE_VALUE>\n".
          "   <CFGEXP_ETCTEST_ABORTREASON_VALUE_DESC>" .
            etc_std_process::Clean($abortvalue->{LONGNAME}) .
          "</CFGEXP_ETCTEST_ABORTREASON_VALUE_DESC>\n".
          "  </CFGEXP_ETCTEST_ABORTREASON_VALUE>\n";
      }

    #Create the list of bit coded abort reasons
    foreach my $loop1 (@{$PtHash->Abort_GetAllReasonsBitByTest($test->GetName())})
    {
      ReconvertPredefinedEntities(\$loop1->{DESC});
      $abortreasonbit  .=
      "  <CFGEXP_ETCTEST_ABORTREASON_BITCODED>\n".
      "   <CFGEXP_ETCTEST_ABORTREASON_BITCODED_BITPOS>" .
        etc_std_process::Clean($loop1->{BITPOS}) .
      "</CFGEXP_ETCTEST_ABORTREASON_BITCODED_BITPOS>\n".
      "   <CFGEXP_ETCTEST_ABORTREASON_BITCODED_DESC>" .
        etc_std_process::Clean($loop1->{DESC}) .
      "</CFGEXP_ETCTEST_ABORTREASON_BITCODED_DESC>\n".
      "  </CFGEXP_ETCTEST_ABORTREASON_BITCODED>\n";
    }

    my $tempStr;

    $parameters = "";
    #Create an entry for each parameter
     foreach my $paramname (@{$test->GetAllParams})
     {
        $param = $test->GetParamByName($paramname);
        if($param->{TYPE} eq "MESSAGE")
        {
            $tempStr =  "              <CFGEXP_ETCTEST_PARAMETER_MESSAGE>" .
                        etc_std_process::Clean($param->{ASSIGNED}) .
                        "</CFGEXP_ETCTEST_PARAMETER_MESSAGE>\n";
        }
        else
        {
            $tempStr =  "              <CFGEXP_ETCTEST_PARAMETER_LABEL>" .
                        etc_std_process::Clean($param->{ASSIGNED}) .
                        "</CFGEXP_ETCTEST_PARAMETER_LABEL>\n";
        }

       $parameters  .=
       "            <CFGEXP_ETCTEST_PARAMETER>\n".
       "              <CFGEXP_ETCTEST_PARAMETER_NAME>" .
                        etc_std_process::Clean($param->{NAME}) . "</CFGEXP_ETCTEST_PARAMETER_NAME>\n".
       "              <CFGEXP_ETCTEST_PARAMETER_ID>" .
                        etc_std_process::Clean($param->{INDEX}) . "</CFGEXP_ETCTEST_PARAMETER_ID>\n".
       $tempStr .
       "              <CFGEXP_ETCTEST_PARAMETER_LIMITS>\n" .
       "                 <CFGEXP_ETCTEST_LIMIT_LOW>" .
                                etc_std_process::Clean($param->{LIMITS}->{LOWER}) . "</CFGEXP_ETCTEST_LIMIT_LOW>\n".
       "                 <CFGEXP_ETCTEST_LIMIT_HIGH>" .
                                etc_std_process::Clean($param->{LIMITS}->{UPPER}) . "</CFGEXP_ETCTEST_LIMIT_HIGH>\n".
       "              </CFGEXP_ETCTEST_PARAMETER_LIMITS>\n".
       "              <CFGEXP_ETCTEST_PARAMETER_REQUIRED>" .
                        etc_std_process::Clean($param->{REQUIRED}) . "</CFGEXP_ETCTEST_PARAMETER_REQUIRED>\n".
       "            </CFGEXP_ETCTEST_PARAMETER>\n";
     }


    $signals = "";
    foreach $signal (@{$test->GetAllSignals})
    {
      $signals  .= "<CFGEXP_ETCTEST_USED_SIGNALS_REF>$signal->{REF}</CFGEXP_ETCTEST_USED_SIGNALS_REF>\n            ";
    }


    $retvals = "";
    foreach $retVal (@{$test->GetAllRetVals})
    {
      $retvals .=
      "            <CFGEXP_ETCTEST_RETVAL>\n".
      "              <CFGEXP_ETCTEST_RETVAL_DESC>" .
                        etc_std_process::Clean($retVal->{DESC}) . "</CFGEXP_ETCTEST_RETVAL_DESC>\n".
      "              <CFGEXP_ETCTEST_RETVAL_ID>" .
                        etc_std_process::Clean($retVal->{INDEX}) . "</CFGEXP_ETCTEST_RETVAL_ID>\n".
      "              <CFGEXP_ETCTEST_RETVAL_MESSAGENAME>" .
                        etc_std_process::Clean($retVal->{MESSAGE}) . "</CFGEXP_ETCTEST_RETVAL_MESSAGENAME>\n".
      "              <CFGEXP_ETCTEST_RETVAL_LOOP_NUM>" .
                        etc_std_process::Clean($retVal->{RUN}) . "</CFGEXP_ETCTEST_RETVAL_LOOP_NUM>\n".
      "              <CFGEXP_ETCTEST_RETVAL_LIMITS>\n" .
      "                 <CFGEXP_ETCTEST_LIMIT_LOW>" .
                            etc_std_process::Clean($retVal->{LIMITS}->{LOWER}) . "</CFGEXP_ETCTEST_LIMIT_LOW>\n".
      "                 <CFGEXP_ETCTEST_LIMIT_HIGH>" .
                            etc_std_process::Clean($retVal->{LIMITS}->{UPPER}) . "</CFGEXP_ETCTEST_LIMIT_HIGH>\n".
      "              </CFGEXP_ETCTEST_RETVAL_LIMITS>\n".
      "            </CFGEXP_ETCTEST_RETVAL>\n";
    }

    #Add the parameters, signals and retvals to the test
    $testStr =~ s/<!--PARAMETERS-->/$parameters/;
    $testStr =~ s/<!--SIGNALS-->/$signals/;
    $testStr =~ s/<!--RETVALS-->/$retvals/;
    $testStr =~ s/<!--ABORTREASONSVALUE-->/$abortreasonvalue/;
    $testStr =~ s/<!--ABORTREASONSBIT-->/$abortreasonbit/;


    #Add this test to the list
    $retStr =~ s/<!--TEST-->/$testStr<!--TEST-->/;
  }
  #Remove the last remaining comment
  $retStr =~ s/<!--TEST-->//;

  return $retStr;
}

####################################################################################################
# CreateExportHref
# Returns a hashref containing export information. 
# Highest element is CFGEXP_ETCTEST of etc_std_export.dtd
# $_[0] self, using ObjectOriented approach
# $_[1] Pointer to CTRL hash
####################################################################################################
sub CreateExportHref
{
	my $self = shift;
    my  $PtHash = shift;
  
    require $self->{path} . 'etc_std_constants.pm';
      
    my $o = [];
  
    foreach my $test (@{$PtHash->GetTestList()})
    { 	        
	    my $e = {};
	    $e->{CFGEXP_ETCTEST_NAME}  = etc_std_process::Clean($test->GetName);
	    $e->{CFGEXP_ETCTEST_ID}    = etc_std_process::Clean($test->GetID);
	    $e->{CFGEXP_ETCTEST_DESC}  = etc_std_process::Clean($test->GetDesc);
	    my $aref_params    = $e->{CFGEXP_ETCTEST_STD}->{CFGEXP_ETCTEST_PARAMETERS}->{CFGEXP_ETCTEST_PARAMETER} = [];
	    my $aref_sigs      = $e->{CFGEXP_ETCTEST_STD}->{CFGEXP_ETCTEST_USED_SIGNALS}->{CFGEXP_ETCTEST_USED_SIGNALS_REFS} = [];
	    my $aref_rets      = $e->{CFGEXP_ETCTEST_STD}->{CFGEXP_ETCTEST_RETVALS}->{CFGEXP_ETCTEST_RETVAL} = [];
	    my $aref_ar_vals   = $e->{CFGEXP_ETCTEST_STD}->{CFGEXP_ETCTEST_ABORTREASONS}->{CFGEXP_ETCTEST_ABORTREASONS_VALUE}->{CFGEXP_ETCTEST_ABORTREASON_VALUE} = [];
	    my $aref_ar_bit    = $e->{CFGEXP_ETCTEST_STD}->{CFGEXP_ETCTEST_ABORTREASONS}->{CFGEXP_ETCTEST_ABORTREASONS_BITCODED}->{CFGEXP_ETCTEST_ABORTREASON_BITCODED} = [];
    
        #parameters
        foreach my $paramname (@{$test->GetAllParams})
        {
	     	my $aref_par = {};
	     	
	        my $param = $test->GetParamByName($paramname);
	        if($param->{TYPE} eq "MESSAGE")
	        {
	        	$aref_par->{CFGEXP_ETCTEST_PARAMETER_MESSAGE} = etc_std_process::Clean($param->{ASSIGNED});
	        }
	        else
	        {
	        	$aref_par->{CFGEXP_ETCTEST_PARAMETER_LABEL} = etc_std_process::Clean($param->{ASSIGNED});
	        }
	        
	        $aref_par->{CFGEXP_ETCTEST_PARAMETER_NAME} = etc_std_process::Clean($param->{NAME});
	        $aref_par->{CFGEXP_ETCTEST_PARAMETER_ID} = etc_std_process::Clean($param->{INDEX});
	        
	        $aref_par->{CFGEXP_ETCTEST_PARAMETER_LIMITS}->{CFGEXP_ETCTEST_LIMIT_LOW} = etc_std_process::Clean($param->{LIMITS}->{LOWER});
	        $aref_par->{CFGEXP_ETCTEST_PARAMETER_LIMITS}->{CFGEXP_ETCTEST_LIMIT_HIGH} = etc_std_process::Clean($param->{LIMITS}->{UPPER});
	        
	        $aref_par->{CFGEXP_ETCTEST_PARAMETER_REQUIRED} = etc_std_process::Clean($param->{REQUIRED});
	       
	        push @{$aref_params}, $aref_par;
        }
        
        #signals
        foreach my $signal (@{$test->GetAllSignals})
        {
            push @{$aref_sigs}, { 'CFGEXP_ETCTEST_USED_SIGNALS_REF' => $signal->{REF}};
        }
        
        #return values
        foreach my $retVal (@{$test->GetAllRetVals})
        {
        	my $r = {};
        	
        	$r->{CFGEXP_ETCTEST_RETVAL_DESC}           = etc_std_process::Clean($retVal->{DESC});
        	$r->{CFGEXP_ETCTEST_RETVAL_ID}             = etc_std_process::Clean($retVal->{INDEX});
        	$r->{CFGEXP_ETCTEST_RETVAL_MESSAGENAME}    = etc_std_process::Clean($retVal->{MESSAGE});
        	$r->{CFGEXP_ETCTEST_RETVAL_LOOP_NUM}       = etc_std_process::Clean($retVal->{RUN});
        	$r->{CFGEXP_ETCTEST_RETVAL_LIMITS}->{CFGEXP_ETCTEST_LIMIT_LOW}     = etc_std_process::Clean($retVal->{LIMITS}->{LOWER});
        	$r->{CFGEXP_ETCTEST_RETVAL_LIMITS}->{CFGEXP_ETCTEST_LIMIT_HIGH}    = etc_std_process::Clean($retVal->{LIMITS}->{UPPER});
        	
            push @{$aref_rets}, $r;
        }
        
        foreach my $reason (@{$PtHash->Abort_GetDefaultValueReasons()})
        {            
            my $ar = {};
            
            $ar->{CFGEXP_ETCTEST_ABORTREASON_VALUE}->{CFGEXP_ETCTEST_ABORTREASON_VALUE_NAME}    = etc_std_process::Clean($reason->{SHORTNAME});
            $ar->{CFGEXP_ETCTEST_ABORTREASON_VALUE}->{CFGEXP_ETCTEST_ABORTREASON_VALUE_VALUE}   = etc_std_process::Clean($reason->{VALUE});
            $ar->{CFGEXP_ETCTEST_ABORTREASON_VALUE}->{CFGEXP_ETCTEST_ABORTREASON_VALUE_DESC}    = etc_std_process::Clean($reason->{LONGNAME});

            push @{$aref_ar_vals}, $ar;
        }

        #Create an entry for each abort reason by value
        #ABORT_OFFSET is added here, as the internal count start at "0" - which is where the default
        #reasons start, also
        foreach my $name (@{$test->GetListOfValueAbortReasons()})
        {
        	my $av= $PtHash->Abort_GetReasonValueByName($name);
        	
            my $ar = {};
            
            $ar->{CFGEXP_ETCTEST_ABORTREASON_VALUE}->{CFGEXP_ETCTEST_ABORTREASON_VALUE_NAME}    = etc_std_process::Clean($av->{SHORTNAME});
            $ar->{CFGEXP_ETCTEST_ABORTREASON_VALUE}->{CFGEXP_ETCTEST_ABORTREASON_VALUE_VALUE}   = etc_std_process::Clean($av->{VALUE});
            $ar->{CFGEXP_ETCTEST_ABORTREASON_VALUE}->{CFGEXP_ETCTEST_ABORTREASON_VALUE_DESC}    = etc_std_process::Clean($av->{LONGNAME});

            push @{$aref_ar_vals}, $ar;
        }
        
        #Create the list of bit coded abort reasons
        foreach my $loop1 (@{$PtHash->Abort_GetAllReasonsBitByTest($test->GetName())})
        {
            ReconvertPredefinedEntities(\$loop1->{DESC});
            
            my $ar = {};
      
            $ar->{CFGEXP_ETCTEST_ABORTREASON_BITCODED_BITPOS}   = etc_std_process::Clean($loop1->{BITPOS});
            $ar->{CFGEXP_ETCTEST_ABORTREASON_BITCODED_DESC}     = etc_std_process::Clean($loop1->{DESC});
      
            push @{$aref_ar_bit}, $ar;
        }
    
        push @{$o}, $e;
    }
    
    return {'CFGEXP_ETCTEST' => $o};
}

####################################################################################################
# GetExtDeclMessages
#   Returns a string that contains all external declarations GetExtDeclMessages
# $_[0] CTRL object
####################################################################################################
sub GetExtDeclMessages
{
  my  ($ctrl) = @_;
  my  $str;
  my  $loop;
  my  $loop1;

 require $SelfStoreDir . "etc_std_constants.pm";

  #Create a list of external declarations for each range check message
  foreach $loop (@{$ctrl->GetTestList})
  {
    if($loop->GetLowerLimType == etc_constants->TST_LIMITTYPE_MESSAGE)
    {
      $str .= MakeComment("Extern declarations of range check messages for test: " .
                          $loop->GetName, 1, 100);

      #Lower limit is given as a message -> add external declaration of this
      $str .= "extern " . etc_constants->TST_LIMITMESSAGE_TYPE . " " . $loop->GetEnvLowerLim . ";\n";
    }
    if($loop->GetUpperLimType == etc_constants->TST_LIMITTYPE_MESSAGE)
    {
      #Lower limit is given as a message -> add external declaration of this
      $str .= "extern " . etc_constants->TST_LIMITMESSAGE_TYPE . " " . $loop->GetEnvUpperLim . ";\n";
    }
    $str .= "\n";
  }
  return $str;
}


####################################################################################################
# GetAbortReasonIDs
#   Returns a list of all abort reasons with IDs
# $_[0] CTRL object
####################################################################################################
sub GetAbortReasonIDs
{
  my  ($ctrl) = @_;
  my  @header = ("Makroname", "Makro Realisierung");
  my  @data   = ();
  my  $define = "";
  my  $str    = "";
  my  $loop;


  foreach $loop (@{$ctrl->Abort_GetAllReasonsValue})
  {
    #Create a #define for all tests that are configured properly
    push @data, [$loop->{DEFINE}, $loop->{VALUE} + etc_constants->ABORT_OFFSET . "UL"];

  }
  $str = conf_process::GetCDefine(  TaylorText( "List of all value coded abort reasons ", 94),
                                    \@header, \@data) . "\n";


  return ($str);
}


####################################################################################################
# GetTestIDs
#   Returns a list of all constants used for test IDs and their external declarations
# $_[0] CTRL object
# Returns an array, where the first object in the array is the string with constants, the second
# one is the string with external declarations
####################################################################################################
sub GetTestIDs
{
  my  ($ctrl) = @_;
  my  @header = ("Makroname", "Makro Realisierung");
  my  @data   = ();
  my  $strID  = "";
  my  $strDecl= "";
  my  $define = "";
  my  $loop;

  require $SelfStoreDir . "etc_std_constants.pm";

  foreach $loop (@{$ctrl->GetTestList})
  {
    #Create a constant for each test
    $strID .= "const " . etc_constants->TST_ID_DATATYPE .
              " " . $loop->GetVerbal_C . etc_constants->STRUCTURE_POSTFIX . " = {" .
              $loop->GetID . "};\n";
    #Create an external declaration for each test
    $strDecl  .= "extern const " . etc_constants->TST_ID_DATATYPE .
                 " " .$loop->GetVerbal_C . etc_constants->STRUCTURE_POSTFIX . ";\n";
    #Create the #define for each test
    $define  .= "#define " . $loop->GetVerbal_C . "   &" . $loop->GetVerbal_C .
                etc_constants->STRUCTURE_POSTFIX . "\n";
  }

  if(scalar (@{$ctrl->GetTrash}) > 0)
  {
    $strID .= "\n" . MakeComment(" A list of all tests that weren't configured properly", 1, 100);
    foreach $loop (@{$ctrl->GetTrash})
    {
      if(defined($loop->GetVerbal_C()) and $loop->GetVerbal_C ne "")
      {
        #Create a constant which is "0" for each test
        $strID .= "const " . etc_constants->TST_ID_DATATYPE .
                  " " . $loop->GetVerbal_C . " = {0};\n";
        #Create an external declaration for each test
        $strDecl  .= "extern const " . etc_constants->TST_ID_DATATYPE .
                     " " . $loop->GetVerbal_C . ";\n";
        #Create the #define for each test
        $define  .= "#define " . $loop->GetVerbal_C . " " . $loop->GetVerbal_C .
                    etc_constants->STRUCTURE_POSTFIX . ";\n";
      }
    }
  }
  return ($strID, $strDecl, $define);
}

####################################################################################################
# GetExtDeclPriv
#   Returns a string that contains a list of all external declaration used for announcing all
#   component test functions
# $_[0] CTRL object
####################################################################################################
sub GetExtDeclPriv
{
  my  ($ctrl) = @_;
  my  $str;
  my  $loop;
  my  $loop1;

  require $SelfStoreDir . "etc_std_constants.pm";

  #Create a list of external declarations for each test
  foreach $loop (@{$ctrl->GetTestList})
  {
    $str .= MakeComment("External declaration for test: " . $loop->GetName, 1,100);

    if ($loop->GetType() eq etc_constants->ETC_USE_CASE_LEGACY)
    {
        foreach $loop1 (@{$loop->GetFunctionTypes})
        {
          $str .= $loop->GetExtDeclOfFct($loop1) . "\n";
        }
        $str .= "\n";
    }
    else
    {
        foreach $loop1 (@{$loop->GetMessageTypes})
        {
          $str .= $loop->GetExtDeclOfMsg($loop1) . "\n";
        }
        $str .= "\n";
    }
  }
  return $str;
}


####################################################################################################
# CreateMSR
#   Creates  PaVaSt and PaCoIn data
# $_[0] Pointer to CTRL hash
# $_[1] Pointer to report hash
####################################################################################################
sub CreateMSR
{
  my  ($PtrCtrl, $PtReport,$PtConfHash_temp) = @_;

  my @pavalaData_a;
  my $long_en;
  my $long_de;
  my $long_fr;
  my $long_it;

  #Create a MSR object
  my  $msr_gen  = etc_conf_msr_gen->New(
                                      sw_feature_long_name  =>  "ETC - Engine Test Coordinator",
                                      sw_feature_category   =>  "FCT",
                                      sw_feature_interface_short_name =>  "ETC_Std",
                                      conf_msr_gen_interface_version => 1
                                    );


  $msr_gen->AddElement({
                        'TYPE'                =>  "DATA-CONSTRAINT",
                        'SHORT-NAME'          =>  "Etc_MaxReqTO_C_constraint",
                        'LONG-NAME'           =>  "Etc_MaxReqTO_C_constraint",
                        'CATEGORY'            =>  "CODED",
                        'LOWER-LIMIT'         =>  "0",
                        'UPPER-LIMIT'         =>  "32767",
                      });





  #Add an element for the maximum timeout parameter
  $msr_gen->AddElement({
                        'TYPE'                =>  "VALUE",
                        'SHORT-NAME'          =>  "Etc_MaxReqTO_C",
                        'LONG-NAME'           =>  "Timeout parameter",
                        'INIT-VALUE'          =>  "500",
                        'CALIBRATION-ACCESS'  =>  "READ-WRITE",
#                        'CONSTRAINTS'         =>  "Etc_MaxReqTO_C_constraint",
                      });


  @pavalaData_a = ();
  $long_en =
        "Maximum time between 2 engine test requests. Value is applicated on 10ms time base ".
        "(Value of 500 means 5s), but the smallest possible resolution is 100ms. Active tests " .
        "will be stopped if this times has run out.";
  $long_de =
        "Maximale Zeit zwischen zwei Motortestanforderungen. Wert wird im 10ms Raster appliziert " .
        "(Wert von 500 bedeutet 5s), kleinste erreichbare Auflösung ist aber 100ms. Aktive Tests " .
        "werden nach Verstreichen der Zeit gestoppt.";
  $long_fr =
        "Temps maximum entre deux demandes de test moteur. La valeur est appliquée en tâche 10 ms " .
        "(une valeur de 500 signifie 5 sec.), la résolution la plus petite qu'il est possible " .
        "d\'atteindre est cependant de 100 ms. Les tests activés sont arrêtés lorsque le temps " .
        "est écoulé.";
  $long_it =
        "Tempo massimo tra 2 richieste di test del motore. Il valore viene applicato su una base " .
        "temporale di 10 ms (il valore di 500 significa 5 sec), ma la più bassa risoluzione " .
        "possibile è 100 msec. Il test attivo viene interrotto se questo tempo è trascorso.";



  push @pavalaData_a,
       {
                  'LONG-NAME'   => {  'EN' =>  $long_en,
                                      'DE' =>  $long_de,
                                      'FR' =>  $long_fr,
                                      'IT' =>  $long_it,
                                   },
                  'SHORT-NAME'          =>  "Etc_MaxReqTO_C",
                  'CATEGORY'            =>  'VALUE',
                };

  my @Liste  =  (
                    {
                        "SHORT-NAME"    =>  "Etc_ctCurRunTst",
                        "USAGE"         =>  "WRITE",
                    }
                );
  my @MsgListStrt;
  my @MsgListSt;
  my @MsgListAbrt;
  #creation of messages
  foreach my $test (@{$PtrCtrl->GetTestList()})
  {


     if ($test->GetType() eq etc_constants->ETC_USE_CASE_NORMAL)
      {
        $msr_gen->AddElement({
                            'TYPE'                =>  "MESSAGE",
                            'SHORT-NAME'          =>  $test->GetMessageName("START"),
                            'LONG-NAME'           =>  "Start Permission message for",
                            'BASE-TYPE'           =>  "uint16",
                          });

        $msr_gen->AddElement({
                            'TYPE'                =>  "MESSAGE",
                            'SHORT-NAME'          =>  $test->GetMessageName("GETSTATUS"),
                            'LONG-NAME'           =>  "Status message for",
                            'BASE-TYPE'           =>  "uint16",
                          });

        $msr_gen->AddElement({
                            'TYPE'                =>  "MESSAGE",
                            'SHORT-NAME'          =>  $test->GetMessageName("ABORTREASON"),
                            'LONG-NAME'           =>  "Abort reasons message for",
                            'BASE-TYPE'           =>  "uint16",
                          });




          push @MsgListStrt,  {
                            "SHORT-NAME"    =>  $test->GetMessageName("START"),
                            "USAGE"         =>  "READ",
                        };

          push @MsgListSt,  {
                            "SHORT-NAME"    =>  $test->GetMessageName("GETSTATUS"),
                            "USAGE"         =>  "READ",
                        };

          push @MsgListAbrt,  {
                            "SHORT-NAME"    =>  $test->GetMessageName("ABORTREASON"),
                            "USAGE"         =>  "READ",
                        };


      }
  }

my @etc_strtFunct;
my @etc_stopFunct ;
my @etc_getSt;
my @etc_AbrtFunct;
my %StrtFlag = ();
my %StopFlag = ();
my %GtStFlag = ();
my %AbrtFlag = ();

	#by default the switch will be enabled.	
	my $McopCallTreeSwitch = "ENABLE"; 
	if(defined $PtConfHash_temp->{ETC}->{ETC_MCOP_CALL_TREE}->{content})
	{
		$McopCallTreeSwitch = $PtConfHash_temp->{ETC}->{ETC_MCOP_CALL_TREE}->{content};
	}
	#Only in the case of "DISABLE" MCOP call tree will be de-activated.	
	if($McopCallTreeSwitch ne "DISABLE")
	{
	 foreach my $test (@{$PtrCtrl->GetTestList()})
	{
	   if (($test->GetFunctionName("START") ne "NULL")and($test->GetFunctionName("START") ne " ")
			and($test->GetFunctionName("START") ne "-1"))
	   {
	   push @etc_strtFunct,{
			"SHORT-NAME"    =>  $test->GetFunctionName("START"),
		}unless $StrtFlag{$test->GetFunctionName("START")}++;
	   }
	   if (($test->GetFunctionName("STOP") ne "NULL")and($test->GetFunctionName("STOP") ne " ")
			and($test->GetFunctionName("STOP") ne "-1"))
	   {
	   push @etc_stopFunct,{
			"SHORT-NAME"    =>  $test->GetFunctionName("STOP"),
		}unless $StopFlag{$test->GetFunctionName("STOP")}++;
	   }
		if (($test->GetFunctionName("GETSTATUS") ne "NULL")and($test->GetFunctionName("GETSTATUS") ne " ")
			and($test->GetFunctionName("GETSTATUS") ne "-1"))
	   {
	   push @etc_getSt,{
			"SHORT-NAME"    =>  $test->GetFunctionName("GETSTATUS"),
		}unless $GtStFlag{$test->GetFunctionName("GETSTATUS")}++;
		}
		if (($test->GetFunctionName("ABORTREASON") ne "NULL")and($test->GetFunctionName("ABORTREASON") ne " ")
			and($test->GetFunctionName("ABORTREASON") ne "-1"))
	   {
	   push @etc_AbrtFunct,{
			"SHORT-NAME"    =>  $test->GetFunctionName("ABORTREASON"),
		}unless $AbrtFlag{$test->GetFunctionName("ABORTREASON")}++;
			}
		}
	}
my @etc_Co_procAccServ;
push @etc_Co_procAccServ,{
			"SHORT-NAME"    => "SrvB_StartSWTmrS16",
		};
push @etc_Co_procAccServ,{
			"SHORT-NAME"    => "SrvB_TestSWTmrS16",
		};
push @etc_Co_procAccServ,{
			"SHORT-NAME"    => "SrvB_DiffSWTmrS16",
		};
push my @etcStrtArg,{
						"SHORT-NAME" => "TstId",
						"POINTER" => "*",
						"ARGTYPE" => "C",
						"CLASSTYP" => "Etc_TstId_t",
						"BASETYP" => "uint16",
					};
push @etcStrtArg,{
						"SHORT-NAME" => "Par_pu8",
						"POINTER" => "*",
						"ARGTYPE" => "B",
						"CLASSTYP" => "",
						"BASETYP" => "uint8",
					};
push my @etcStopArg,{
						"SHORT-NAME" => "TstId",
						"POINTER" => "*",
						"ARGTYPE" => "C",
						"CLASSTYP" => "Etc_TstId_t",
						"BASETYP" => "uint16",
					};
push my @etcGtStArg,{
						"SHORT-NAME" => "TstId",
						"POINTER" => "*",
						"ARGTYPE" => "C",
						"CLASSTYP" => "Etc_TstId_t",
						"BASETYP" => "uint16",
					};
push my @etcGtAbrtArg,{
						"SHORT-NAME" => "TstId",
						"POINTER" => "*",
						"ARGTYPE" => "C",
						"CLASSTYP" => "Etc_TstId_t",
						"BASETYP" => "uint16",
					};
push my @etcCoProcArg,{	
						"SHORT-NAME" => "",
						"POINTER" => "",
						"ARGTYPE" => "B",
						"CLASSTYP" => "Etc_TstId_t",
						"BASETYP" => "void",
					};
  $msr_gen->AddElement({
                    'TYPE'                =>  "FUNCTION",
                    'CATEGORY'            =>  "PROCESS", 
                    'SHORT-NAME'          =>  "Etc_Co_Proc",
                    'LONG-NAME'           =>  "Etc_Co_Proc",
                    'RETURN-TYPE'         =>  "void",
                    'ARGUMENTS'           =>  \@etcCoProcArg,

					'ACCESSED-SERVICES'   =>  \@etc_Co_procAccServ,
                    'USED-MESSAGES'       =>  \@Liste,

                  });
  $msr_gen->AddElement({
                    'TYPE'                =>  "FUNCTION",
                    'CATEGORY'            =>  "STANDARD",
                    'SHORT-NAME'          =>  "Etc_TstStrt",
                    'LONG-NAME'           =>  "Etc_TstStrt",
                    'RETURN-TYPE'         =>  "uint16",
                    'ARGUMENTS'           =>  \@etcStrtArg,
					'ACCESSED-SERVICES'   =>  \@etc_strtFunct,
					'USED-MESSAGES'       =>  \@MsgListStrt,
                  });
	$msr_gen->AddElement({
                    'TYPE'                =>  "FUNCTION",
                    'CATEGORY'            =>  "STANDARD",
                    'SHORT-NAME'          =>  "Etc_TstStop",
                    'LONG-NAME'           =>  "Etc_TstStop",
                    'RETURN-TYPE'         =>  "uint16",
                    'ARGUMENTS'           =>  \@etcStopArg,
					'ACCESSED-SERVICES'   =>  \@etc_stopFunct,
					'USED-MESSAGES'       =>  [],
                  });
	$msr_gen->AddElement({
					'TYPE'                =>  "FUNCTION",
					'CATEGORY'            =>  "STANDARD",
					'SHORT-NAME'          =>  "Etc_TstGetSt",
					'LONG-NAME'           =>  "Etc_TstGetSt",
					'RETURN-TYPE'         =>  "uint16",
					'ARGUMENTS'           =>  \@etcGtStArg,
					'ACCESSED-SERVICES'   =>  \@etc_getSt,
					'USED-MESSAGES'       =>  \@MsgListSt,
				  });
	$msr_gen->AddElement({
					'TYPE'                =>  "FUNCTION",
					'CATEGORY'            =>  "STANDARD",
					'SHORT-NAME'          =>  "Etc_TstGetAbrtReason",
					'LONG-NAME'           =>  "Etc_TstGetAbrtReason",
					'RETURN-TYPE'         =>  "uint16",
					'ARGUMENTS'           =>  \@etcGtAbrtArg,
					'ACCESSED-SERVICES'   =>  \@etc_AbrtFunct,
					'USED-MESSAGES'       =>  \@MsgListAbrt,					
				  });

  my @Liste_ETC  =  (
                            );

  #creation of verbal conversion formula
  foreach my $test (sort {$a->GetID <=> $b->GetID}@{$PtrCtrl->GetTestList})
  {
          push @Liste_ETC,  
          		{
                            V	=>  $test->GetID,
                            VT	=>  $test->GetName,
                        };
  }


$msr_gen->AddElement
(
  {
    'TYPE'        =>  'TAB-VERB',
    'SHORT-NAME'  =>  'ETC_IDVerb',
    'UNIT-REF' => 'NO-UNIT',
    'VALUES'      =>  \@Liste_ETC,
  }
);
  # Start creating PaVaLa structures
  $msr_gen->AddPavalaElements(\@pavalaData_a);

  #Get the generated MSR
#  $PtReport->{pavast} = $msr_gen->GetPaVaSt();
  $PtReport->{pavast} = $msr_gen->GetPaVaCoIn();
  $PtReport->{pavast} =~ s/<\/SW-COMPU-METHOD-REF>/<\/SW-COMPU-METHOD-REF><SW-DATA-CONSTR-REF>Etc_MaxReqTO_C_constraint<\/SW-DATA-CONSTR-REF>/;

#  $PtReport->{pacoin} = $msr_gen->GetPaCoIn();
  $PtReport->{pavala_de} = $msr_gen->GetPaVaLa("DE");
  $PtReport->{pavala_en} = $msr_gen->GetPaVaLa("EN");
  $PtReport->{pavala_it} = $msr_gen->GetPaVaLa("IT");
  $PtReport->{pavala_fr} = $msr_gen->GetPaVaLa("FR");




}




####################################################################################################
# GetVerbalC
#   Creates all defines for verbal conversions in C code
# $_[0] CTRL object
####################################################################################################
sub GetVerbalC
{
  my  ($ctrl) = @_;
  my  @header = ("Makroname", "Makro Realisierung");
  my  @data   = ();
  my  $str    = "";
  my  $loop;

  foreach $loop (@{$ctrl->GetTestList})
  {
    #Create a #define for all tests that are configured properly
    push @data, [$loop->GetVerbal_C, $loop->GetID];
  }
  $str = conf_process::GetCDefine(  TaylorText( "List of all verbal conversions for ".
                                                "properly configured tests", 94),
                                    \@header, \@data) . "\n";
  @data = ();

  foreach $loop (@{$ctrl->GetTrash})
  {
    #Create a #define for all tests that are not configured properly
    push @data, [$loop->GetVerbal_C, 0];
  }
  $str .= conf_process::GetCDefine(  TaylorText( "List of all verbal conversions for ".
                                                "improperly configured tests(not usable)", 94),
                                    \@header, \@data) . "\n";
  return $str;
}



####################################################################################################
# SetConsts
#   Sets the definitions for all constants generated by configuration
# $_[0] Pointer to CTRL hash
####################################################################################################
sub SetConsts
{
  my $ctrl = shift;
  my $report = shift;
  my  $numTest      = $ctrl->GetNumTest();
  my  $numLegacyTest      = $ctrl->GetNumLegacyTest();
  my  $numNormalTest      = $ctrl->GetNumNormalTest();
  my  $numTest_po   = $numTest + 1;
  my  $sizeArgBuf   = $ctrl->GetSizeOfArgBuf();
  my  $sizeRetValBuf= $ctrl->GetSizeOfRetValBuf();

  #Check the sizes for default values. If necessary, replace  them with the smalles value - "1"
  #(Hint: MISRA wants to see at least 1 as array size....
  if($sizeArgBuf < 1)
  {
    $sizeArgBuf = 1;
  }
  if($sizeRetValBuf < 1)
  {
    $sizeRetValBuf = 1;
  }
  $report->{cfile} =~ s/<NUM_TESTS>/$numTest/g;
  $report->{cfile} =~ s/<NUM_LEGACYTESTS>/$numLegacyTest/g;
  $report->{cfile} =~ s/<NUM_NORMALTESTS>/$numNormalTest/g;
  $report->{cfile} =~ s/<NUM_TESTS_PO>/$numTest_po/g;
  $report->{cfile} =~ s/<SIZE_ARGBUF>/$sizeArgBuf/g;
  $report->{cfile} =~ s/<SIZE_RETVALBUF>/$sizeRetValBuf/g;
}

####################################################################################################
# Max
#   Returns the maximum of two values
# $_[0] Value 1
# $_[1] Value 2
####################################################################################################
sub Max{ if($_[0] > $_[1]){ return $_[1]; } else{ return $_[0];}}



####################################################################################################
# GetBrokenCommTests
# Creates a array which tells us which ETC's have to be stopped on broken communication
# loop over all all the engine test and populate the array Etc_TstComBrkn_a
# Returns the configuration information as string																    
####################################################################################################
sub GetBrokenCommTests
{
    
	my $ctrl = shift;
	my $loop;
	my $value;
	my  $retString  = "";

	if($#{$ctrl->GetTestList} == -1)
	{
	    #There was no test configured -> create an empty Etc_TstComBrkn_a
	    $retString .= MakeComment( "There was no test configured", 1, 100) .
	            etc_constants->TST_STOP_BRKNCOMM . "[] = {1} ;\n";

	}
	else
	{

		$retString  = MakeComment(" The below array gives information if the engine tests are to be stopped on broken communication", 1,100);
		$retString .= MakeComment(" 0: Test acts torque increasing and must be stopped on Communication Broken", 1,100);
		$retString .= MakeComment(" 1: Test acts not torque increasing and must be stopped on Communication Broken", 1,100);
		$retString .= MakeComment(" 2: Test acts not torque increasing and must not be stopped on Communication Broken", 1,100);
		$retString .= MakeComment(" Index of array and engine test ID is one to one   ", 1,100); 

		$retString .= etc_constants -> TST_STOP_BRKNCOMM . "[] = \n{\n";

		foreach $loop (sort {$a->GetID <=> $b->GetID} @{$ctrl->GetTestList})
		{
			$value = $loop->GetTstComBrkn();
			push @tempComBrkn_a,$value;
			$retString .= "\t" . $value . ",\n"	;
		}	

		$retString  =~ s/,$//s;
		$retString .= "};\n" ;
	  
	  }
	  
	
	return $retString;
}



####################################################################################################
# GetTestData
#   Returns the data tables with all configured tests
# $_[0] Pointer to CTRL hash
####################################################################################################
sub GetTestData
{
  my  $ctrl = shift;
  my  $loop;
  my  $loop1;
  my  $str    = "";
  my  @data   = ();
  my  @data_normal   = ();
  my  @header = ();
  my  @header_normal = ();
  my  $StartFct;
  my  $StopFct;
  my  $StatusFct;
  my  $AbortFct;
  my  $EnvMinVal;
  my  $EnvMaxVal;

  ##################################################################################################
  # Watch out - in this version, no environmental information is used at all!!!!!!!!!!!!!!!!!!!!!!!!
  ##################################################################################################

 require $SelfStoreDir . "etc_std_constants.pm";

  #Generating the test data table
  @data   = ();
  @header = (
              "TstStrt_pfn",
              "TstStop_pfn",
              "TstGetSt_pfn",
              "TstGetAbrtReason_pfn",
              "numPar_u8",
              "numRetVal_u8",
              "numRetValInst_u8",
            );

  @data_normal   = ();
  @header_normal = (
              "TstStrt_pu16",
              "TstStMsg_pu16",
              "TstAbrtReason_pu16",
            );

  if($#{$ctrl->GetTestList} == -1)
  {
    #There was no test configured -> create an empty data table...
    $str .= MakeComment( "Test data table, contains all configured engine tests", 1, 100) .
            etc_constants->TST_DATATABLE_NAME . "[0];\n";

  }
  else
  {
    
    foreach $loop (sort {$a->GetID <=> $b->GetID} @{$ctrl->GetTestList})
    {
      if ($loop->GetType() eq etc_constants->ETC_USE_CASE_NORMAL)
      {
          #Add a list of data for each "Normal" test
          push @data_normal, [
#                        $loop->GetPtrToMsg("START"),
#                        $loop->GetPtrToMsg("GETSTATUS"),
#                        $loop->GetPtrToMsg("ABORTREASON"),
                        "&".$loop->GetMessageName("START"),
                        "&".$loop->GetMessageName("GETSTATUS"),
                        "&".$loop->GetMessageName("ABORTREASON"),
                      ];
      }
      else
      {
          #Add a list of data for each "Legacy" test
          push @data, [
                        $loop->GetPtrToFct("START"),
                        $loop->GetPtrToFct("STOP"),
                        $loop->GetPtrToFct("GETSTATUS"),
                        $loop->GetPtrToFct("ABORTREASON"),
                        $loop->GetNumArg,
                        $loop->GetNumRetVal,
                        $loop->GetSizeRetVal,
                      ];
      }
    }


    $str .= MakeComment( "Legacy: ", 1, 100);
    $str .= MakeComment( $ctrl->GetNumLegacyTest, 1, 100);
    $str .= MakeComment( "Normal: ", 1, 100);
    $str .= MakeComment( $ctrl->GetNumNormalTest, 1, 100);
    $str .= MakeComment( "ALL:        ", 1, 100);
    $str .= MakeComment( $ctrl->GetNumTest, 1, 100);

    # create data tables for use case legacy
    $str .= MakeComment( "Test data table, contains all configured engine tests with use case Legacy", 1, 100) .
#    conf_process::GetCTable(  $ctrl->GetNumTest + 1,
    conf_process::GetCTable(  $ctrl->GetNumLegacyTest,
                                            etc_constants->TST_DATATABLE_NAME,
                                            \@header,
                                            \@data);

    # create data table if no test with use case normal is configured 
    if ($ctrl->GetNumNormalTest() == 0)
    {
      push @data_normal, [
                    "NULL",
                    "NULL",
                    "NULL",
                  ];
        $str .= MakeComment( "Dummy data table for engine tests with use case Normal", 1, 100) .
#        conf_process::GetCTable(  $ctrl->GetNumTest + 1,
        conf_process::GetCTable(  1,
                                                etc_constants->TST_DATATABLE_NORMAL_NAME,
                                                \@header_normal,
                                                \@data_normal);
    }
    else
    {
        # create data tables for use case normal
        $str .= MakeComment( "Test data table, contains all configured engine tests with use case Normal", 1, 100) .
#        conf_process::GetCTable(  $ctrl->GetNumTest + 1,
        conf_process::GetCTable(  $ctrl->GetNumNormalTest,
                                                etc_constants->TST_DATATABLE_NORMAL_NAME,
                                                \@header_normal,
                                                \@data_normal);

    }
  }
  return $str;
}

####################################################################################################
# SetSelfStoreDir
#   Sets an internal variable that carries the actual directory, so that module etc_generator can
#   access all methods of ctrl and test objects
# $_[0] Actual directory
####################################################################################################
sub SetSelfStoreDir
{    
    $SelfStoreDir = shift;
    
    return;
}

####################################################################################################
# TaylorText
#   Extends a text to the given length
# $_[0] Text
# $_[1] Length
####################################################################################################
sub TaylorText
{
  my  $text   = $_[0];
  my  $length = $_[1];

  if(length($text) < $length)
  {
    $text .= " " x ($length - length($text));
  }
  return $text;
}

####################################################################################################
# MakeComment
#   Creates a comment from text. Adds the comment tags an makes sure that the comment is no longer
#   than 100 characters in one line
# $_[0] Comment text
# $_[1] Doxygen option - "1" switches to Doxygen comments
# $_[2] Max length of a line
####################################################################################################
sub MakeComment
{
  my  $text = $_[0];    #Text that will be converted in to a comment
  my  $opt  = $_[1];    #Doxygen option
  my  $max  = $_[2];    #Maximum length of the comment line
  my  $str  = "/*";     #Return string
  my  $length;          #Temporary variable for storing the length of the text
  my  $end  = 2;        #Number of characters at the end of the comment
  my  $start= 3;        #Number of characters at the begin of the comment
  my  $temp;            #Temporary text storage
  my  $left;            #Storage for left part of search result
  my  $run  = 1;        #Loop break variable
  my  $count = length($text); #Counter for stopping loop in case, the search goes wrong

  #Add an asterisk in case of Doxyen option
  if($opt == 1)
  {
    $str .= "* ";
    $start++;
  }
  else
  {
    $str .= " ";
  }
  while($run and $count > 0)
  {
    #This counter is for making sure that the processing stops at least after n steps. Where n is
    #the number of characters in the test
    $count--;

    if(length($text) < ($max - $start - $end))
    {
      #Comment is shorter than the line, add it to string an fill up with blanks
      $str .= $text . " " x ($max - $start - $end - length($text));
      $run = 0;
    }
    else
    {
      #Comment is longer than the line - break it...
      $temp = substr($text, 0, ($max - $start));      #Copy first ($max) characters to temp string
      $temp =~ / \S*$/;                               #Search for the last space in the line
      $left = $`;                                     #Copy left part of line
      $str .= $left . "\n" . " " x $start;            #Add left part of text to return string
      $text =~ s/$left//;                             #Remove this part from original text
      $text =~ s/^\s//g;                              #Remove leading spaces
    }
  }
  #Add end of comment;
  $str .= "*/\n";

  return $str;
}

#############################0#######################################################################
# TwoDigits
#   Expands a date or time to two digits, if it's single digit.
# $_[0] Date or time
####################################################################################################
sub TwoDigits{ return "0" x (2 - length($_[0])) . $_[0]; }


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
  my ($opt)  = @_;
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
# AddRow
#   Adds a row to  the para array
####################################################################################################
sub AddRow
{
  my  ($para, $row) = @_;
  push @{$para->{DATA}}, $row;
}


####################################################################################################
# CreateReport
#   Returns a report of all things that were done whilst configuration
# $_[0] CTRL object
# $_[1]
# $_[2] reference to array of freeze elements (or undef)
####################################################################################################
sub CreateReport
{
  my  ($ctrl, $DblDecl_ph, $aref_fr) = @_;
  
  my  $report;
  my  $table  = ();
  my  $para   = ();
  my  $list   = ();
  my  $loop;
  my  $loop1;
  my  $loop2;	
  my  $toggle = 0;
  my  $lockList;
  my  $errorlist  = ();
  my  $warnlist   = ();
  my  $chapter;
  my  $string = "";
  my  $maxID;
  my  $temp = [];
  my  $temp1;
  my  $tempList = [];
  my  $max  = 0;
  my  $lockString;
  my  $testList;

  my  %DblDecl_h = %$DblDecl_ph;
  my  $cnt;
  my  $tempString;
  my  $warn;

  $report = etc_report_gen->New(module => 'ETC (version ' . $VERSION . ')');

  $chapter  = {
                title   =>  'A quick overview of all created tests',
                content =>  [],
              };

  ##################################################################################################
  #Create list of all properly configured tests
  ##################################################################################################
  #Create a new paragraph
  $para = {
            type      =>  'table',
            colwidths =>  [70,30],
            border    =>  0,
            separator =>  ":",
            content   =>  [],

          };
  foreach $loop (sort {$a->GetID <=> $b->GetID} @{$ctrl->GetTestList})
  {
    push @{$para->{content}}, ["Test name: " . $loop->GetName(), "Test ID: " . $loop->GetID()];
  }
  push @{$chapter->{content}}, $para;
  $report->AddChapter($chapter);


  ##################################################################################################
  #Create list of all properly configured tests
  ##################################################################################################
  $chapter  = {
                title   =>  'All tests that were configured properly',
                content =>  [],
              };


  foreach $loop (sort {$a->GetID <=> $b->GetID} @{$ctrl->GetTestList})
  {
	my $ModuleName = $loop->GetModule();
	
	if ($ModuleName eq "")
	{
		$ModuleName = "The Module name ( <SW FEATURE REF> tag ) is empty in the configured file";

	}

    #Create a new paragraph
    $para    = {
                  type      =>  'table',
                  colwidths =>  [30,70],
                  nobreak   =>  [0,1],
                  border    =>  0,
                  separator =>  ":",
                  content   =>  [],

                };

  if ($loop->GetType() eq etc_constants->ETC_USE_CASE_NORMAL)
  {
    push @{$para->{content}},
               ["Test ID", $loop->GetID()],
               ["Name of test", $loop->GetName()],
               ["Description", $loop->GetDesc()],
               ["Test type", $loop->GetType()],
               ["Number of arguments", $loop->GetNumArg()],
               ["Number of return vals per set", $loop->GetNumRetVal()],
               ["Total Number of return values", $loop->GetSizeRetVal()],
               ["Messages of test component", ""],
               ["  Start permission", $loop->GetMessageName("START")],
               ["  Get status", $loop->GetMessageName("GETSTATUS")],
               ["  Get abort reason", $loop->GetMessageName("ABORTREASON")],
               ["Verbal conversion in C- code", $loop->GetVerbal_C()],
               ["Configured in file", $loop->GetFileRef()],
               ["Configured in module", $ModuleName],
               ["Bit coded abort reasons", ""];

 }
 else
 {
    push @{$para->{content}},
               ["Test ID", $loop->GetID()],
               ["Name of test", $loop->GetName()],
               ["Description", $loop->GetDesc()],
               ["Test type", $loop->GetType()],
               ["Number of arguments", $loop->GetNumArg()],
               ["Number of return vals per set", $loop->GetNumRetVal()],
               ["Total Number of return values", $loop->GetSizeRetVal()],
               ["Functions of test component", ""],
               ["  Start permission", $loop->GetFunctionName("START")],
               ["  Stop permission", $loop->GetFunctionName("STOP")],
               ["  Get status", $loop->GetFunctionName("GETSTATUS")],
               ["  Get abort reason", $loop->GetFunctionName("ABORTREASON")],
               ["Verbal conversion in C- code", $loop->GetVerbal_C()],
               ["Configured in file", $loop->GetFileRef()],
			   ["Configured in module", $ModuleName],
               ["Bit coded abort reasons", ""];
 }

    #Create the list of bit coded abort reasons
    foreach $loop1 (@{$ctrl->Abort_GetAllReasonsBitByTest($loop->GetName())})
    {
      push @{$para->{content}}, [
                                  "  Bitposition - Description",
                                  $loop1->{BITPOS} . " - \"" . $loop1->{DESC} . "\"",
                                ];
    }

    #Create the list of value coded abort reasons
    push @{$para->{content}}, ["Value coded abort reasons", ""];
    foreach $loop1 (@{$loop->GetListOfValueAbortReasons()})
    {
      my  $reason = $ctrl->Abort_GetReasonValueByName($loop1);
      push @{$para->{content}}, ["  Name of abort reason", $reason->{SHORTNAME}];
      push @{$para->{content}}, ["    #define", $reason->{DEFINE}];
    }

    #Create the list of faulty abort reasons
    push @{$para->{content}}, ["Faulty value abort reasons", ""];
    foreach $loop1 (@{$loop->GetListOfAbortReasonValueFaulty()})
    {
      push @{$para->{content}}, ["Name", $loop1->{SHORTNAME}];
      push @{$para->{content}}, ["Reason", $loop1->{REASON}];
    }

    #Add the table (although it's called $para...) to the chapter
    push @{$chapter->{content}}, $para;

    $tempString = "";
    if($#{$loop->GetWarnings} >= 0)
    {
      foreach $warn (@{$loop->GetWarnings})
      {
        $tempString .= $warn;
      }
    }
    if($tempString eq "")
    {
      $tempString = "No warnings";
    }
    push @{$para->{content}}, ["Warnings", $tempString];
    
    push @{$para->{content}}, ['Number of freeze special data', getFreezeSdNum($aref_fr, $loop->GetName()) ];

  }
  $report->AddChapter($chapter);

  ##################################################################################################
  #Create list of all tests, their buffer size of return values greater than max buffer size
  ##################################################################################################
  $chapter  = {
                title   =>  'All tests that were not configured because buffer size of return values greater than max buffer size',
                content =>  [],
              };

  if($ctrl->CntNotCfg == 0)
  {
    #Create a new paragraph
    push @{$chapter->{content}},  {
                                    type    =>  'PARA',
                                    width   =>  100,
                                    content =>  'No tests were not configured',
                                  };
  }
  else
  {
    $para = {
              type      =>  'table',
              colwidths =>  [30,70],
              border    =>  0,
              separator =>  ":",
              content   =>  [],
            };
    foreach $loop (sort @{$ctrl->GetNotCfg})
    {
      push @{$para->{content}},   ["Name of test", $loop->GetName()],
                                  ["Description", $loop->GetDesc()];
    }
      push @{$chapter->{content}}, $para;
  }
  $report->AddChapter($chapter);

  ##################################################################################################
  #Create list of all tests that are multiple configured
  ##################################################################################################
  $chapter  = {
                title   =>  'All tests that were configured more than once '.
                            'and therefore can\'t be used',
                content =>  [],
              };

  if($ctrl->CntDCfg == 0)
  {
    #Create a new paragraph
    push @{$chapter->{content}},  {
                                    type    =>  'PARA',
                                    width   =>  100,
                                    content =>  'No tests were configured multiple',
                                  };
  }
  else
  {
    $para = {
              type      =>  'table',
              colwidths =>  [30,70],
              border    =>  0,
              separator =>  ":",
              content   =>  [],
            };
    foreach $loop (sort @{$ctrl->GetDCfg})
    {
      push @{$para->{content}},   ["Name of test", $loop->GetName()],
                                  ["Description", $loop->GetDesc()];
    }
      push @{$chapter->{content}}, $para;
  }
  $report->AddChapter($chapter);

  ##################################################################################################
  #Create list of all tests that not configured properly
  ##################################################################################################
  $chapter  = {
                title   =>  'All tests that were not configured properly '.
                            'and therefore can\'t be used',
                content =>  [],
              };
  if($ctrl->CntTrash() == 0)
  {
    #Create a new paragraph
    push @{$chapter->{content}},  {
                                    type    =>  'PARA',
                                    width   =>  100,
                                    content =>  'All tests were configured properly',
                                  };
  }
  else
  {
    $para = {
              type      =>  'table',
              colwidths =>  [30,70],
              border    =>  0,
              separator =>  ":",
              nobreak   =>  [0,1],
              content   =>  [],
            };
    foreach $loop (@{$ctrl->GetTrash})
    {
      #Create a new paragraph
      push @{$para->{content}},
                                ["Name of test", $loop->GetName()],
                                ["Description", $loop->GetDesc()],
                                ["File", $loop->GetFileRef()],
                                ["Reason for discarding", $loop->GetTrashReason()],
                                [" ",""];
    }
    push @{$chapter->{content}}, $para;
  }
  $report->AddChapter($chapter);

  ##################################################################################################
  #Create list of all tests had no number of arguments
  ##################################################################################################
  $chapter  = {
                title   =>  'List of all tests that were missing the number of arguments. '.
                            '(Number of arguments was set to ' . etc_constants->NUMARG_DEFAULT . ')',
                content =>  [],
              };

  if($ctrl->CntMissNumArg == 0)
  {
    push @{$chapter->{content}},  {
                                    type    =>  'PARA',
                                    content =>  "No tests have a missing number of arguments",
                                    width   =>  100,
                                  };
  }
  else
  {
    $para = {
              type      =>  'table',
              colwidths =>  [30,70],
              border    =>  0,
              separator =>  ":",
              content   =>  [],
            };
	foreach $loop (@{$ctrl->GetMissNumArgs})
    {
      #Create a new paragraph
      push @{$para->{content}}, ["Name of test", $loop->GetName];
    }
	push @{$chapter->{content}}, $para;
  }
  $report->AddChapter($chapter);

  ##################################################################################################
  #Create list of all tests had no number of return values
  ##################################################################################################
  $chapter  = {
                title   =>  'List of all tests that were missing the number of return values. '.
                            '(Number of arguments was set to '.
                            etc_constants->RETVAL_DEFAULT .
                            ')',
                content =>  [],
              };

  if($ctrl->CntMissNumRetVal == 0)
  {
    #Create a new paragraph
    push @{$chapter->{content}}, {
                                    type    =>  'para',
                                    width   =>  '100',
                                    content =>  'No tests have a missing number of return values',
                                 };
  }
  else
  {
    foreach $loop (@{$ctrl->GetMissNumRetVals})
    {
      $para = {
                type      =>  'table',
                colwidths =>  [30,70],
                border    =>  0,
                separator =>  ":",
                content   =>  [],
              };
      push @{$para->{content}}, ["Name of test", $loop->GetName];
      push @{$chapter->{content}}, $para;
    }
  }
  $report->AddChapter($chapter);


  ##################################################################################################
  #Create list of all tests had no size for the return value buffer
  ##################################################################################################
  $chapter  = {
                title   =>  'List of all tests that were missing the ' .
                            'total size of the return value buffer.',
                content =>  [],
              };

  if($ctrl->CntMissRetValSize == 0)
  {
    push  @{$chapter->{content}}, {
                                    type    =>  'para',
                                    width   =>  100,
                                    content =>  'No tests have missed the size of the return ' .
                                                'value buffer',
                                  };
  }
  else
  {
    foreach $loop (@{$ctrl->GetMissRetValSize})
    {
      #Create a new paragraph
      $para = {
                type      =>  'table',
                colwidths =>  [50,50],
                border    =>  0,
                separator =>  ":",
                content   =>  [],
              };
      push  @{$para->{content}},  ["Name of test", $loop->GetName],
                                  ["Size of return value buffer was set to", $loop->GetSizeRetVal];
      push @{$chapter->{content}}, $para;
    }
  }
  $report->AddChapter($chapter);

  ##################################################################################################
  #Create list of all double declared ETC_FUNCTIONS
  ##################################################################################################
  $chapter  = {
                title   =>  'List of all double declared engine test callback functions.',
                content =>  [],
              };

  $cnt = 0;

  foreach $loop (keys %DblDecl_h )
  {
      if ($DblDecl_h{$loop} == 2)
      {
      $cnt = $cnt+1;
      }
  }

  if($cnt == 0)
  {
    push  @{$chapter->{content}}, {
                                    type    =>  'para',
                                    width   =>  100,
                                    content =>  'No double declared ETC functions ',
                                  };
  }
  else
  {
  #Create a new paragraph
  $para = {
            type      =>  'table',
            colwidths =>  [30,70],
            border    =>  0,
            separator =>  ":",
            content   =>  [],
          };

  foreach $loop (sort keys %DblDecl_h )
  {
      if ($DblDecl_h{$loop} == 2)
      {
        push @{$para->{content}},   ["Name of function", $loop];
      }
  }
  push @{$chapter->{content}}, $para;

  }
  $report->AddChapter($chapter);

  ##################################################################################################
  #Create list of all Abort Reasons
  ##################################################################################################
  my $loopAbort;

  $chapter  = {
                title   =>  'List of all abort reasons',
                id      =>  'VCAR',
                content =>  [],
              };

  #Create paragraph for value coded abort reasons
  $temp1  = {
              type      =>  "TABLE",
              title     =>  "Value coded abort reasons",
              colwidths =>  [30,70],
              border    =>  0,
              nobreak   =>  [0,1],
              separator =>  ":",
              content   =>  [],
            };
  #Create the list of default reasons
  foreach my $reason (@{$ctrl->Abort_GetDefaultValueReasons()})
  {
        push @{$temp1->{content}},   ["Abort reason value", $reason->{VALUE} ];
        push @{$temp1->{content}},   ["Name", $reason->{SHORTNAME}];
        push @{$temp1->{content}},   ["Description", $reason->{LONGNAME}];
        push @{$temp1->{content}},   ["Configured in file", "Default reason provided by ETC"];
        push @{$temp1->{content}},   [" ",  ""];
  }
  #Add all configured reasons
  foreach $loop (@{$ctrl->Abort_GetAllReasonsValue})
  {
        push @{$temp1->{content}},   ["Abort reason value", ( $loop->{VALUE} +
                                                              etc_constants->ABORT_OFFSET)];
        push @{$temp1->{content}},   ["Name", $loop->{SHORTNAME}];
        push @{$temp1->{content}},   ["Description", $loop->{LONGNAME}];
        push @{$temp1->{content}},   ["Configured in file", $loop->{FILE}];
        push @{$temp1->{content}},   [" ",  ""];
  }

  push @{$chapter->{content}}, $temp1;
  $report->AddChapter($chapter);

  ##################################################################################################
  #Create list of all erroneous Abort Reasons
  ##################################################################################################
  $chapter  = {
                title   =>  'List of all erroneous abort reasons',
                id      =>  'VCAR_Err',
                content =>  [],
              };

  #Create paragraph for value coded abort reasons
  $temp1  = {
              type      =>  "TABLE",
              title     =>  "Value coded erroneous abort reasons",
              colwidths =>  [30,70],
              border    =>  0,
              nobreak   =>  [0,1],
              separator =>  ":",
              content   =>  [],
            };


  foreach $loop (@{$ctrl->Abort_GetListOfErrorsValue})
  {
        push @{$temp1->{content}},   ["Name",         $loop->{SHORTNAME}];
        push @{$temp1->{content}},   ["Description",    $loop->{LONGNAME}];
        push @{$temp1->{content}},   ["Reason", $loop->{REASON}];
        push @{$temp1->{content}},   ["Configured in file", $loop->{FILE}];
        push @{$temp1->{content}},   [" ",  ""];
  }
  push @{$chapter->{content}}, $temp1;

  #Create paragraph for value coded abort reasons
  $temp1  = {
              type      =>  "TABLE",
              title     =>  "Bit coded erroneous abort reasons",
              colwidths =>  [30,70],
              border    =>  0,
              nobreak   =>  [0,1],
              separator =>  ":",
              content   =>  [],
            };

    foreach $loop1 (@{$ctrl->Abort_GetErrorsBit()})
    {

          push @{$temp1->{content}},   ["Bit position",       $loop1->{BITPOS}];
          push @{$temp1->{content}},   ["Description",        $loop1->{DESC}];
          push @{$temp1->{content}},   ["Reason",             $loop1->{REASON}];
          push @{$temp1->{content}},   ["Configured in file", $loop1->{FILE}];
          push @{$temp1->{content}},   ["Assigned to test",   $loop1->{TEST}];
          push @{$temp1->{content}},   [" ",  ""];
    }
  push @{$chapter->{content}}, $temp1;

  $report->AddChapter($chapter);

  ##################################################################################################
  #Create list of all Abort Reasons with warnings
  ##################################################################################################
  $chapter  = {
                title   =>  'List of all abort reasons with warnings',
                id      =>  'VCAR_Warn',
                content =>  [],
              };

  #Create a new paragraph
  $para = {
            type      =>  'TABLE',
            title     =>  "Warnings for value coded abort reasons",
            colwidths =>  [30,70],
            border    =>  0,
            separator =>  ":",
            content   =>  [],
          };


  foreach $loop (@{$ctrl->Abort_GetWarningsValue})
  {
        push @{$para->{content}},   ["Name",        $loop->{SHORTNAME}];
        push @{$para->{content}},   ["Reason",    $loop->{REASON}];
        push @{$para->{content}},   ["Description",     $loop->{LONGNAME}];
        push @{$para->{content}},   ["Configured in file",  $loop->{FILE}];
        push @{$para->{content}},   [" ",   ""];
  }

   push @{$chapter->{content}}, $para;

  $report->AddChapter($chapter);

  ##################################################################################################
  # Create the locking matrix in graphical form
  ##################################################################################################
  $chapter  = {
                title   =>  'Locking matrix',
                content =>  [],
              };
  $para = {
            type    =>  'PARA',
            width   =>  '100',
            content =>  '',
          };

  #Get the maximum ID of all tests...
  $maxID = $ctrl->GetMaxID();

  #Get the list of all tests...
  $testList = $ctrl->GetTestByIDList();


  #We don't need the default test in this list...
  delete($testList->{0});

  #A short comment about the content of the locking matrix
  $string = "(Hint: a \"1\" in the locking matrix means that those two tests are locked and " .
            "can't run in parallel)\n\n";

  #Sort the test names for creating the matrix border
  foreach $loop (sort {$a <=> $b} keys %{$testList})
  {
    push @{$temp}, $loop;
    if(length($testList->{$loop}) > $max)
    {
      $max = length($testList->{$loop});
    }
  }

  foreach $loop (sort {$a <=> $b} keys %{$testList})
  {
    $testList->{$loop} .= " " x ($max - length($testList->{$loop}));
  }

  for ($loop = 0; $loop <= $max; $loop++)
  {
    $string .= " " x ($max + 3);
    foreach $loop1 (sort {$a <=> $b} keys %{$testList})
    {
      $string .=  substr($testList->{$loop1}, $max - $loop, 1) . " ";
    }
    $string .= "\n";
  }
  $string .=  "-" x ($max + 3 + ($maxID * 2)) . "\n";

  #Now, create the matrix itself
  for ($loop = 1; $loop <= $maxID; $loop++)
  {
    $lockList = $ctrl->GetLocksForTest($loop);
    if($lockList == {})
    {
      
      if($tempComBrkn_a[$loop] == 0)
   	  {
		  for($loop2 = 1; $loop2 <= $maxID; $loop2++)
		  {
			    if((($tempComBrkn_a[$loop] == $tempComBrkn_a[$loop2]) && $tempComBrkn_a[$loop]== 0))
				{
				 
				  $string .= "1";
				}
				else
				{

				  $string .= "0";
				
				}
		  }
		  
	  }   	   
      else
	  {
	  	#Empty locklist - no locking for this test...
        $string .=  $testList->{$loop} . " | " . "0" x ($loop -1) . "1" . "0" x ($maxID - $loop -1);
	  
	  }
      
    }
    else
    {
      $string .= $testList->{$loop} . " | ";
      for ($loop1 = 1; $loop1 <= $maxID; $loop1++)
      {
        if($loop1 == $loop || (($tempComBrkn_a[$loop] == $tempComBrkn_a[$loop1]) && $tempComBrkn_a[$loop]== 0))
        {
          $string .= "1 ";
        }
        elsif(exists($lockList->{$loop1}))
        {
          $string .= "1 ";
        }
        else
        {
          $string .= "0 ";
        }
      }
    }
    $string .= "\n";
  }
  $para->{content} = $string;
  push @{$chapter->{content}}, $para;
  $report->AddChapter($chapter);

  ##################################################################################################
  # Reporting the resources
  ##################################################################################################
  my  $sizeRetVal = $ctrl->GetSizeOfRetValBuf();
  my  $sizeArgBuf = $ctrl->GetSizeOfArgBuf();
  if($sizeRetVal < 1)
  {
    $sizeRetVal = 1;
  }
  if($sizeArgBuf < 1)
  {
    $sizeArgBuf = 1;
  }
  $chapter  = {
                title   =>  'Resource report',
                content =>  [
                              {
                                type      =>  'table',
                                colwidths =>  [80,20],
                                border    =>  0,
                                separator =>  ":",
                                content   =>  [
                                                [
                                                  "Reserved resources for the ETC return value buffer",
                                                  $sizeRetVal . " Bytes"
                                                ],
                                                [
                                                  "Reserved resources for the dyn. test argument buffer",
                                                  $sizeArgBuf . " Bytes"
                                                ],

                                              ],
                              },
                            ],
              };
  $report->AddChapter($chapter);

  ####################################################################################################
  # General informations
  ####################################################################################################
  $chapter =
  {
    title   =>  'General information',
    content =>  [],
  };
  $table  =
  {
    type      =>  'TABLE',
    colwidths =>  [100],
    border    =>  0,
    content   =>  [],
  };
  foreach $loop (@{$ctrl->GetReport()})
  {
    push @{$table->{content}}, [$loop];
  }
  push @{$chapter->{content}}, $table;
  $report->AddChapter($chapter);
  
  ####################################################################################################
  # Freeze Configuration
  ####################################################################################################
  $chapter =
  {
    title   =>  'Freeze Configuration: Not assignable freeze special data groups (missing main element)',
    content =>  [],
  };
            
  $table  =
  {
    type      =>  'TABLE',
    colwidths =>  [30,70],
    border    =>  0,
    separator =>  ':',
    content   =>  [],
  };
    foreach my $t (@{$ctrl->GetTestList})
    {
    	my $name = $t->GetName();
    }
    foreach my $fr (@{$aref_fr})
    {
        my $fr_name = $fr->{ETC_FREEZE_ELEMENT_NAME}->{content};
        my $count = 0;
        foreach my $t (@{$ctrl->GetTestList})
        {
            my $name = $t->GetName();
            if($fr_name eq $name)
	        {
	            $count++;
	        }
        }
        unless($count > 0)
        {
            push @{$table->{content}}, ["$fr_name", $fr->{FileRef}];
        }
  	
    }
  push @{$chapter->{content}}, $table;
  $report->AddChapter($chapter);
  
  #assigned
    $chapter =
    {
        title   =>  'Freeze Configuration: Assigned freeze special data groups',
        content =>  [],
    };
            
  $table  =
  {
    type      =>  'TABLE',
    colwidths =>  [30,70],
    border    =>  0,
    separator =>  ':',
    content   =>  [],
  };
    foreach my $t (@{$ctrl->GetTestList})
    {
        my $name = $t->GetName();
    }
    foreach my $fr (@{$aref_fr})
    {
        my $fr_name = $fr->{ETC_FREEZE_ELEMENT_NAME}->{content};
        my $count = 0;
        foreach my $t (@{$ctrl->GetTestList})
        {
            my $name = $t->GetName();
            if($fr_name eq $name)
            {
                $count++;
            }
        }
        if($count > 0)
        {
            push @{$table->{content}}, ["$fr_name", $fr->{FileRef}];
        }
    
    }
  push @{$chapter->{content}}, $table;
  $report->AddChapter($chapter);
  

  return $report->GetReport();
}



sub ReconvertPredefinedEntities
{
    # formal parameters
    my $textToConvert = $_[0];

    $$textToConvert =~ s{&}{&amp;}g;
    $$textToConvert =~ s{<}{&lt;}g;
    $$textToConvert =~ s{>}{&gt;}g;
    $$textToConvert =~ s{'}{&apos;}g;
    $$textToConvert =~ s{"}{&quot;}g;
}


#---------------------------------------------------------------------------------------------------
# anonymous function
#---------------------------------------------------------------------------------------------------
{
    1;
}
