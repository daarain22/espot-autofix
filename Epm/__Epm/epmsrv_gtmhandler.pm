package epmsrv_gtmhandler;
use strict;
use warnings;


my  $gtmData  =
{
  prefixes =>
  {
    "Tim" =>  "rba_Gtm_Tim_",
    "Tom" =>  "rba_Gtm_Tom_",
  },
  invalidid =>
  {
    "Tim" =>  "RBA_GTM_NUM_TIMIDS_E",
    "Tom" =>  "RBA_GTM_NUM_TOMIDS_E",
  },
  pbvarpostfix  =>  "rba_Gtm_Config",
};


my  $portData  =
{
  pbvarpostfix  =>  "PortConfigSet",
};

####################################################################################################
# GtmGetPBVarId
#   Returns the pure PBVar identifier from the conf-item
####################################################################################################
sub GtmGetPBVarId
{
	shift @_ if(ref($_[0]) eq __PACKAGE__);
	return $gtmData->{pbvarpostfix} . "_" . $_[0];
}

####################################################################################################
# GtmPrefix
#   Returns the prefixes for Tim or Tom channels
####################################################################################################
sub GtmPrefix
{
 	shift @_ if(ref($_[0]) eq __PACKAGE__);
  return GtmData("prefixes", $_[0]);
}

####################################################################################################
# GtmInvalidId
#   Returns the invalid ID for either Tim or Tom channels
####################################################################################################
sub GtmInvalidId
{
	shift @_ if(ref($_[0]) eq __PACKAGE__);
  return GtmData("invalidid", $_[0]);
}

sub GtmData
{
  my  ($type, $key) = @_;
  if(defined($gtmData->{$type}{$key}))
  {
    return $gtmData->{$type}{$key};
  }
  return "";
}


####################################################################################################
# PortGetPBVarId
#   Returns the PBVar identifier for the port module
####################################################################################################
sub PortGetPBVarId
{
	shift @_ if(ref($_[0]) eq __PACKAGE__);
	return $portData  ->{pbvarpostfix} . "_" . $_[0];
}
1;
