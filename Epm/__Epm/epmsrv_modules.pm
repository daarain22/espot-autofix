package epmsrv_modules;
use strict;
use warnings;

####################################################################################################
# Central storage of all data relevant for other modules
# Add all new data here so that a central maintenance can be achieved
####################################################################################################
my  $modData  =
{
  # Module specific data, store all module relevant data of each module Epm is going to forward to
  port =>
  {
  	pbvarpostfix	=>	"PortConfigSet",
  	namespace		=>	"/AUTOSAR_Port/EcucModuleDefs",
  },
  gtm =>
  {
  	pbvarpostfix	=>	"rba_Gtm_Config",
  	namespace	=>	"/RB/RBA/rba_Gtm/EcucModuleDefs",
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
  },
  dma	=>
  {
  	pbvarpostfix		=>  "rba_Dma_Cfg",
  	namespace			=>	"/RB/RBA/rba_Dma/EcucModuleDefs",
  	prefix_chan			=>	"CH",
  	prefixes			=>	"rba_Dma_",
  	invalidid			=>	255,
  	sbmoddefault		=>	"SB0",
    sbmodprefix     =>  "SB",
  	trgsrc				=>
  	{
  		1				=>	"GTM_TIM0_IRQ0",	# Trigger source for first channel - we always want to trigger from TIM[0].Ch[0]
  		default			=>	undef,				# Default trigger source is undef, i.e. no trgsrc request at dma at all.
  	},

  }
};


####################################################################################################
# GetPBVarId
#   Returns the pure PBVar identifier from the conf-item
####################################################################################################
sub GetPBVarId
{
	shift @_ if(ref($_[0]) eq __PACKAGE__);
  return $modData->{lc($_[0])}{pbvarpostfix} . "_" . $_[1];
}

####################################################################################################
# GetNamespace
#   Returns the name space of each module required by conf_process when pushing to
####################################################################################################
sub GetNamespace
{
	shift @_ if(ref($_[0]) eq __PACKAGE__);
	return $modData->{$_[0]}{namespace};
}

####################################################################################################
# Gtm specific routines
####################################################################################################

  ####################################################################################################
  # Gtm_Prefix
  #   Returns the prefixes for Tim or Tom channels
  ####################################################################################################
  sub Gtm_Prefix
  {
   	shift @_ if(ref($_[0]) eq __PACKAGE__);
    return Gtm_Data("prefixes", $_[0]);
  }

  ####################################################################################################
  # Gtm_InvalidId
  #   Returns the invalid ID for either Tim or Tom channels
  ####################################################################################################
  sub Gtm_InvalidId
  {
  	shift @_ if(ref($_[0]) eq __PACKAGE__);
    return Gtm_Data("invalidid", $_[0]);
  }

  ####################################################################################################
  # Gtm_Data
  #   Returns a certain value from the gtm data storage
  ####################################################################################################
  sub Gtm_Data
  {
    my  ($type, $key) = @_;
    if(defined($modData->{gtm}{$type}{$key}))
    {
      return $modData->{gtm}{$type}{$key};
    }
    return "";
  }
####################################################################################################
# Dma specific routines
####################################################################################################

  ####################################################################################################
  # Dma_ChNumInvalid
  #   Returns the prefixes for Tim or Tom channels
  ####################################################################################################
	sub Dma_ChNumInvalid
	{
		return $modData->{dma}{invalidid};
	}

	sub Dma_SBMod
	{
		return $modData->{dma}{sbmoddefault};
	}

	sub Dma_SBModPrefix
	{
		return $modData->{dma}{sbmodprefix};
	}

	sub Dma_TrgSrcPerCh
	{
		shift @_ if(ref($_[0]) eq __PACKAGE__);

		if(defined($modData->{dma}{trgsrc}{$_[0]}))
		{
			return $modData->{dma}{trgsrc}{$_[0]};
		}
		else
		{
			return undef;
		}
	}
	sub Dma_ChPrefix
	{
		return $modData->{dma}{prefix_chan};
	}

1;
