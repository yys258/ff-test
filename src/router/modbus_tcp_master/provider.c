#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <linux/if_ether.h>
#include <sys/sysinfo.h>
#include <time.h>
#include <unistd.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <errno.h>
#include <sys/ioctl.h>
#include <sys/termios.h>


// #ifdef CDEBUG
// #include <utils.h>
// #endif
#include <netdb.h>
static void get_provider_info_France(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 0:
		case 1:
		case 2:
			strcat(providerinfo, "France Telecom");
		break;
		case 5:
		case 6:
		case 7:
			strcat(providerinfo, "Globalstar Europ");
		break;
		case 10:
		case 11:
		case 13:
			strcat(providerinfo, "Vivendi");
		break;
		case 14:
			strcat(providerinfo, "RFF");
		break;
		case 15:
			strcat(providerinfo, "Iliad");
		break;
		case 20:
		case 21:
		case 88:
			strcat(providerinfo, "Bouygues Telecom");
		break;
		case 22:
			strcat(providerinfo, "Transatel");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}

static void get_provider_info_India(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 1:
		case 12:
		case 34:
		case 96:
			strcat(providerinfo, "Haryana");
		break;
		case 2:
		case 14:
		case 53:
			strcat(providerinfo, "Punjab");
		break;
		case 3:
		case 51:
		case 82:
			strcat(providerinfo, "Himachal Pradesh");
		break;
		case 4:
		case 10:
		case 11:
		case 68:
			strcat(providerinfo, "Delhi & NCR");
		break;
		case 5:
		case 24:
		case 57:
			strcat(providerinfo, "Gujarat");
		break;
		case 7:
		case 13:
		case 49:
		case 73:
			strcat(providerinfo, "Andhra Pradesh");
		break;
		case 9:
		case 29:
		case 38:
			strcat(providerinfo, "Assam");
		break;
		case 15:
		case 54:
		case 55:
		case 56:
		case 89:
			strcat(providerinfo, "Uttar Pradesh (East)");
		break;
		case 17:
		case 74:
		case 85:
			strcat(providerinfo, "West Bengal");
		break;
		case 19:
		case 46:
		case 72:
			strcat(providerinfo, "Kerala");
		break;
		case 20:
		case 21:
		case 69:
		case 92:
			strcat(providerinfo, "Mumbai");
		break;
		case 22:
		case 27:
		case 66:
		case 90:
			strcat(providerinfo, "Maharashtra & Goa");
		break;
		case 25:
			strcat(providerinfo, "Bihar");
		break;
		case 28:
		case 52:
		case 76:
			strcat(providerinfo, "Orissa");
		break;
		case 30:
		case 31:
		case 81:
		case 83:
		case 91:
			strcat(providerinfo, "Kolkata");
		break;
		case 36:
			strcat(providerinfo, "Bihar & Jharkhand");
		break;
		case 37:
		case 62:
			strcat(providerinfo, "Jammu & Kashmir");
		break;
		case 41:
		case 64:
		case 84:
			strcat(providerinfo, "Chennai");
		break;
		case 42:
			strcat(providerinfo, "Tamil Nadu");
		break;
		case 44:
		case 45:
		case 71:
		case 86:
			strcat(providerinfo, "Karnataka");
		break;
		case 58:
		case 67:
		case 78:
			strcat(providerinfo, "Madhya Pradesh & Chhattisgarh");
		break;
		case 59:
		case 60:
		case 87:
			strcat(providerinfo, "Rajasthan");
		break;
		case 80:
			strcat(providerinfo, "Bharat Sanchar Nigam Limited");
		break;
		case 88:
			strcat(providerinfo, "Vodafone Punjab");
		break;
		case 93:
			strcat(providerinfo, "Madhya Pradesh");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}

static void get_provider_info_India2(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 31:
		case 807:
			strcat(providerinfo, "Haryana");
		break;
		case 42:
		case 812:
			strcat(providerinfo, "Punjab");
		break;
		case 32:
		case 754:
			strcat(providerinfo, "Himachal Pradesh");
		break;
		case 5:
		case 800:
		case 844:
		case 913:
			strcat(providerinfo, "Delhi & NCR");
		break;
		case 44:
			strcat(providerinfo, "Tamil Nadu including Chennai");
		break;
		case 1:
		case 25:
		case 801:
		case 819:
		case 912:
			strcat(providerinfo, "Andhra Pradesh");
		break;
		case 26:
		case 56:
		case 751:
		case 824:
		case 845:
		case 855:
		case 875:
		case 881:
			strcat(providerinfo, "Assam");
		break;
		case 45:
			strcat(providerinfo, "[Uttar Pradesh (E)]");
		break;
		case 46:
			strcat(providerinfo, "[Uttar Pradesh (W) & Uttarkhand ]");
		break;
		case 47:
			strcat(providerinfo, "[West Bengal]");
		break;
		case 51:
		case 880:
			strcat(providerinfo, "West Bengal");
		break;
		case 35:
		case 809:
		case 821:
		case 917:
			strcat(providerinfo, "Kerala");
		break;
		case 39:
		case 799:
		case 805:
			strcat(providerinfo, "Mumbai");
		break;
		case 13:
		case 37:
		case 804:
			strcat(providerinfo, "Maharashtra & Goa");
		break;
		case 3:
			strcat(providerinfo, "Bihar");
		break;
		case 29:
			strcat(providerinfo, "Delhi");
		break;
		case 30:
		case 802:
		case 827:
		case 914:
		case 927:
			strcat(providerinfo, "Gujarat");
		break;
		case 41:
		case 753:
		case 850:
			strcat(providerinfo, "Orissa");
		break;
		case 36:
		case 822:
		case 848:
		case 864:
			strcat(providerinfo, "Kolkata");
		break;
		case 52:
		case 70:
		case 752:
			strcat(providerinfo, "Bihar & Jharkhand");
		break;
		case 9:
		case 33:
		case 55:
		case 750:
		case 846:
			strcat(providerinfo, "Jammu & Kashmir");
		break;
		case 4:
			strcat(providerinfo, "Chennai");
		break;
		case 10:
		case 34:
		case 803:
		case 820:
			strcat(providerinfo, "Karnataka");
		break;
		case 54:
		case 66:
		case 810:
		case 811:
		case 818:
			strcat(providerinfo, "Uttar Pradesh (East)");
		break;
		case 43:
		case 806:
			strcat(providerinfo, "Rajasthan");
		break;
		case 755:
			strcat(providerinfo, "North East");
		break;
		case 756:
			strcat(providerinfo, "Madhya Pradesh & Chhattisgarh");
		break;
		case 27:
			strcat(providerinfo, "Bihar/Jharkhand");
		break;
		case 38:
		case 808:
		case 834:
		case 865:
			strcat(providerinfo, "Madhya Pradesh");
		break;
		case 929:
			strcat(providerinfo, "Maharashtra");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_UnitedStatesofAmerica(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 53:
			strcat(providerinfo, "Virgin Mobile US");
		break;
		case 54:
			strcat(providerinfo, "Alltel US");
		break;
		case 66:
			strcat(providerinfo, "U.S. Cellular");
		break;
		case 4:
		case 5:
		case 12:
			strcat(providerinfo, "Verizon Wireless");
		break;
		case 10:
			strcat(providerinfo, "MCI");
		break;
		case 13:
			strcat(providerinfo, "MobileTel");
		break;
		case 14:
			strcat(providerinfo, "Testing");
		break;
		case 16:
			strcat(providerinfo, "Cricket Communications");
		break;
		case 17:
			strcat(providerinfo, "North Sight Communications Inc.");
		break;
		case 20:
			strcat(providerinfo, "Union Telephone Company");
		break;
		case 32:
			strcat(providerinfo, "IT&E Overseas, Inc");
		break;
		case 33:
			strcat(providerinfo, "Guam Telephone Authority");
		break;
		case 140:
			strcat(providerinfo, "GTA Wireless");
		break;
		case 370:
			strcat(providerinfo, "docomo Pacific");
		break;
		case 26:
		case 160:
		case 170:
		case 200:
		case 210:
		case 220:
		case 230:
		case 240:
		case 250:
		case 260:
		case 270:
		case 280:
		case 290:
		case 310:
		case 330:
		case 490:
		case 580:
		case 660:
		case 800:
			strcat(providerinfo, "T-Mobile");
		break;
		case 30:
			strcat(providerinfo, "Centennial Communications");
		break;
		case 34:
			strcat(providerinfo, "Airpeak");
		break;
		case 40:
			strcat(providerinfo, "Concho Cellular Telephone Co., Inc.");
		break;
		case 46:
			strcat(providerinfo, "TMP Corp");
		break;
		case 60:
			strcat(providerinfo, "Consolidated Telcom");
		break;
		case 70:
			strcat(providerinfo, "Highland Cellular");
		break;
		case 80:
			strcat(providerinfo, "Corr Wireless Communications LLC");
		break;
		case 90:
		case 150:
		case 380:
		case 410:
		case 560:
		case 680:
		case 980:
		case 990:
			strcat(providerinfo, "AT&T Mobility");
		break;
		case 100:
			strcat(providerinfo, "New Mexico RSA 4 East Ltd. Partnership");
		break;
		case 110:
			strcat(providerinfo, "PTI Pacifica Inc.");
		break;
		case 120:
			strcat(providerinfo, "Sprint");
		break;
		case 180:
			strcat(providerinfo, "West Central Wireless");
		break;
		case 190:
			strcat(providerinfo, "Alaska Wireless Communications, LLC");
		break;
		case 300:
			strcat(providerinfo, "Smart Call (Truphone)");
		break;
		case 311:
			strcat(providerinfo, "Farmers Wireless");
		break;
		case 320:
			strcat(providerinfo, "Smith Bagley, Inc.");
		break;
		case 340:
			strcat(providerinfo, "Westlink Communications");
		break;
		case 350:
			strcat(providerinfo, "Carolina Phone");
		break;
		case 390:
			strcat(providerinfo, "TX-11 Acquisition, LLC");
		break;
		case 400:
			strcat(providerinfo, "Wave Runner LLC (Guam)");
		break;
		case 420:
			strcat(providerinfo, "Cincinnati Bell Wireless");
		break;
		case 430:
			strcat(providerinfo, "Alaska Digitel");
		break;
		case 440:
			strcat(providerinfo, "Cellular One");
		break;
		case 450:
			strcat(providerinfo, "Viaero Wireless");
		break;
		case 460:
			strcat(providerinfo, "TMP Corporation");
		break;
		case 470:
			strcat(providerinfo, "nTelos");
		break;
		case 480:
			strcat(providerinfo, "Choice Phone");
		break;
		case 500:
			strcat(providerinfo, "Alltel");
		break;
		case 510:
			strcat(providerinfo, "Airtel Wireless");
		break;
		case 520:
			strcat(providerinfo, "VeriSign");
		break;
		case 530:
			strcat(providerinfo, "West Virginia Wireless");
		break;
		case 540:
			strcat(providerinfo, "Oklahoma Western Telephone Company");
		break;
		case 570:
			strcat(providerinfo, "MTPCS, LLC");
		break;
		case 590:
			strcat(providerinfo, "Alltel Communications Inc");
		break;
		case 610:
			strcat(providerinfo, "Elkhart Telephone Co.");
		break;
		case 620:
			strcat(providerinfo, "Coleman County Telecommunications");
		break;
		case 630:
			strcat(providerinfo, "Choice Wireless");
		break;
		case 640:
			strcat(providerinfo, "Airadigm Communications");
		break;
		case 650:
			strcat(providerinfo, "Jasper Wireless, inc");
		break;
		case 670:
			strcat(providerinfo, "Northstar");
		break;
		case 690:
			strcat(providerinfo, "Conestoga Wireless Company");
		break;
		case 730:
			strcat(providerinfo, "SeaMobile");
		break;
		case 740:
			strcat(providerinfo, "Convey Communications Inc.");
		break;
		case 760:
			strcat(providerinfo, "Panhandle Telecommunications Systems Inc.");
		break;
		case 770:
			strcat(providerinfo, "Iowa Wireless Services");
		break;
		case 780:
			strcat(providerinfo, "Airlink PCS");
		break;
		case 790:
			strcat(providerinfo, "PinPoint Communications");
		break;
		case 830:
			strcat(providerinfo, "Caprock Cellular");
		break;
		case 840:
			strcat(providerinfo, "Telecom North America Mobile, Inc.");
		break;
		case 850:
			strcat(providerinfo, "Aeris Communications, Inc.");
		break;
		case 870:
			strcat(providerinfo, "Kaplan Telephone Company");
		break;
		case 880:
			strcat(providerinfo, "Advantage Cellular Systems");
		break;
		case 890:
			strcat(providerinfo, "Rural Cellular Corporation");
		break;
		case 900:
			strcat(providerinfo, "Mid-Rivers Communications");
		break;
		case 910:
			strcat(providerinfo, "First Cellular of Southern Illinois");
		break;
		case 940:
			strcat(providerinfo, "Iris Wireless LLC");
		break;
		case 950:
			strcat(providerinfo, "Texas RSA 1 dba XIT Cellular");
		break;
		case 960:
			strcat(providerinfo, "Plateau Wireless");
		break;
		case 970:
			strcat(providerinfo, "Globalstar");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}

static void get_provider_info_UnitedStatesofAmerica2(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 0:
			strcat(providerinfo, "Mid-Tex Cellular");
		break;
		case 10:
			strcat(providerinfo, "Chariton Valley Communications");
		break;
		case 20:
			strcat(providerinfo, "Missouri RSA 5 Partnership");
		break;
		case 30:
			strcat(providerinfo, "Indigo Wireless");
		break;
		case 40:
			strcat(providerinfo, "Commnet Wireless");
		break;
		case 50:
			strcat(providerinfo, "Wikes Cellular");
		break;
		case 60:
			strcat(providerinfo, "Farmers Cellular Telephone");
		break;
		case 70:
			strcat(providerinfo, "Easterbrooke Cellular Corporation");
		break;
		case 80:
			strcat(providerinfo, "Pine Telephone Company");
		break;
		case 90:
			strcat(providerinfo, "Long Lines Wireless LLC");
		break;
		case 100:
		case 110:
			strcat(providerinfo, "High Plains Wireless");
		break;
		case 120:
			strcat(providerinfo, "Choice Phone");
		break;
		case 130:
			strcat(providerinfo, "Cell One Amarillo");
		break;
		case 140:
			strcat(providerinfo, "MBO Wireless");
		break;
		case 150:
			strcat(providerinfo, "Wilkes Cellular");
		break;
		case 160:
			strcat(providerinfo, "Endless Mountains Wireless");
		break;
		case 170:
			strcat(providerinfo, "Broadpoint Inc");
		break;
		case 180:
			strcat(providerinfo, "Cingular Wireless");
		break;
		case 190:
			strcat(providerinfo, "Cellular Properties");
		break;
		case 210:
			strcat(providerinfo, "Emery Telcom Wireless");
		break;
		case 220:
			strcat(providerinfo, "U.S. Cellular");
		break;
		case 230:
			strcat(providerinfo, "C Spire Wireless");
		break;
		case 250:
			strcat(providerinfo, "Wave Runner LLC");
		break;
		case 330:
			strcat(providerinfo, "Bug Tussel Wireless");
		break;
		case 480:
		case 481:
		case 482:
		case 483:
		case 484:
		case 485:
		case 486:
		case 487:
		case 488:
		case 489:
			strcat(providerinfo, "Verizon Wireless");
		break;
		case 660:
			strcat(providerinfo, "metroPCS");
		break;
		case 970:
			strcat(providerinfo, "Big River Broadband, LLC");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_UnitedStatesofAmerica3(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 100:
			strcat(providerinfo, "700 MHz Public Safety Broadband");
		break;
		default:
			strcat(providerinfo, "700 MHz Public Safety Broadband");
		break;
	}
}
static void get_provider_info_UnitedStatesofAmerica4(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 10:
			strcat(providerinfo, "Nextel Communications");
		break;
		case 11:
			strcat(providerinfo, "Southern Communications Services");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}

static void get_provider_info_International(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 1:
			strcat(providerinfo, "ICO Satellite Management");
		break;
		case 2:
			strcat(providerinfo, "Sense Communications International");
		break;
		case 3:
			strcat(providerinfo, "Iridium");
		break;
		case 4:
			strcat(providerinfo, "Globalstar");
		break;
		case 5:
			strcat(providerinfo, "Thuraya RMSS Network");
		break;
		case 6:
			strcat(providerinfo, "Thuraya Satellite Telecommunications Company");
		break;
		case 7:
			strcat(providerinfo, "Ellipso");
		break;
		case 8:
			strcat(providerinfo, " ");
		break;
		case 9:
			strcat(providerinfo, "Tele1 Europe");
		break;
		case 10:
			strcat(providerinfo, "ACeS");
		break;
		case 13:
			strcat(providerinfo, "Global Networks Switzerland Inc.");
		break;
		case 14:
			strcat(providerinfo, "AeroMobile AS");
		break;
		case 11:
			strcat(providerinfo, "Inmarsat");
		break;
		case 12:
			strcat(providerinfo, "Maritime Communications Partner AS");
		break;
		case 15:
			strcat(providerinfo, "OnAir Switzerland Sarl");
		break;
		case 16:
			strcat(providerinfo, "Jasper Systems");
		break;
		case 17:
			strcat(providerinfo, "Navitas");
		break;
		case 18:
			strcat(providerinfo, "AT&T Mobility");
		break;
		case 19:
			strcat(providerinfo, "Vodafone Malta Maritime");
		break;
		case 21:
			strcat(providerinfo, "Seanet Maritime Communications");
		break;
		case 23:
			strcat(providerinfo, "Beeline");
		break;
		case 24:
			strcat(providerinfo, "Voxbone");
		break;
		case 26:
			strcat(providerinfo, "Telecom Italia");
		break;
		case 28:
			strcat(providerinfo, "GDSP");
		break;
		case 29:
			strcat(providerinfo, "Telenor");
		break;
	/*	case 18f:
			strcat(providerinfo, "Vision of the Seas");
		break;*/
		case 32:
			strcat(providerinfo, "MegaFon");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}

static void get_provider_info_Poland(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 1:
			strcat(providerinfo, "Polkomtel S.A.");
		break;
		case 2:
		case 34:
			strcat(providerinfo, "Polska Telefonia Cyfrowa Sp. z o.o.");
		break;
		case 3:
		case 5:
			strcat(providerinfo, "Polska Telefonia Komorkowa Centertel Sp. z o.o.");
		break;
		case 4:
		case 15:
			strcat(providerinfo, "CenterNet S.A.");
		break;
		case 6:
		case 98:
			strcat(providerinfo, "P4 Sp. z o.o.");
		break;
		case 7:
			strcat(providerinfo, "Netia S.A.");
		break;
		case 8:
			strcat(providerinfo, "E-Telko Sp. z o.o.");
		break;
		case 9:
			strcat(providerinfo, "Lycamobile Sp. z o.o.");
		break;
		case 10:
		case 13:
		case 14:
			strcat(providerinfo, "Sferia S.A.");
		break;
		case 11:
			strcat(providerinfo, "Nordisk Polska Sp. z o.o.");
		break;
		case 12:
			strcat(providerinfo, "Cyfrowy Polsat S.A.");
		break;
		case 16:
			strcat(providerinfo, "Mobyland Sp. z o.o.");
		break;
		case 17:
			strcat(providerinfo, "Aero 2 Sp. z o.o.");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_Spain(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 1:
		case 6:
			strcat(providerinfo, "Vodafone Spain");
		break;
		case 3:
		case 9:
			strcat(providerinfo, "France Telecom Espana SA");
		break;
		case 4:
			strcat(providerinfo, "Xfera Moviles SA");
		break;
		case 5:
		case 7:
			strcat(providerinfo, "Telefonica Moviles Espana");
		break;
		case 8:
			strcat(providerinfo, "Euskaltel");
		break;
		case 15:
			strcat(providerinfo, "BT Group Espana Compania de Servicios Globales de Telecomunicaciones S.A.U.");
		break;
		case 16:
			strcat(providerinfo, "Telecable de Asturias S.A.U.");
		break;
		case 17:
			strcat(providerinfo, "R Cable y Telecomunicaciones Galicia S.A.");
		break;
		case 18:
			strcat(providerinfo, "Cableuropa S.A.U.");
		break;
		case 19:
			strcat(providerinfo, "E-PLUS Moviles Virtuales Espa?a S.L.U.");
		break;
		case 20:
			strcat(providerinfo, "Fonyou Telecom S.L.");
		break;
		case 21:
			strcat(providerinfo, "Jazz Telecom S.A.U.");
		break;
		case 22:
			strcat(providerinfo, "Best Spain Telecom");
		break;
		case 23:
			strcat(providerinfo, "Barablu Movil Espana");
		break;
		case 24:
			strcat(providerinfo, "Eroski M0vil Espana");
		break;
		case 25:
			strcat(providerinfo, "LycaMobile S.L.");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_Netherlands(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 1:
			strcat(providerinfo, "VastMobiel B.V.");
		break;
		case 2:
			strcat(providerinfo, "Tele2 Nederland B.V.");
		break;
		case 3:
			strcat(providerinfo, "Voiceworks B.V.");
		break;
		case 4:
			strcat(providerinfo, "Vodafone Libertel B.V.");
		break;
		case 5:
			strcat(providerinfo, "Elephant Talk Communications Premium Rate Services");
		break;
		case 6:
			strcat(providerinfo, "Mundio Mobile (Netherlands) Ltd");
		break;
		case 7:
			strcat(providerinfo, "Teleena (MVNE)");
		break;
		case 8:
		case 12:
			strcat(providerinfo, "KPN Mobile The Netherlands B.V.");
		break;
		case 9:
			strcat(providerinfo, "Lycamobile Netherlands Limited");
		break;
		case 10:
			strcat(providerinfo, "KPN B.V.");
		break;
		case 13:
			strcat(providerinfo, "Unica Installatietechniek B.V.");
		break;
		case 14:
			strcat(providerinfo, "6GMOBILE B.V.");
		break;
		case 15:
			strcat(providerinfo, "Ziggo B.V.");
		break;
		case 16:
		case 20:
			strcat(providerinfo, "T-Mobile Netherlands B.V");
		break;
		case 17:
			strcat(providerinfo, "Intercity Mobile Communications B.V");
		break;
		case 18:
			strcat(providerinfo, "UPC Nederland B.V.");
		break;
		case 19:
			strcat(providerinfo, "Mixe Communication Solutions B.V.");
		break;
		case 21:
			strcat(providerinfo, "ProRail B.V.");
		break;
		case 22:
			strcat(providerinfo, "Ministerie van Defensie");
		break;
		case 23:
			strcat(providerinfo, "ASPIDER Solutions Nederland B.V.");
		break;
		case 24:
			strcat(providerinfo, "Private Mobility Nederland B.V.");
		break;
		case 25:
			strcat(providerinfo, "CapX B.V.");
		break;
		case 26:
			strcat(providerinfo, "SpeakUp B.V.");
		break;
		case 27:
			strcat(providerinfo, "Breezz Nederland B.V.");
		break;
		case 28:
			strcat(providerinfo, "Lancelot B.V.");
		break;
		case 67:
			strcat(providerinfo, "RadioAccess B.V.");
		break;
		case 68:
			strcat(providerinfo, "Unify Group Holding B.V.");
		break;
		case 69:
			strcat(providerinfo, "KPN Mobile The Netherlands B.V.");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_RussianFederation(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 1:
			strcat(providerinfo, "Mobile TeleSystems");
		break;
		case 2:
			strcat(providerinfo, "MegaFon OJSC-previously known as North-West GSM");
		break;
		case 3:
			strcat(providerinfo, "Nizhegorodskaya Cellular Communications");
		break;
		case 4:
			strcat(providerinfo, "Sibchallenge");
		break;
		case 5:
			strcat(providerinfo, "Yeniseytelecom");
		break;
		case 6:
			strcat(providerinfo, "CJSC Saratov System of Cellular Communications");
		break;
		case 7:
			strcat(providerinfo, "Zao SMARTS");
		break;
		case 11:
			strcat(providerinfo, "Scartel");
		break;
		case 12:
			strcat(providerinfo, "Baykal Westcom/New Telephone Company/Far Eastern Cellular");
		break;
		case 9:
			strcat(providerinfo, "Khabarovsky Cellular Phone");
		break;
		case 10:
			strcat(providerinfo, "Dontelekom");
		break;
		case 13:
			strcat(providerinfo, "Kuban GSM");
		break;
		case 20:
			strcat(providerinfo, "Tele2");
		break;
		case 15:
			strcat(providerinfo, "SMARTS Ufa, SMARTS Uljanovsk");
		break;
		case 16:
			strcat(providerinfo, "New Telephone Company");
		break;
		case 17:
			strcat(providerinfo, "JSC Uralsvyazinform");
		break;
		case 23:
			strcat(providerinfo, "Mobicom-Novosibirsk");
		break;
		case 19:
			strcat(providerinfo, "INDIGO");
		break;
		case 28:
			strcat(providerinfo, "Beeline");
		break;
		case 35:
			strcat(providerinfo, "MOTIV");
		break;
		case 30:
			strcat(providerinfo, "Ostelecom");
		break;
		case 38:
			strcat(providerinfo, "Central Telecommunication Company");
		break;
		case 39:
			strcat(providerinfo, "Uralsvyazinform");
		break;
		case 44:
			strcat(providerinfo, "Stavtelesot/North Caucasian GSM");
		break;
		case 50:
			strcat(providerinfo, "Bezlimitno.ru");
		break;
		case 91:
			strcat(providerinfo, "Sonic Duo");
		break;
		case 92:
			strcat(providerinfo, "Primtelefon");
		break;
		case 99:
			strcat(providerinfo, "OJSC Vimpel-Communications");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}

static void get_provider_info_Sweden(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 1:
			strcat(providerinfo, "SwedenTeliaSonera");
		break;
		case 2:
			strcat(providerinfo, "Hutchison 3G");
		break;
		case 3:
			strcat(providerinfo, "Nordisk Mobiltelefon");
		break;
		case 4:
			strcat(providerinfo, "3G Infrastructure Services");
		break;
		case 5:
			strcat(providerinfo, "Svenska UMTS-Nat");
		break;
		case 6:
			strcat(providerinfo, "Telenor Sweden");
		break;
		case 7:
			strcat(providerinfo, "Tele2 Sweden");
		break;
		case 8:
		case 9:
			strcat(providerinfo, "Telenor Sweden");
		break;
		case 10:
			strcat(providerinfo, "Tele2");
		break;
		case 11:
			strcat(providerinfo, "Lindholmen Science Park");
		break;
		case 12:
			strcat(providerinfo, "Barablu Mobile Scandinavia");
		break;
		case 13:
			strcat(providerinfo, "Ventelo Sverige");
		break;
		case 14:
			strcat(providerinfo, "TDC Mobil");
		break;
		case 15:
			strcat(providerinfo, "Wireless Maingate Nordic");
		break;
		case 16:
			strcat(providerinfo, "42IT");
		break;
		case 17:
			strcat(providerinfo, "Gotalandsnatet");
		break;
		case 20:
			strcat(providerinfo, "Wireless Maingate Message Services");
		break;
		case 21:
			strcat(providerinfo, "Trafikverket (formerly Banverket)");
		break;
		case 24:
			strcat(providerinfo, "Net4Mobility");
		break;
		case 25:
			strcat(providerinfo, "DigiTelMobile");
		break;
		case 26:
			strcat(providerinfo, "Beepsend");
		break;
		case 33:
			strcat(providerinfo, "Mobile Arts AB");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_Japan(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 0:
			strcat(providerinfo, "EMOBILE Limited");
		break;
		case 1:
		case 12:
		case 13:
		case 15:
		case 16:
		case 17:
		case 21:
		case 29:
		case 30:
		case 32:
			strcat(providerinfo, "NTT docomo");
		break;
		case 36:
		case 37:
		case 38:
		case 39:
		case 49:
		case 63:
		case 64:
		case 66:
		case 69:
		case 99:
			strcat(providerinfo, "NTT DoCoMo");
		break;
		case 2:
		case 35:
		case 58:
		case 60:
			strcat(providerinfo, "NTT DoCoMo-Kansai");
		break;
		case 9:
		case 10:
		case 22:
		case 31:
			strcat(providerinfo, "NTT docomo-Kansai");
		break;
		case 3:
		case 19:
			strcat(providerinfo, "NTT DoCoMo-Hokuriku");
		break;
		case 4:
		case 6:
		case 20:
		case 40:
		case 41:
		case 42:
		case 43:
		case 44:
		case 45:
		case 46:
		case 47:
		case 48:
		case 90:
		case 92:
		case 93:
		case 94:
		case 95:
		case 96:
		case 97:
		case 98:
			strcat(providerinfo, "SoftBank Mobile Corp");
		break;
		case 7:
		case 8:
		case 50:
		case 51:
		case 52:
		case 53:
		case 54:
		case 55:
		case 56:
		case 70:
		case 71:
		case 72:
		case 73:
		case 74:
		case 75:
		case 76:
		case 77:
		case 79:
		case 88:
		case 89:
			strcat(providerinfo, "KDDI Corporation");
		break;
		case 11:
		case 18:
		case 23:
		case 33:
			strcat(providerinfo, "NTT docomo-Tokai");
		break;
		case 14:
		case 27:
			strcat(providerinfo, "NTT docomo-Tohoku");
		break;
		case 67:
			strcat(providerinfo, "NTT DoCoMo-Tohoku");
		break;
		case 24:
			strcat(providerinfo, "NTT docomo-Chugoku");
		break;
		case 87:
			strcat(providerinfo, "NTT DoCoMo-Chugoku");
		break;
		case 25:
			strcat(providerinfo, "NTT docomo-Hokkaido");
		break;
		case 26:
		case 34:
			strcat(providerinfo, "NTT docomo-Kyushu");
		break;
		case 62:
		case 68:
			strcat(providerinfo, "NTT DoCoMo-Kyushu");
		break;
		case 28:
			strcat(providerinfo, "NTT docomo-Shikoku");
		break;
		case 65:
			strcat(providerinfo, "NTT DoCoMo-Shikoku");
		break;
		case 78:
			strcat(providerinfo, "Okinawa Cellular Telephone");
		break;
		case 80:
		case 81:
		case 83:
		case 85:
		case 86:
			strcat(providerinfo, "TU-KA Cellular Tokyo");
		break;
		case 82:
		case 84:
			strcat(providerinfo, "TU-KA Phone Kansai");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}

static void get_provider_info_Australia(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 1:
			strcat(providerinfo, "Telstra Corporation Limited");
		break;
		case 10:
			strcat(providerinfo, "Norfolk Telecom");
		break;
		case 2:
		case 90:
			strcat(providerinfo, "Singtel Optus Proprietary Limited");
		break;
		case 3:
		case 6:
		case 12:
		case 38:
			strcat(providerinfo, "Vodafone Hutchison Australia Proprietary Ltd.");
		break;
		case 4:
			strcat(providerinfo, "Department of Defence");
		break;
		case 5:
			strcat(providerinfo, "Ozitel");
		break;
		case 8:
		case 99:
			strcat(providerinfo, "One.Tel Limited");
		break;
		case 9:
			strcat(providerinfo, "Airnet");
		break;
		case 13:
			strcat(providerinfo, "Rail Corporation New South Wales");
		break;
		case 14:
			strcat(providerinfo, "Telecom New Zealand");
		break;
		case 15:
			strcat(providerinfo, "3GIS");
		break;
		case 16:
			strcat(providerinfo, "Victorian Rail Track");
		break;
		case 21:
			strcat(providerinfo, "TPG Telecom Limited");
		break;
		case 24:
			strcat(providerinfo, "Advance Communications Technologies Pty. Ltd.");
		break;
		case 62:
		case 68:
			strcat(providerinfo, "National Broadband Network Co.");
		break;
		case 71:
		case 72:
			strcat(providerinfo, "Telstra Corporation Limited");
		break;
		case 88:
			strcat(providerinfo, "Localstar Holding Pty. Ltd.");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}

static void get_provider_info_Canada(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 220:
			strcat(providerinfo, "Koodo Mobility and Telus Mobility");
		break;
		case 221:
		case 360:
		case 361:
		case 653:
		case 657:
			strcat(providerinfo, "Telus Mobility");
		break;
		case 270:
			strcat(providerinfo, "EastLink");
		break;
		case 290:
			strcat(providerinfo, "Airtel Wireless");
		break;
		case 320:
			strcat(providerinfo, "DAVE Wireless");
		break;
		case 350:
			strcat(providerinfo, "FIRST Networks Operations");
		break;
		case 370:
			strcat(providerinfo, "Fido Solutions (Rogers Wireless)");
		break;
		case 380:
			strcat(providerinfo, "Dryden Mobility");
		break;
		case 490:
			strcat(providerinfo, "Globalive Communications");
		break;
		case 500:
		case 510:
			strcat(providerinfo, "Videotron");
		break;
		case 610:
		case 640:
			strcat(providerinfo, "Bell Mobility");
		break;
		case 620:
			strcat(providerinfo, "ICE Wireless");
		break;
		case 652:
			strcat(providerinfo, "BC Tel Mobility (Telus)");
		break;
		case 655:
		case 660:
			strcat(providerinfo, "MTS Mobility");
		break;
		case 656:
			strcat(providerinfo, "Thunder Bay Telephone Mobility");
		break;
		case 680:
			strcat(providerinfo, "SaskTel Mobility");
		break;
		case 701:
			strcat(providerinfo, "MB Tel Mobility");
		break;
		case 702:
			strcat(providerinfo, "MT&T Mobility (Aliant)");
		break;
		case 703:
			strcat(providerinfo, "New Tel Mobility (Aliant)");
		break;
		case 710:
			strcat(providerinfo, "Globalstar");
		break;
		case 720:
			strcat(providerinfo, "Rogers Communications");
		break;
		case 780:
			strcat(providerinfo, "SaskTel Mobility");
		break;
		case 880:
			strcat(providerinfo, "Shared Telus, Bell, and SaskTel");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}

static void get_provider_info_Germany(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 1:
		case 6:
			strcat(providerinfo, "T-Mobile Deutschland GmbH");
		break;
		case 2:
			strcat(providerinfo, "Vodafone D2 GmbH");
		break;
		case 3:
			strcat(providerinfo, "E-Plus Mobilfunk");
		break;
		case 4:
		case 9:
			strcat(providerinfo, "Vodafone");
		break;
		case 5:
			strcat(providerinfo, "E-Plus Mobilfunk");
		break;
		case 7:
		case 8:
		case 11:
			strcat(providerinfo, "O2 (Germany) GmbH & Co. OHG");
		break;
		case 10:
			strcat(providerinfo, "Arcor AG & Co");
		break;
		case 12:
			strcat(providerinfo, "Dolphin Telecom");
		break;
		case 13:
			strcat(providerinfo, "Mobilcom Multimedia");
		break;
		case 14:
			strcat(providerinfo, "Group 3G UMTS");
		break;
		case 15:
			strcat(providerinfo, "Airdata");
		break;
		case 16:
			strcat(providerinfo, "Telogic ex. Vistream");
		break;
		case 42:
			strcat(providerinfo, "Chaos Computer Club");
		break;
		case 43:
			strcat(providerinfo, "Lycamobile");
		break;
		case 60:
			strcat(providerinfo, "DB Telematik");
		break;
		case 76:
			strcat(providerinfo, "Siemens AG");
		break;
		case 77:
			strcat(providerinfo, "E-Plus");
		break;
		case 92:
			strcat(providerinfo, "Nash Technologies");
		break;
		case 901:
			strcat(providerinfo, "Debitel");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}

static void get_provider_info_UnitedKingdom(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 0:
		case 76:
			strcat(providerinfo, "BT Group");
		break;
		case 1:
			strcat(providerinfo, "Mundio Mobile Limited");
		break;
		case 2:
		case 10:
		case 11:
			strcat(providerinfo, "Telefoica Europe");
		break;
		case 3:
			strcat(providerinfo, "Jersey Airtel Limited");
		break;
		case 4:
			strcat(providerinfo, "FMS Solutions Ltd");
		break;
		case 5:
			strcat(providerinfo, "COLT Mobile Telecommunications Limited");
		break;
		case 6:
			strcat(providerinfo, "Internet Computer Bureau Limited");
		break;
		case 7:
			strcat(providerinfo, "Cable & Wireless UK");
		break;
		case 8:
			strcat(providerinfo, "OnePhone (UK) Ltd");
		break;
		case 9:
			strcat(providerinfo, "Tismi BV");
		break;
		case 12:
		case 13:
			strcat(providerinfo, "Network Rail Infrastructure Ltd");
		break;
		case 14:
			strcat(providerinfo, "Hay Systems Ltd");
		break;
		case 15:
			strcat(providerinfo, "Vodafone");
		break;
		case 16:
			strcat(providerinfo, "TalkTalk Communications Limited");
		break;
		case 17:
			strcat(providerinfo, "FleXtel Limited");
		break;
		case 18:
			strcat(providerinfo, "Cloud9");
		break;
		case 19:
			strcat(providerinfo, "Teleware plc");
		break;
		case 20:
			strcat(providerinfo, "Hutchison 3G UK Ltd");
		break;
		case 22:
			strcat(providerinfo, "Routo Telecommunications Limited");
		break;
		case 24:
			strcat(providerinfo, "Stour Marine");
		break;
		case 25:
			strcat(providerinfo, "Truphone");
		break;
		case 30:
		case 33:
		case 34:
			strcat(providerinfo, "Everything Everywhere Limited (TM)");
		break;
		case 31:
		case 32:
			strcat(providerinfo, "Virgin Mobile");
		break;
		case 35:
			strcat(providerinfo, "JSC Ingenium (UK) Limited");
		break;
		case 36:
			strcat(providerinfo, "Cable and Wireless Isle of Man Limited");
		break;
		case 37:
			strcat(providerinfo, "Synectiv Ltd");
		break;
		case 50:
			strcat(providerinfo, "Jersey Telecom");
		break;
		case 51:
			strcat(providerinfo, "UK Broadband Limited");
		break;
		case 55:
			strcat(providerinfo, "Cable & Wireless Guernsey / Sure Mobile (Jersey)");
		break;
		case 58:
			strcat(providerinfo, "Manx Telecom");
		break;
		case 78:
			strcat(providerinfo, "Airwave (communications network)");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_UnitedKingdom2(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 0:
			strcat(providerinfo, "Mundio Mobile Limited");
		break;
		case 1:
		case 2:
			strcat(providerinfo, "Everything Everywhere Limited (TM)");
		break;
		case 77:
			strcat(providerinfo, "BT Group");
		break;
		case 91:
			strcat(providerinfo, "Vodafone United Kingdom");
		break;
		case 92:
			strcat(providerinfo, "Cable & Wireless UK");
		break;
		case 94:
			strcat(providerinfo, "Hutchison 3G UK Ltd");
		break;
		case 95:
			strcat(providerinfo, "Network Rail Infrastructure Limited");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_Austria(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 1:
		case 9:
		case 11:
			strcat(providerinfo, "A1 Telekom Austria");
		break;
		case 3:
		case 7:
			strcat(providerinfo, "T-Mobile Austria");
		break;
		case 5:
			strcat(providerinfo, "Orange Austria");
		break;
		case 10:
		case 14:
			strcat(providerinfo, "Hutchison 3G");
		break;
		case 12:
			strcat(providerinfo, "yesss");
		break;
		case 15:
			strcat(providerinfo, "Barablu Mobile Ltd.");
		break;
		case 91:
			strcat(providerinfo, "OBB");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_Finland(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 3:
		case 12:
			strcat(providerinfo, "DNA Oy");
		break;
		case 5:
		case 21:
			strcat(providerinfo, "Elisa Oyj");
		break;
		case 7:
			strcat(providerinfo, "Nokia Test Network");
		break;
		case 10:
			strcat(providerinfo, "TDC Oy");
		break;
		case 11:
			strcat(providerinfo, "Suomen Erillisverkot Oy");
		break;
		case 14:
			strcat(providerinfo, "Alands Mobiltelefon");
		break;
		case 15:
			strcat(providerinfo, "Samk student network");
		break;
		case 29:
			strcat(providerinfo, "Scnl Truphone");
		break;
		case 91:
			strcat(providerinfo, "TeliaSonera Finland Oyj");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_Indonesia(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 0:
			strcat(providerinfo, "PT Pasifik Satelit Nusantara (ACeS)");
		break;
		case 1:
		case 21:
			strcat(providerinfo, "PT Indonesian Satellite Corporation Tbk(INDOSAT)");
		break;
		case 3:
			strcat(providerinfo, "PT Indosat Tbk");
		break;
		case 7:
			strcat(providerinfo, "PT Telkom");
		break;
		case 8:
			strcat(providerinfo, "PT Natrindo Telepon Seluler");
		break;
		case 9:
			strcat(providerinfo, "PT Smart Telecom");
		break;
		case 10:
			strcat(providerinfo, "PT Telekomunikasi Selula");
		break;
		case 11:
			strcat(providerinfo, "PT XL Axiata Tbk");
		break;
		case 20:
			strcat(providerinfo, "PT Telkom Indonesia Tbk");
		break;
		case 27:
			strcat(providerinfo, "PT Sampoerna Telekomunikasi Indonesia");
		break;
		case 28:
			strcat(providerinfo, "PT Mobile-8 Telecom");
		break;
		case 89:
			strcat(providerinfo, "PT Hutchison CP Telecommunications");
		break;
		case 99:
			strcat(providerinfo, "PT Bakrie Telecom");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}

static void get_provider_info_Switzerland(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 1:
			strcat(providerinfo, "Swisscom Ltd");
		break;
		case 2:
			strcat(providerinfo, "Sunrise Communications AG");
		break;
		case 3:
			strcat(providerinfo, "Orange Communications SA");
		break;
		case 5:
			strcat(providerinfo, "Togewanet AG (Comfone)");
		break;
		case 6:
			strcat(providerinfo, "SBB AG");
		break;
		case 7:
			strcat(providerinfo, "IN&Phone SA");
		break;
		case 8:
			strcat(providerinfo, "Tele2 Telecommunications AG");
		break;
		case 50:
			strcat(providerinfo, "3G Mobile AG");
		break;
		case 51:
			strcat(providerinfo, "BebbiCell AG");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_Iran(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 11:
			strcat(providerinfo, "Mobile Communications Company of Iran");
		break;
		case 14:
			strcat(providerinfo, "KFZO");
		break;
		case 19:
			strcat(providerinfo, "Mobile Telecommunications Company of Esfahan");
		break;
		case 32:
			strcat(providerinfo, "Rafsanjan Industrial Complex");
		break;
		case 35:
			strcat(providerinfo, "Irancell Telecommunications Services Company");
		break;
		case 70:
			strcat(providerinfo, "Telephone Communications Company of Iran");
		break;
		case 93:
			strcat(providerinfo, "Iraphone");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_Iraq(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 62:
			strcat(providerinfo, "Itisaluna Wireless CO.");
		break;
		case 5:
			strcat(providerinfo, "Asia Cell Telecommunications Company");
		break;
		case 20:
		case 30:
			strcat(providerinfo, "Zain Iraq");
		break;
		case 40:
			strcat(providerinfo, "Korek Telecom Ltd");
		break;
		case 45:
			strcat(providerinfo, "Mobitel Co. Ltd.");
		break;
		case 92:
			strcat(providerinfo, "Omnnea Wireless");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_Ireland(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 1:
			strcat(providerinfo, "Vodafone Ireland");
		break;
		case 2:
			strcat(providerinfo, "O2 Ireland");
		break;
		case 3:
			strcat(providerinfo, "Meteor Mobile Communications");
		break;
		case 4:
			strcat(providerinfo, "Access Telecom");
		break;
		case 5:
			strcat(providerinfo, "Hutchison 3G Ireland limited");
		break;
		case 7:
			strcat(providerinfo, "Eircom Mobile");
		break;
		case 9:
			strcat(providerinfo, "Clever Communications");
		break;
		case 11:
			strcat(providerinfo, "Liffey Telecom");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_Israel(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 1:
			strcat(providerinfo, "Partner Communications Company Ltd");
		break;
		case 2:
			strcat(providerinfo, "Cellcom");
		break;
		case 3:
			strcat(providerinfo, "Rami Levy Hashikma Marketing");
		break;
		case 5:
			strcat(providerinfo, "Palestine Cellular Communications, Ltd.");
		break;
		case 6:
			strcat(providerinfo, "Wataniya Palestine Mobile Telecommunications Company");
		break;
		case 7:
			strcat(providerinfo, "Hot Mobile");
		break;
		case 8:
			strcat(providerinfo, "Golan Telecom");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_Italy(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 1:
			strcat(providerinfo, "Telecom Italia SpA");
		break;
		case 2:
			strcat(providerinfo, "Elsacom");
		break;
		case 7:
			strcat(providerinfo, "Noverca");
		break;
		case 10:
			strcat(providerinfo, "Vodafone Omnitel N.V.");
		break;
		case 30:
			strcat(providerinfo, "Rete Ferroviaria Italiana");
		break;
		case 77:
			strcat(providerinfo, "IPSE 2000");
		break;
		case 88:
			strcat(providerinfo, "Wind Telecomunicazioni SpA");
		break;
		case 98:
			strcat(providerinfo, "Blu");
		break;
		case 99:
			strcat(providerinfo, "Hutchison 3G");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_IvoryCoast(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 1:
			strcat(providerinfo, "Cora de Comstar");
		break;
		case 2:
			strcat(providerinfo, "Moov");
		break;
		case 3:
			strcat(providerinfo, "Orange");
		break;
		case 4:
			strcat(providerinfo, "Comium Ivory Coast Inc");
		break;
		case 5:
			strcat(providerinfo, "MTN");
		break;
		case 6:
			strcat(providerinfo, "ORICEL");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_Panama(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 1:
			strcat(providerinfo, "Cable & Wireless Panama S.A.");
		break;
		case 2:
			strcat(providerinfo, "Telefonica Moviles Panama S.A, Bell South Corp. (BSC)");
		break;
		case 3:
			strcat(providerinfo, "America Movil");
		break;
		case 4:
			strcat(providerinfo, "Digicel Group");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_Paraguay(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 1:
			strcat(providerinfo, "Hola Paraguay S.A");
		break;
		case 2:
			strcat(providerinfo, "AMX Paraguay S.A.");
		break;
		case 4:
			strcat(providerinfo, "Telefonica Celular Del Paraguay S.A. (Telecel)");
		break;
		case 5:
			strcat(providerinfo, "Nucleo S.A(TIM)");
		break;
		case 6:
			strcat(providerinfo, "Copaco S.A.");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_Peru(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 6:
			strcat(providerinfo, "Telefonica Moviles Peru");
		break;
		case 7:
			strcat(providerinfo, "NII Holdings");
		break;
		case 10:
			strcat(providerinfo, "America Movil Peru");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_Philippines(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 1:
			strcat(providerinfo, "Globe Telecom via Innove Communications");
		break;
		case 2:
			strcat(providerinfo, "Globe Telecom");
		break;
		case 3:
			strcat(providerinfo, "PLDT via Smart Communications");
		break;
		case 5:
			strcat(providerinfo, "Digital Telecommunications Philippines");
		break;
		case 11:
			strcat(providerinfo, "PLDT via ACeS Philippines");
		break;
		case 18:
			strcat(providerinfo, "PLDT via Smart's Connectivity Unlimited Resources Enterprise");
		break;
		case 88:
			strcat(providerinfo, "Nextel");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}

static void get_provider_info_Armenia(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 1:
			strcat(providerinfo, "ArmenTel");
		break;
		case 5:
			strcat(providerinfo, "K Telecom CJSC");
		break;
		case 10:
			strcat(providerinfo, "Orange");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_PapuaNewGuinea(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 1:
			strcat(providerinfo, "Pacific Mobile Communications");
		break;
		case 3:
			strcat(providerinfo, "Digicel PNG");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}

static void get_provider_info_Greece(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 1:
			strcat(providerinfo, "COSMOTE-Mobile Telecommunications S.A.");
		break;
		case 5:
			strcat(providerinfo, "Vodafone Greece");
		break;
		case 9:
			strcat(providerinfo, "Wind Hellas Telecommunications S.A. (Q-Telecom)");
		break;
		case 10:
			strcat(providerinfo, "Wind Hellas Telecommunications S.A.");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_SouthAfrica(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 1:
			strcat(providerinfo, "Vodacom");
		break;
		case 2:
			strcat(providerinfo, "MTN");
		break;
		case 6:
			strcat(providerinfo, "Sentech");
		break;
		case 10:
			strcat(providerinfo, "MTN Group");
		break;
		case 11:
			strcat(providerinfo, "South African Police Service Gauteng");
		break;
		case 13:
			strcat(providerinfo, "Neotel");
		break;
		case 21:
			strcat(providerinfo, "Cape Town Metropolitan Council");
		break;
		case 30:
			strcat(providerinfo, "Bokamoso Consortium");
		break;
		case 31:
			strcat(providerinfo, "Karabo Telecoms (Pty) Ltd.");
		break;
		case 32:
			strcat(providerinfo, "Ilizwi Telecommunications");
		break;
		case 33:
			strcat(providerinfo, "Thinta Thinta Telecommunications");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_Denmark(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 1:
		case 10:
			strcat(providerinfo, "TDC A/S");
		break;
		case 2:
		case 77:
			strcat(providerinfo, "Telenor Denmark");
		break;
		case 3:
			strcat(providerinfo, "MIGway A/S");
		break;
		case 5:
			strcat(providerinfo, "ApS KBUS");
		break;
		case 6:
			strcat(providerinfo, "Hi3G Denmark ApS");
		break;
		case 7:
			strcat(providerinfo, "Barablu Mobile Ltd.");
		break;
		case 9:
		case 11:
			strcat(providerinfo, "Dansk Beredskabskommunikation A/S");
		break;
		case 12:
			strcat(providerinfo, "Lycamobile Denmark Ltd");
		break;
		case 20:
			strcat(providerinfo, "Telia");
		break;
		case 30:
			strcat(providerinfo, "Telia N?ttj?nster Norden AB");
		break;
		case 40:
			strcat(providerinfo, "Ericsson Danmark A/S");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}

static void get_provider_info_DemocraticRepublicoftheCongo(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 1:
			strcat(providerinfo, "Vodacom Congo RDC sprl");
		break;
		case 2:
			strcat(providerinfo, "Celtel Congo");
		break;
		case 4:
			strcat(providerinfo, "Cellco");
		break;
		case 5:
			strcat(providerinfo, "Supercell SPRL");
		break;
		case 10:
			strcat(providerinfo, "Libertis Telecom");
		break;
		case 86:
			strcat(providerinfo, "Congo-Chine Telecom s.a.r.l.");
		break;
		case 89:
			strcat(providerinfo, "OASIS SPRL");
		break;
		default:
			strcpy(providerinfo, "Africell RDC sprl");
		break;
	}
}
static void get_provider_info_Malaysia(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 1:
		case 11:
			strcat(providerinfo, "Telekom Malaysia Bhd");
		break;
		case 10:
		case 16:
			strcat(providerinfo, "DiGi Telecommunications");
		break;
		case 12:
			strcat(providerinfo, "Maxis Mobile Services SDN Berhad");
		break;
		case 13:
		case 19:
			strcat(providerinfo, "Celcom Axiata Berhad");
		break;
		case 14:
			strcat(providerinfo, "Telekom Malaysia Berhad for PSTN SMS");
		break;
		case 17:
			strcat(providerinfo, "Maxis Prepaid");
		break;
		case 18:
			strcat(providerinfo, "U Mobile Sdn Bhd");
		break;
		case 20:
			strcat(providerinfo, "Electcoms Wireless Sdn Bhd");
		break;
		case 150:
			strcat(providerinfo, "Tune Talk Sdn Bhd");
		break;
		case 151:
			strcat(providerinfo, "Baraka Telecom Sdn Bhd (MVNE)");
		break;
		case 152:
			strcat(providerinfo, "YTL Communications Sdn Bhd");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_Moldova(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 1:
			strcat(providerinfo, "Orange Moldova");
		break;
		case 2:
			strcat(providerinfo, "Moldcell");
		break;
		case 3:
			strcat(providerinfo, "Interdnestrcom/Moldtelecom");
		break;
		case 4:
			strcat(providerinfo, "Eventis Telecom");
		break;
		case 5:
		case 99:
			strcat(providerinfo, "Moldtelecom");
		break;
		default:
			strcpy(providerinfo, "Africell RDC sprl");
		break;
	}
}

static void get_provider_info_Cambodia(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 1:
			strcat(providerinfo, "CamGSM");
		break;
		case 2:
			strcat(providerinfo, "Telekom Malaysia International (Cambodia) Co. Ltd");
		break;
		case 3:
			strcat(providerinfo, "S Telecom");
		break;
		case 4:
			strcat(providerinfo, "Cambodia Advance Communications Co. Ltd");
		break;
		case 5:
			strcat(providerinfo, "APPLIFONE CO. LTD.");
		break;
		case 6:
			strcat(providerinfo, "Latelz Co., Ltd");
		break;
		case 18:
			strcat(providerinfo, "Camshin/Shinawatra");
		break;
		case 11:
			strcat(providerinfo, "Excell");
		break;
		case 9:
			strcat(providerinfo, "Sotelco Ltd.");
		break;
		case 8:
			strcat(providerinfo, "Viettel");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_Chile(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 1:
			strcat(providerinfo, "Entel PCS Telecomunicaciones S.A.");
		break;
		case 2:
			strcat(providerinfo, "Telefonica Movil de Chile");
		break;
		case 3:
			strcat(providerinfo, "Claro Chile S.A.");
		break;
		case 4:
			strcat(providerinfo, "Centennial Cayman Corp. Chile");
		break;
		case 8:
			strcat(providerinfo, "VTR S.A.");
		break;
		case 9:
			strcat(providerinfo, "Centennial Cayman Corp. Chile");
		break;
		case 10:
			strcat(providerinfo, "Entel Telefonia Movil S.A.");
		break;
		case 99:
			strcat(providerinfo, "WILL Telefonia");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_Norway(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 1:
			strcat(providerinfo, "Telenor");
		break;
		case 2:
			strcat(providerinfo, "NetCom GSM");
		break;
		case 3:
			strcat(providerinfo, "Teletopia");
		break;
		case 4:
		case 5:
			strcat(providerinfo, "Mobile Norway AS");
		break;
		case 6:
			strcat(providerinfo, "Nordisk Mobiltelefon");
		break;
		case 7:
			strcat(providerinfo, "Ventelo AS");
		break;
		case 8:
			strcat(providerinfo, "TDC Mobil AS");
		break;
		case 9:
			strcat(providerinfo, "Com4 AS");
		break;
		case 11:
			strcat(providerinfo, "SystemNet AS");
		break;
		case 20:
			strcat(providerinfo, "Jernbaneverket AS");
		break;
		case 23:
			strcat(providerinfo, "Lyca Mobile Ltd");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}

static void get_provider_info_Brazil(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 0:
		case 39:
			strcat(providerinfo, "NII Holdings, Inc.");
		break;
		case 2:
		case 3:
		case 4:
			strcat(providerinfo, "Telecom Italia Mobile");
		break;
		case 5:
			strcat(providerinfo, "Claro");
		break;
		case 6:
		case 10:
		case 11:
		case 23:
			strcat(providerinfo, "Vivo S.A.");
		break;
		case 55:
			strcat(providerinfo, "Sercomtel Celular");
		break;
		case 15:
		case 32:
		case 33:
		case 34:
			strcat(providerinfo, "CTBC Celular S.A.");
		break;
		case 16:
			strcat(providerinfo, "Brasil Telecom GSM");
		break;
		case 31:
			strcat(providerinfo, "TNL PCS");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}

static void get_provider_info_Argentina(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 10:
		case 70:
			strcat(providerinfo, "Telefonica Moviles Argentina SA");
		break;
		case 20:
			strcat(providerinfo, "NII Holdings");
		break;
		case 310:
		case 320:
		case 330:
			strcat(providerinfo, "AMX Argentina S.A");
		break;
		case 34:
		case 341:
		case 360:
			strcat(providerinfo, "Telecom Personal SA");
		break;
		case 350:
			strcat(providerinfo, "Hutchinson (PORT HABLE)");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_Pakistan(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 1:
			strcat(providerinfo, "Mobilink-PMCL");
		break;
		case 3:
			strcat(providerinfo, "Pakistan Telecommunication Mobile Ltd");
		break;
		case 4:
			strcat(providerinfo, "China Mobile");
		break;
		case 6:
			strcat(providerinfo, "Telenor Pakistan");
		break;
		case 7:
			strcat(providerinfo, "WaridTel");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_Palau(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 1:
			strcat(providerinfo, "Palau National Communications Corp.");
		break;
		case 80:
			strcat(providerinfo, "Palau Mobile Corporation");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_Qatar(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 1:
			strcat(providerinfo, "Qtel");
		break;
		case 2:
			strcat(providerinfo, "Vodafone Qatar");
		break;
		case 5:
			strcat(providerinfo, "Ministry of Interior");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_Romania(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 1:
			strcat(providerinfo, "Vodafone Romania");
		break;
		case 2:
			strcat(providerinfo, "Romtelecom");
		break;
		case 3:
		case 4:
		case 6:
		case 10:
			strcat(providerinfo, "Cosmote Romania");
		break;
		case 5:
			strcat(providerinfo, "RCS&RDS");
		break;
		case 11:
			strcat(providerinfo, "Enigma-System");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}

static void get_provider_info_Guadeloupe(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 1:
			strcat(providerinfo, "Orange Caraibe Mobiles");
		break;
		case 2:
			strcat(providerinfo, "Outremer Telecom");
		break;
		case 3:
			strcat(providerinfo, "Saint Martin et Saint Barthelemy Telcell Sarl");
		break;
		case 8:
			strcat(providerinfo, "Dauphin Telecom");
		break;
		case 20:
			strcat(providerinfo, "DIGICEL Antilles Francaise Guyane");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_Colombia(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 1:
			strcat(providerinfo, "Colombia Telecomunicaciones S.A.");
		break;
		case 2:
			strcat(providerinfo, "Edatel S.A.");
		break;
		case 101:
			strcat(providerinfo, "Comcel Colombia");
		break;
		case 102:
			strcat(providerinfo, "Bellsouth Colombia");
		break;
		case 103:
		case 111:
			strcat(providerinfo, "Colombia Movil");
		break;
		case 123:
			strcat(providerinfo, "Telefonica Moviles Colombia");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_CzechRepublic(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 1:
			strcat(providerinfo, "T-Mobile Czech Republic");
		break;
		case 2:
			strcat(providerinfo, "Telefonica Czech Republic");
		break;
		case 3:
		case 99:
			strcat(providerinfo, "Vodafone Czech Republic");
		break;
		case 4:
			strcat(providerinfo, "MobilKom, a. s.");
		break;
		case 5:
			strcat(providerinfo, "TRAVEL TELEKOMMUNIKATION, s.r.o.");
		break;
		case 6:
			strcat(providerinfo, "OSNO TELECOMUNICATION, s.r.o.");
		break;
		case 98:
			strcat(providerinfo, "Sprava zeleznicni dopravni cesty, s.o.");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_Iceland(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 1:
		case 8:
			strcat(providerinfo, "Iceland Telecom");
		break;
		case 2:
			strcat(providerinfo, "Og fjarskipti hf");
		break;
		case 3:
			strcat(providerinfo, "Vodafone Iceland");
		break;
		case 4:
			strcat(providerinfo, "IMC Island ehf");
		break;
		case 6:
			strcat(providerinfo, "Null niu ehf");
		break;
		case 7:
			strcat(providerinfo, "IceCell ehf");
		break;
		case 11:
			strcat(providerinfo, "Nova ehf");
		break;
		case 12:
			strcat(providerinfo, "Tal hf");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}


static void get_provider_info_Gibraltar(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 1:
			strcat(providerinfo, "Gibraltar");
		break;
		case 6:
			strcat(providerinfo, "CTS Gibraltar");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_Cameroon(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 1:
			strcat(providerinfo, "Mobile Telephone Network Cameroon Ltd");
		break;
		case 2:
			strcat(providerinfo, "Orange Cameroun S.A.");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_Oman(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 2:
			strcat(providerinfo, "Oman Telecommunications Company");
		break;
		case 3:
			strcat(providerinfo, "Omani Qatari Telecommunications Company SAOC");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}

static void get_provider_info_Angola(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 2:
			strcat(providerinfo, "UNITEL S.a.r.l.");
		break;
		case 4:
			strcat(providerinfo, "MOVICEL Telecommunications S.A.");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_Algeria(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 1:
			strcat(providerinfo, "ATM Mobilis");
		break;
		case 2:
			strcat(providerinfo, "Orascom Telecom Algerie Spa");
		break;
		case 3:
			strcat(providerinfo, "Wataniya Telecom Algerie");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_Croatia(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 1:
			strcat(providerinfo, "T-Mobile Croatia");
		break;
		case 2:
			strcat(providerinfo, "Tele2");
		break;
		case 10:
			strcat(providerinfo, "Vipnet");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_Cyprus(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 1:
			strcat(providerinfo, "Cyprus Telecommunications Auth");
		break;
		case 20:
			strcat(providerinfo, "PrimeTel PLC");
		break;
		case 10:
			strcat(providerinfo, "Areeba Ltd");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}

static void get_provider_info_RepublicoftheCongo(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 1:
			strcat(providerinfo, "Celtel Congo");
		break;
		case 10:
			strcat(providerinfo, "MTN CONGO S.A");
		break;
		case 7:
			strcat(providerinfo, "Warid Telecom");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_Andorra(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 3:
			strcat(providerinfo, "Servei De Tele. DAndorra");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_Comoros(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 1:
			strcat(providerinfo, "HURI-SNPT");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_Cuba(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 1:
			strcat(providerinfo, "Empresa de Telecomunicaciones de Cuba, SA");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}

static void get_provider_info_CookIslands(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 1:
			strcat(providerinfo, "Telecom Cook");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}

static void get_provider_info_AmericanSamoa(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 11:
			strcat(providerinfo, "Bluesky");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_Abkhazia(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 67:
			strcat(providerinfo, "Aquafon");
		break;
		case 88:
			strcat(providerinfo, "A-Mobile");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}

static void get_provider_info_Aruba(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 1:
			strcat(providerinfo, "Servicio di Telecomunicacion di Aruba");
		break;
		case 2:
			strcat(providerinfo, "Digicel");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_Azerbaijan(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 1:
			strcat(providerinfo, "Azercell");
		break;
		case 2:
			strcat(providerinfo, "Bakcell");
		break;
		case 3:
			strcat(providerinfo, "CATEL");
		break;
		case 4:
			strcat(providerinfo, "Azerfon");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_CostaRica(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 1:
		case 2:
			strcat(providerinfo, "Instituto Costarricense de Electricidad");
		break;
		case 3:
			strcat(providerinfo, "Claro CR Telecomunicaciones");
		break;
		case 4:
			strcat(providerinfo, "Telefonica Moviles Costa Rica");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}

static void get_provider_info_Brunei(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 1:
			strcat(providerinfo, "Jabatan Telekom Brunei");
		break;
		case 2:
			strcat(providerinfo, "B-Mobile Communications Sdn Bhd");
		break;
		case 11:
			strcat(providerinfo, "Data Stream Technology");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}

static void get_provider_info_Bulgaria(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 1:
			strcat(providerinfo, "Mobiltel");
		break;
		case 5:
			strcat(providerinfo, "Cosmo Bulgaria Mobile");
		break;
		case 3:
			strcat(providerinfo, "BTC");
		break;
		case 4:
			strcat(providerinfo, "Undisclosed");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_Bermuda(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 1:
			strcat(providerinfo, "Telecommunications (Bermuda&West Indies) Ltd");
		break;
		case 2:
			strcat(providerinfo, "M3 Wireless");
		break;
		case 50:
			strcat(providerinfo, "Digicel Bermuda");
		break;
		case 59:
			strcat(providerinfo, "Cellular One");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_CentralAfricanRepublic(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 1:
			strcat(providerinfo, "Centrafrique Telecom Plus");
		break;
		case 2:
			strcat(providerinfo, "Telecel Centrafrique");
		break;
		case 3:
			strcat(providerinfo, "Orange RCA");
		break;
		case 4:
			strcat(providerinfo, "Nationlink Telecom RCA");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_Chad(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 1:
			strcat(providerinfo, "Bharti Airtel SA");
		break;
		case 2:
			strcat(providerinfo, "Tchad Mobile");
		break;
		case 3:
			strcat(providerinfo, "TIGO-Millicom");
		break;
		case 4:
			strcat(providerinfo, "Sotel Mobile");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}


static void get_provider_info_Bahamas(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 390:
			strcat(providerinfo, "The Bahamas Telecommunications Company Ltd");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_Bahrain(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 1:
			strcat(providerinfo, "Bahrain Telecommunications Company");
		break;
		case 2:
			strcat(providerinfo, "Zain Bahrain");
		break;
		case 4:
			strcat(providerinfo, "Viva Bahrain");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_CapeVerde(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 1:
			strcat(providerinfo, "CVMovel, S.A.");
		break;
		case 2:
			strcat(providerinfo, "T+");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}

static void get_provider_info_Barbados(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 600:
			strcat(providerinfo, "LIME (formerly known as Cable & Wireless)");
		break;
		case 750:
			strcat(providerinfo, "Digicel (Barbados) Limited");
		break;
		case 820:
			strcat(providerinfo, "Sunbeach Communications");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_Guatemala(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 1:
			strcat(providerinfo, "Servicios de Comunicaciones Personales Inalambricas");
		break;
		case 2:
			strcat(providerinfo, "Millicom/Local partners");
		break;
		case 3:
			strcat(providerinfo, "Telefonica Moviles Guatemala");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_Guinea(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 1:
			strcat(providerinfo, "Orange");
		break;
		case 2:
			strcat(providerinfo, "Sotelgui Lagui");
		break;
		case 3:
			strcat(providerinfo, "INTERCEL Guinee");
		break;
		case 4:
			strcat(providerinfo, "Areeba Guinea");
		break;
		case 5:
			strcat(providerinfo, "Cellcom");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_Bangladesh(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 1:
			strcat(providerinfo, "GrameenPhone Ltd");
		break;
		case 2:
			strcat(providerinfo, "Axiata Bangladesh Ltd.");
		break;
		case 3:
			strcat(providerinfo, "Orascom Telecom Holding");
		break;
		case 4:
			strcat(providerinfo, "TeleTalk");
		break;
		case 5:
			strcat(providerinfo, "Citycell");
		break;
		case 6:
			strcat(providerinfo, "Bharti airtel Bangladesh Ltd.");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_Belarus(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 1:
			strcat(providerinfo, "velcom");
		break;
		case 2:
			strcat(providerinfo, "Mobile TeleSystems");
		break;
		case 3:
			strcat(providerinfo, "BelCel");
		break;
		case 4:
			strcat(providerinfo, "Belarussian Telecommunications Network");
		break;
		case 501:
			strcat(providerinfo, "BelCel JV");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_Benin(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 1:
			strcat(providerinfo, "Benin Telecoms Mobile");
		break;
		case 2:
			strcat(providerinfo, "Telecel Benin");
		break;
		case 3:
			strcat(providerinfo, "Spacetel Benin");
		break;
		case 4:
			strcat(providerinfo, "Bell Benin Communications");
		break;
		case 5:
			strcat(providerinfo, "Glo Communication Benin");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}

static void get_provider_info_Belgium(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 1:
			strcat(providerinfo, "Belgacom Mobile");
		break;
		case 5:
			strcat(providerinfo, "Telenet");
		break;
		case 10:
			strcat(providerinfo, "France Telecom");
		break;
		case 20:
			strcat(providerinfo, "KPN");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}

static void get_provider_info_BurkinaFaso(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 1:
			strcat(providerinfo, "Onatel");
		break;
		case 2:
			strcat(providerinfo, "Celtel Burkina Faso");
		break;
		case 3:
			strcat(providerinfo, "Telecel Faso SA");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_Belize(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 67:
			strcat(providerinfo, "Belize Telemedia");
		break;
		case 99:
			strcat(providerinfo, "SpeedNet Communications Limited");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}

static void get_provider_info_BosniaandHerzegovina(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 3:
			strcat(providerinfo, "Public Enterprise Croatian Telecom Ltd.");
		break;
		case 5:
			strcat(providerinfo, "RS Telecommunications JSC Banja Luka");
		break;
		case 90:
			strcat(providerinfo, "BH Telecom");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_Bolivia(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 1:
			strcat(providerinfo, "Nuevatel PCS De Bolivia SA");
		break;
		case 2:
			strcat(providerinfo, "Entel SA");
		break;
		case 3:
			strcat(providerinfo, "Telefonica Celular De Bolivia S.A");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_Bhutan(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 11:
			strcat(providerinfo, "B-Mobile/Bhutan Telecom Ltd.");
		break;
		case 77:
			strcat(providerinfo, "Tashi InfoComm Limited");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}

static void get_provider_info_Botswana(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 1:
			strcat(providerinfo, "Mascom Wireless (Pty) Limited");
		break;
		case 2:
			strcat(providerinfo, "Orange (Botswana) Pty Limited");
		break;
		case 4:
			strcat(providerinfo, "Botswana Telecommunications Corporation");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}

static void get_provider_info_Burundi(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 1:
			strcat(providerinfo, "Econet Wireless Burundi PLC");
		break;
		case 2:
			strcat(providerinfo, "Africell PLC");
		break;
		case 3:
			strcat(providerinfo, "Onatel");
		break;
		case 7:
			strcat(providerinfo, "LACELL SU");
		break;
		case 8:
			strcat(providerinfo, "HiTs Telecom");
		break;
		case 82:
			strcat(providerinfo, "Orascom Telecom (a subsidiary of Vimplecom)");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}

static void get_provider_info_Afghanistan(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 1:
			strcat(providerinfo, "Afghan Wireless Communication Company");
		break;
		case 20:
			strcat(providerinfo, "Telecom Development Company Afghanistan Ltd.");
		break;
		case 40:
			strcat(providerinfo, "MTN Group Afghanistan");
		break;
		case 50:
			strcat(providerinfo, "Etisalat Afghanistan");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_ElSalvador(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 1:
			strcat(providerinfo, "CTE Telecom Personal SA de CV");
		break;
		case 2:
			strcat(providerinfo, "Digicel Group");
		break;
		case 3:
			strcat(providerinfo, "Telemovil EL Salvador S.A.");
		break;
		case 4:
			strcat(providerinfo, "Telefonica Moviles El Salvador");
		break;
		case 11:
			strcat(providerinfo, "America Movil");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_Estonia(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 1:
			strcat(providerinfo, "Estonian Mobile Telecom");
		break;
		case 2:
			strcat(providerinfo, "Elisa Eesti");
		break;
		case 3:
			strcat(providerinfo, "Tele 2 Eesti");
		break;
		case 4:
			strcat(providerinfo, "OY Top Connect");
		break;
		case 5:
			strcat(providerinfo, "AS Bravocom Mobiil");
		break;
		case 6:
			strcat(providerinfo, "Progroup Holding");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_Jordan(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 79:
			strcat(providerinfo, "Jordan Mobile Telephone Services");
		break;
		case 74:
			strcat(providerinfo, "XPress Telecom");
		break;
		case 78:
			strcat(providerinfo, "Umniah Mobile Company");
		break;
		case 77:
			strcat(providerinfo, "Petra Jordanian Mobile Telecommunications Company(MobileCom)");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_Kazakhstan(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 1:
			strcat(providerinfo, "KaR-Tel LLP");
		break;
		case 2:
			strcat(providerinfo, "GSM Kazakhstan Ltd");
		break;
		case 7:
			strcat(providerinfo, "Dalacom");
		break;
		case 8:
			strcat(providerinfo, "Kazakhtelecom");
		break;
		case 77:
			strcat(providerinfo, "Mobile Telecom Service LLP");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_SouthKorea(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 3:
			strcat(providerinfo, "Shinsegi Telecom, Inc.");
		break;
		case 2:
		case 4:
		case 8:
			strcat(providerinfo, "KT");
		break;
		case 5:
			strcat(providerinfo, "SK Telecom");
		break;
		case 6:
			strcat(providerinfo, "LG Telecom");
		break;
		case 11:
			strcat(providerinfo, "Korea Cable Telecom(t-plus), Eco-mobile");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_Kenya(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 2:
			strcat(providerinfo, "Safaricom Limited");
		break;
		case 3:
			strcat(providerinfo, "B Airtel");
		break;
		case 7:
			strcat(providerinfo, "Telkom Kenya");
		break;
		case 5:
			strcat(providerinfo, "Econet Wireless Kenya");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_Kuwait(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 2:
			strcat(providerinfo, "Zain Kuwait");
		break;
		case 3:
			strcat(providerinfo, "National Mobile Telecommunications");
		break;
		case 4:
			strcat(providerinfo, "Kuwait Telecommunication Company");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_Kyrgyzstan(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 1:
			strcat(providerinfo, "Sky Mobile LLC");
		break;
		case 3:
			strcat(providerinfo, "Aktel Ltd");
		break;
		case 5:
			strcat(providerinfo, "Alfa Telecom CJSC");
		break;
		case 9:
			strcat(providerinfo, "NurTelecom LLC");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_Laos(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 1:
			strcat(providerinfo, "LaoTelecom");
		break;
		case 2:
			strcat(providerinfo, "Enterprise of Telecommunications Lao");
		break;
		case 3:
			strcat(providerinfo, "Star Telecom Co., Ltd");
		break;
		case 8:
			strcat(providerinfo, "VimpelCom Lao Ltd");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}

static void get_provider_info_Kosovo(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 1:
			strcat(providerinfo, "PTK-Directory of Post of Kosovo/Dardaphone");
		break;
		case 41:
			strcat(providerinfo, "IPKO/Dukagjini");
		break;
		case 40:
			strcat(providerinfo, "SI.MOBIL d.d.");
		break;
		/*case 41:
			strcat(providerinfo, "Mobitel D.D.");
		break;*/
		case 64:
			strcat(providerinfo, "T-2 d.o.o");
		break;
		case 70:
			strcat(providerinfo, "Tusmobil d.o.o.");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_Mongolia(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 99:
			strcat(providerinfo, "Mobicom Corporation");
		break;
		case 88:
			strcat(providerinfo, "Unitel LLC");
		break;
		case 91:
			strcat(providerinfo, "Skytel LLC");
		break;
		case 98:
			strcat(providerinfo, "G-Mobile LLC");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_Montenegro(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 1:
			strcat(providerinfo, "Telenor Montenegro");
		break;
		case 2:
			strcat(providerinfo, "T-Mobile Montenegro LLC");
		break;
		case 3:
			strcat(providerinfo, "MTEL CG");
		break;
		case 4:
			strcat(providerinfo, "T-Mobile Montenegro");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_Morocco(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 1:
			strcat(providerinfo, "Ittissalat Al Maghrib (Maroc Telecom)");
		break;
		case 0:
			strcat(providerinfo, "Medi Telecom");
		break;
		case 3:
			strcat(providerinfo, "WANA-Groupe ONA");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_Mozambique(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 1:
			strcat(providerinfo, "Mocambique Celular S.A.");
		break;
		case 4:
			strcat(providerinfo, "Vodacom Mozambique, S.A.");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_Myanmar(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 1:
			strcat(providerinfo, "Myanmar Post and Telecommunication");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_Namibia(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 1:
			strcat(providerinfo, "MTC Namibia");
		break;
		case 2:
			strcat(providerinfo, "Telecom Namibia");
		break;
		case 3:
			strcat(providerinfo, "Orascom Telecom Holding");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_Nauru(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 1:
			strcat(providerinfo, "Digicel (Nauru) Corporation");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_Nepal(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 1:
		case 3:
			strcat(providerinfo, "Nepal Telecom");
		break;
		case 2:
			strcat(providerinfo, "Ncell Pvt. Ltd.Spice Nepal");
		break;
		case 4:
			strcat(providerinfo, "Smart Telecom Pvt. Ltd.");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_Portugal(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 1:
			strcat(providerinfo, "Vodafone Portugal");
		break;
		case 3:
			strcat(providerinfo, "Sonaecom-Servicos de Comunicacoes, S.A.");
		break;
		case 6:
			strcat(providerinfo, "Telecomunicacoes Moveis Nacionais");
		break;
		case 21:
			strcat(providerinfo, "Zapp Portugal");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_PuertoRico(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 110:
			strcat(providerinfo, "Puerto Rico Telephone Company");
		break;
		case 0:
			strcat(providerinfo, "PR Wireless");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}

static void get_provider_info_Albania(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 1:
			strcat(providerinfo, "Albanian Mobile Communications");
		break;
		case 2:
			strcat(providerinfo, "Vodafone Albania");
		break;
		case 3:
			strcat(providerinfo, "Eagle Mobile");
		break;
		case 4:
			strcat(providerinfo, "Plus Communication");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_DominicanRepublic(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 1:
			strcat(providerinfo, "Orange Dominicana");
		break;
		case 2:
			strcat(providerinfo, "Compania Dominicana de Telefonos, C por");
		break;
		case 3:
			strcat(providerinfo, "Tricom S.A.");
		break;
		case 4:
			strcat(providerinfo, "Trilogy Dominicana, S.A.");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_AntiguaandBarbuda(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 30:
			strcat(providerinfo, "Antigua Public Utilities Authority");
		break;
		case 920:
			strcat(providerinfo, "Cable&Wireless Caribbean Cellular(Antigua) Ltd.");
		break;
		case 50:
			strcat(providerinfo, "Antigua Wireless Ventures Limited");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_Gabon(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 1:
			strcat(providerinfo, "Gabon Telecom & Libertis S.A.");
		break;
		case 2:
			strcat(providerinfo, "Atlantique Telecom(Etisalat Group) Gabon S.A.");
		break;
		case 3:
			strcat(providerinfo, "Airtel Gabon S.A.");
		break;
		case 4:
			strcat(providerinfo, "USAN Gabon S.A.");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_Gambia(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 1:
			strcat(providerinfo, "Gamcel");
		break;
		case 2:
			strcat(providerinfo, "Africel");
		break;
		case 3:
			strcat(providerinfo, "Comium");
		break;
		case 4:
			strcat(providerinfo, "QCell Gambia");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_Georgia(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 1:
			strcat(providerinfo, "Geocell Limited");
		break;
		case 2:
			strcat(providerinfo, "Magticom GSM");
		break;
		case 3:
			strcat(providerinfo, "Magtifix");
		break;
		case 4:
			strcat(providerinfo, "Mobitel LLC");
		break;
		case 5:
			strcat(providerinfo, "Silknet CDMA");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_Honduras(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 1:
			strcat(providerinfo, "Servicios de Comunicaciones de Honduras S.A. de C.V.");
		break;
		case 2:
			strcat(providerinfo, "Celtel/Tigo");
		break;
		case 30:
			strcat(providerinfo, "Empresa Hondurena de Telecomunicaciones");
		break;
		case 40:
			strcat(providerinfo, "Digicel de Honduras");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_Hungary(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 1:
			strcat(providerinfo, "Telenor Magyarorszag Zrt.");
		break;
		case 30:
			strcat(providerinfo, "Magyar Telekom Plc");
		break;
		case 70:
			strcat(providerinfo, "Vodafone Magyarorsz¨¢g Zrt.");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_Jamaica(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 20:
		case 180:
			strcat(providerinfo, "Cable & Wireless");
		break;
		case 50:
			strcat(providerinfo, "Digicel (Jamaica) Limited");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_Ghana(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 1:
			strcat(providerinfo, "MTN Group");
		break;
		case 2:
			strcat(providerinfo, "Vodafone Group");
		break;
		case 3:
			strcat(providerinfo, "Millicom Ghana");
		break;
		case 4:
			strcat(providerinfo, "Kasapa/Hutchison Telecom");
		break;
		case 6:
			strcat(providerinfo, "Airtel");
		break;
		case 7:
			strcat(providerinfo, "Globacom Group");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_Nigeria(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 20:
			strcat(providerinfo, "Bharti Airtel Limited");
		break;
		case 30:
			strcat(providerinfo, "MTN Nigeria Communications Limited");
		break;
		case 40:
			strcat(providerinfo, "Nigerian Mobile Telecommunications Limited");
		break;
		case 50:
			strcat(providerinfo, "Globacom Ltd");
		break;
		case 60:
			strcat(providerinfo, "Emerging Markets Telecommunication Services Ltd");
		break;
		case 25:
			strcat(providerinfo, "Visafone Communications Ltd.");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_Niger(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 1:
			strcat(providerinfo, "SahelCom");
		break;
		case 2:
			strcat(providerinfo, "Bharti Airtel Limited");
		break;
		case 3:
			strcat(providerinfo, "Telecel Niger SA");
		break;
		case 4:
			strcat(providerinfo, "Orange Niger");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_Latvia(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 1:
			strcat(providerinfo, "Latvian Mobile Telephone");
		break;
		case 2:
			strcat(providerinfo, "Tele2");
		break;
		case 3:
			strcat(providerinfo, "Telekom Baltija");
		break;
		case 5:
			strcat(providerinfo, "Bite Latvija");
		break;
		case 6:
			strcat(providerinfo, "Rigatta");
		break;
		case 7:
			strcat(providerinfo, "Master Telecom");
		break;
		case 8:
			strcat(providerinfo, "IZZI");
		break;
		case 9:
			strcat(providerinfo, "Camel Mobile");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_Liberia(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 1:
			strcat(providerinfo, "Lonestar Communications Corporation");
		break;
		case 2:
			strcat(providerinfo, "Atlantic Wireless (Liberia) Inc.");
		break;
		case 4:
			strcat(providerinfo, "Comium Liberia");
		break;
		case 7:
			strcat(providerinfo, "Cellcom Telecommunications, Inc");
		break;
		case 20:
			strcat(providerinfo, "Liberia Telecommunications Corporation");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_Libya(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 0:
			strcat(providerinfo, "Libyana");
		break;
		case 2:
			strcat(providerinfo, "Al-Jeel Al-Jadeed");
		break;
		case 1:
			strcat(providerinfo, "Al-Madar Al-Jadeed");
		break;
		case 3:
			strcat(providerinfo, "Libya Telecom and Technology (LTT)");
		break;
		case 6:
			strcat(providerinfo, "Hatef Libya");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_Liechtenstein(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 4:
			strcat(providerinfo, "Cubic Telecom AG");
		break;
		case 2:
			strcat(providerinfo, "Orange Liechtenstein AG");
		break;
		case 1:
			strcat(providerinfo, "Swisscom Schweiz AG");
		break;
		case 5:
			strcat(providerinfo, "Mobilkom Liechtenstein AG");
		break;
		case 77:
			strcat(providerinfo, "Alpcom AG");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_Lithuania(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 1:
			strcat(providerinfo, "Omnitel");
		break;
		case 2:
			strcat(providerinfo, "UAB Bite Lietuva");
		break;
		case 3:
			strcat(providerinfo, "Tele 2");
		break;
		case 5:
			strcat(providerinfo, "Lithuanian Railways");
		break;
		case 6:
			strcat(providerinfo, "UAB Mediafon");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_Macau(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 0:
			strcat(providerinfo, "SmarTone Macao");
		break;
		case 1:
		case 4:
			strcat(providerinfo, "C.T.M. Telemovel+");
		break;
		case 2:
			strcat(providerinfo, "China Telecom");
		break;
		case 3:
		case 5:
			strcat(providerinfo, "Hutchison Telecom");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_Mexico(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 50:
			strcat(providerinfo, "Iusacell AT&T");
		break;
		case 40:
		//case 50:
		case 90:
		case 10:
			strcat(providerinfo, "AT&T Mexico");
		break;
		case 20:
			strcat(providerinfo, "Telcel");
		break;
		case 30:
			strcat(providerinfo, "Movistar-Telefonica Moviles ");
		break;
		case 70:
		case 80:
			strcat(providerinfo, "Unefon");
		break;
		case 66:
			strcat(providerinfo, "Telefonos de Mexico. S.A.B. de C.V.");
		break;
		case 60:
			strcat(providerinfo, "Servicios de Acceso Inalambrico, S.A. de C.V.");
		break;
		case 1:
			strcat(providerinfo, "Comunicaciones Digitales Del Norte, S.A. de C.V.");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_NewZealand(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 0:
		case 2:
		case 5:
		case 6:
			strcat(providerinfo, "Telecom New Zealand");
		break;
		case 1:
			strcat(providerinfo, "Vodafone New Zealand");
		break;
		case 3:
			strcat(providerinfo, "Woosh Wireless New Zealand");
		break;
		case 4:
			strcat(providerinfo, "TelstraClear New Zealand");
		break;
		case 24:
			strcat(providerinfo, "2degrees");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_Nicaragua(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 21:
			strcat(providerinfo, "Empresa Nicaraguense de Telecomunicaciones, S.A.");
		break;
		case 300:
			strcat(providerinfo, "Telefonia Celular de Nicaragua, S.A.");
		break;
		case 73:
			strcat(providerinfo, "Servicios de Comunicaciones S.A.");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_Dominica(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 20:
			strcat(providerinfo, "Digicel Group Limited");
		break;
		case 110:
			strcat(providerinfo, "Cable & Wireless");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_EquatorialGuinea(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 1:
			strcat(providerinfo, "GETESA");
		break;
		case 3:
			strcat(providerinfo, "HiTs EG.SA");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_Lebanon(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 1:
			strcat(providerinfo, "MIC 1");
		break;
		case 3:
			strcat(providerinfo, "MIC 2");
		break;
		case 5:
			strcat(providerinfo, "Ogero Telecom");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_Luxembourg(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 1:
			strcat(providerinfo, "P&T Luxembourg");
		break;
		case 77:
			strcat(providerinfo, "Tango SA");
		break;
		case 99:
			strcat(providerinfo, "Orange S.A.");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_Macedonia(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 1:
			strcat(providerinfo, "T-Mobile Macedonia");
		break;
		case 2:
			strcat(providerinfo, "One");
		break;
		case 3:
			strcat(providerinfo, "VIP Operator");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_Madagascar(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 1:
			strcat(providerinfo, "Bharti Airtel");
		break;
		case 2:
			strcat(providerinfo, "Orange Madagascar S.A.");
		break;
		case 3:
			strcat(providerinfo, "Sacel Madagascar S.A.");
		break;
		case 4:
			strcat(providerinfo, "Telma Mobile S.A.");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_NetherlandsAntilles(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 51:
			strcat(providerinfo, "Telcell N.V.");
		break;
		case 69:
			strcat(providerinfo, "Curacao Telecom N.V.");
		break;
		case 91:
			strcat(providerinfo, "Setel N.V.");
		break;
		case 95:
			strcat(providerinfo, "E.O.C.G. Wireless");
		break;
		case 94:
			strcat(providerinfo, "Bobo Frus N.V.");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}

static void get_provider_info_Lesotho(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 1:
			strcat(providerinfo, "Vodacom Lesotho (Pty) Ltd");
		break;
		case 2:
			strcat(providerinfo, "Econet Ezin-cel");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_Malawi(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 1:
			strcat(providerinfo, "Telecom Network Malawi");
		break;
		case 10:
			strcat(providerinfo, "Bharti Airtel Limited");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}

static void get_provider_info_Grenada(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 30:
			strcat(providerinfo, "Digicel Grenada Ltd.");
		break;
		case 110:
			strcat(providerinfo, "Cable & Wireless Grenada Ltd.");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_GuineaBissau(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 2:
			strcat(providerinfo, "Spacetel Guine-Bissau S.A.");
		break;
		case 3:
			strcat(providerinfo, "Orange");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_Guyana(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 1:
			strcat(providerinfo, "U-Mobile (Cellular) Inc.");
		break;
		case 2:
			strcat(providerinfo, "Guyana Telephone & Telegraph Co.");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}

static void get_provider_info_Ethiopia(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 1:
			strcat(providerinfo, "Ethio Telecom");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_Greenland(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 1:
			strcat(providerinfo, "TELE Greenland A/S");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}

static void get_provider_info_FaroeIslands(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 1:
			strcat(providerinfo, "Faroese Telecom");
		break;
		case 2:
			strcat(providerinfo, "Vodafone Faroe Islands");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_Fiji(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 1:
			strcat(providerinfo, "Vodafone Fiji");
		break;
		case 2:
			strcat(providerinfo, "Digicel Fiji");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_Reunion(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 0:
			strcat(providerinfo, "Orange La Reunion");
		break;
		case 2:
			strcat(providerinfo, "Outremer Telecom");
		break;
		case 10:
			strcat(providerinfo, "Societe Reunionnaise de Radiotelephone");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_Ecuador(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 0:
			strcat(providerinfo, "Otecel S.A.");
		break;
		case 1:
			strcat(providerinfo, "CONECEL S.A.");
		break;
		case 2:
			strcat(providerinfo, "Corporacion Nacional de Telecomunicaciones CNT EP");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_Egypt(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 1:
			strcat(providerinfo, "ECMS-Mobinil");
		break;
		case 2:
			strcat(providerinfo, "Vodafone Egypt");
		break;
		case 3:
			strcat(providerinfo, "Etisalat Egypt");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_Eritrea(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 1:
			strcat(providerinfo, "Eritrea Telecommunications Services Corporation");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_Haiti(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 1:
			strcat(providerinfo, "Voila Communication Cellulaire d'Haiti S.A.");
		break;
		case 2:
			strcat(providerinfo, "Unigestion Holding S.A.");
		break;
		case 3:
			strcat(providerinfo, "Telecommunication S.A.");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_NorthKorea(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 192:
			strcat(providerinfo, "Cheo Technology Jv Company");
		break;
		case 193:
			strcat(providerinfo, "Korea Posts and Telecommunications Corporation");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_Maldives(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 1:
			strcat(providerinfo, "Dhivehi Raajjeyge Gulhun");
		break;
		case 2:
			strcat(providerinfo, "Wataniya Telecom Maldives");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_Mali(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 1:
			strcat(providerinfo, "Malitel SA");
		break;
		case 2:
			strcat(providerinfo, "Orange Mali SA");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_Malta(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 1:
			strcat(providerinfo, "Vodafone Malta");
		break;
		case 21:
			strcat(providerinfo, "Mobisle Communications Limited");
		break;
		case 77:
			strcat(providerinfo, "Melita Plc");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_Mauritania(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 1:
			strcat(providerinfo, "Mattel");
		break;
		case 2:
			strcat(providerinfo, "Chinguitel");
		break;
		case 10:
			strcat(providerinfo, "Mauritel Mobiles");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_Mauritius(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 1:
			strcat(providerinfo, "Cellplus Mobile Communications Ltd.");
		break;
		case 2:
			strcat(providerinfo, "Mahanagar Telephone (Mauritius) Ltd.");
		break;
		case 10:
			strcat(providerinfo, "Emtel Ltd.");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_Rwanda(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 10:
			strcat(providerinfo, "MTN Rwandacell SARL");
		break;
		case 12:
			strcat(providerinfo, "Rwandatel S.A.");
		break;
		case 13:
			strcat(providerinfo, "TIGO RWANDA S.A.");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_SaintKittsandNevis(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 50:
			strcat(providerinfo, "Digicel");
		break;
		case 110:
			strcat(providerinfo, "LIME");
		break;
		case 70:
			strcat(providerinfo, "UTS");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_SaintLucia(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 50:
			strcat(providerinfo, "Digicel");
		break;
		case 110:
			strcat(providerinfo, "Cable & Wireless");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_SaintVincentandtheGrenadines(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 100:
			strcat(providerinfo, "Cingular Wireless");
		break;
		case 110:
			strcat(providerinfo, "Cable & Wireless");
		break;
		case 70:
			strcat(providerinfo, "Digicel");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_Samoa(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 1:
			strcat(providerinfo, "Digicel Pacific Ltd.");
		break;
		case 27:
			strcat(providerinfo, "Bluesky Samoa Ltd.");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_SanMarino(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 1:
			strcat(providerinfo, "San Marino Telecom");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_SaoTomeandPrincipe(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 1:
			strcat(providerinfo, "Companhia Santomese de Telecomunicacoe");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_SaudiArabia(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 1:
			strcat(providerinfo, "Saudi Telecom Company");
		break;
		case 3:
			strcat(providerinfo, "Etihad Etisalat Company");
		break;
		case 4:
			strcat(providerinfo, "Zain Saudi Arabia");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_Senegal(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 1:
			strcat(providerinfo, "Sonatel");
		break;
		case 3:
			strcat(providerinfo, "Sudatel");
		break;
		case 2:
			strcat(providerinfo, "Millicom International Cellular S.A.");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_Serbia(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 1:
		case 3:
			strcat(providerinfo, "Telenor Serbia");
		break;
		case 5:
			strcat(providerinfo, "VIP Mobile");
		break;
		case 2:
			strcat(providerinfo, "Telenor Montenegro");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_Seychelles(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 1:
			strcat(providerinfo, "Cable & Wireless Seychelles");
		break;
		case 10:
			strcat(providerinfo, "Telecom Seychelles Ltd");
		break;
		case 2:
			strcat(providerinfo, "Mediatech International");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_SierraLeone(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 1:
			strcat(providerinfo, "Bharti Airtel Limited");
		break;
		case 2:
			strcat(providerinfo, "Millicom (SL) Limited");
		break;
		case 3:
		case 5:
			strcat(providerinfo, "Lintel Sierra Leone Limited");
		break;
		case 4:
			strcat(providerinfo, "Comium Sierra leone INC");
		break;
		case 25:
			strcat(providerinfo, "Mobitel");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_Singapore(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 1:
		case 2:
			strcat(providerinfo, "Singapore Telecom");
		break;
		case 3:
			strcat(providerinfo, "M1 limited");
		break;
		case 5:
			strcat(providerinfo, "StarHub Mobile");
		break;
		case 12:
			strcat(providerinfo, "Digital Trunked Radio Network");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_Slovakia(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 1:
			strcat(providerinfo, "Orange Slovensko");
		break;
		case 2:
		case 4:
			strcat(providerinfo, "T-Mobile Slovensko");
		break;
		case 3:
			strcat(providerinfo, "Unient Communications");
		break;
		case 6:
			strcat(providerinfo, "Telefonica O2 Slovakia");
		break;
		case 99:
			strcat(providerinfo, "Zeleznice Slovenskej Republiky");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_SolomonIslands(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 1:
			strcat(providerinfo, "Solomon Telekom Co Ltd");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_Somalia(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 71:
			strcat(providerinfo, "2G/3G");
		break;
		case 60:
			strcat(providerinfo, "Nationlink Telecom");
		break;
		case 1:
			strcat(providerinfo, "Telesom");
		break;
		case 4:
			strcat(providerinfo, "Somafone FZLLC");
		break;
		case 10:
			strcat(providerinfo, "NationLink Telecom");
		break;
		case 25:
			strcat(providerinfo, "Hormuud Telecom Somalia Inc");
		break;
		case 30:
			strcat(providerinfo, "Golis Telecom Somalia");
		break;
		case 82:
			strcat(providerinfo, "Telcom Somalia");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_SriLanka(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 1:
			strcat(providerinfo, "Sri Lanka Telecom Mobitel");
		break;
		case 2:
			strcat(providerinfo, "Dialog Axiata");
		break;
		case 3:
			strcat(providerinfo, "Emirates Telecommunication Corporation");
		break;
		case 5:
			strcat(providerinfo, "Bharti Airtel");
		break;
		case 8:
			strcat(providerinfo, "Hutchison Telecommunications Lanka");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_Sudan(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 1:
			strcat(providerinfo, "Zain Group-Sudan");
		break;
		case 2:
			strcat(providerinfo, "MTN Sudan");
		break;
		case 5:
			strcat(providerinfo, "Wawat Securities");
		break;
		case 7:
			strcat(providerinfo, "Sudatel Group");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_Suriname(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 2:
			strcat(providerinfo, "Telecommunications Company Suriname (Telesur)");
		break;
		case 3:
			strcat(providerinfo, "Digicel Group Limited");
		break;
		case 4:
			strcat(providerinfo, "Intelsur N.V. / UTS N.V.");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_Swaziland(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 10:
			strcat(providerinfo, "Swaziland ");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_Syria(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 1:
			strcat(providerinfo, "Syriatel Mobile Telecom");
		break;
		case 2:
			strcat(providerinfo, "MTN Syria");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_Taiwan(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 1:
			strcat(providerinfo, "Far EasTone Telecommunications Co Ltd");
		break;
		case 5:
			strcat(providerinfo, "Asia Pacific Telecom");
		break;
		case 6:
			strcat(providerinfo, "Tuntex Telecom");
		break;
		case 11:
			strcat(providerinfo, "LDTA/Chunghwa Telecom");
		break;
		case 88:
			strcat(providerinfo, "KG Telecom");
		break;
		case 89:
			strcat(providerinfo, "VIBO Telecom");
		break;
		case 92:
			strcat(providerinfo, "Chunghwa Telecom");
		break;
		case 93:
			strcat(providerinfo, "Mobitai Communications");
		break;
		case 97:
			strcat(providerinfo, "Taiwan Mobile Co. Ltd");
		break;
		case 99:
			strcat(providerinfo, "TransAsia Telecoms");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_Tajikistan(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 1:
			strcat(providerinfo, "JV Somoncom");
		break;
		case 2:
			strcat(providerinfo, "Indigo Tajikistan");
		break;
		case 3:
			strcat(providerinfo, "TT Mobile");
		break;
		case 4:
			strcat(providerinfo, "Babilon-Mobile");
		break;
		case 5:
			strcat(providerinfo, "Vimpelcom");
		break;
		case 12:
			strcat(providerinfo, "Indigo");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_Tanzania(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 7:
			strcat(providerinfo, "Tanzania Telecommunication Company LTD (TTCL)");
		break;
		case 2:
			strcat(providerinfo, "MIC Tanzania Limited");
		break;
		case 3:
			strcat(providerinfo, "Zanzibar Telecom Ltd");
		break;
		case 4:
			strcat(providerinfo, "Vodacom Tanzania Limited");
		break;
		case 5:
			strcat(providerinfo, "Bharti Airtel");
		break;
		case 6:
			strcat(providerinfo, "Dovetel Limited");
		break;
		case 8:
			strcat(providerinfo, "Benson Informatics Limited");
		break;
		case 9:
			strcat(providerinfo, "ExcellentCom Tanzania Limited");
		break;
		case 11:
			strcat(providerinfo, "Smile Telecoms Holdings Ltd.");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_Thailand(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 0:
		case 2:
			strcat(providerinfo, "CAT Telecom");
		break;
		case 1:
			strcat(providerinfo, "Advanced Info Service");
		break;
		case 10:
			strcat(providerinfo, "WCS IQ");
		break;
		case 15:
			strcat(providerinfo, "Telephone Organization of Thailand (TOT)");
		break;
		case 18:
			strcat(providerinfo, "Total Access Communication");
		break;
		case 23:
			strcat(providerinfo, "Digital Phone (AIS)");
		break;
		case 88:
		case 99:
			strcat(providerinfo, "True Corporation");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_Togo(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 1:
			strcat(providerinfo, "Togo Telecom");
		break;
		case 3:
			strcat(providerinfo, "Moov Togo");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_Tonga(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 1:
			strcat(providerinfo, "Tonga Communications Corporation");
		break;
		case 43:
			strcat(providerinfo, "Shoreline Communication");
		break;
		case 88:
			strcat(providerinfo, "Digicel");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_TrinidadandTobago(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 12:
			strcat(providerinfo, "TSTT");
		break;
		case 130:
			strcat(providerinfo, "Digicel (Trinidad & Tobago) Limited");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_Tunisia(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 1:
			strcat(providerinfo, "Orange Tunisie");
		break;
		case 2:
			strcat(providerinfo, "Tunisie Telecom");
		break;
		case 3:
			strcat(providerinfo, "Orascom Telecom Tunisie");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_Turkey(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 1:
			strcat(providerinfo, "Turkcell Iletisim Hizmetleri A.S.");
		break;
		case 2:
			strcat(providerinfo, "Vodafone Turkey");
		break;
		case 3:
			strcat(providerinfo, "Avea");
		break;
		case 4:
			strcat(providerinfo, "Aycell");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_Turkmenistan(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 1:
			strcat(providerinfo, "Barash Communication Technologies");
		break;
		case 2:
			strcat(providerinfo, "Altyn Asyr");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_TurksandCaicosIslands(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 350:
			strcat(providerinfo, "Cable & Wireless West Indies Ltd (Turks & Caicos)");
		break;
		case 352:
			strcat(providerinfo, "Islandcom Telecommunications");
		break;
		case 5:
			strcat(providerinfo, "Digicel (Turks & Caicos) Limited");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_Tuvalu(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 1:
			strcat(providerinfo, "Tuvalu Telecom");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_Uganda(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 1:
			strcat(providerinfo, "Bharti Airtel");
		break;
		case 10:
			strcat(providerinfo, "MTN Uganda");
		break;
		case 11:
			strcat(providerinfo, "Uganda Telecom Ltd.");
		break;
		case 14:
			strcat(providerinfo, "Orange Uganda");
		break;
		case 22:
			strcat(providerinfo, "Warid Telecom");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_Ukraine(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 1:
			strcat(providerinfo, "MTS Ukraine");
		break;
		case 2:
		case 3:
		case 5:
			strcat(providerinfo, "Kyivstar GSM JSC");
		break;
		case 4:
			strcat(providerinfo, "Intertelecom");
		break;
		case 6:
			strcat(providerinfo, "Astelit");
		break;
		case 7:
			strcat(providerinfo, "3Mob");
		break;
		case 21:
			strcat(providerinfo, "Telesystems of Ukraine");
		break;
		case 23:
			strcat(providerinfo, "ITC");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_UnitedArabEmirates(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 2:
			strcat(providerinfo, "E mirates Telecom Corp");
		break;
		case 3:
			strcat(providerinfo, "Emirates Integrated Telecommunications Company");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_Uruguay(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 1:
			strcat(providerinfo, "Compania estatal (ANTEL)");
		break;
		case 7:
			strcat(providerinfo, "Telefonica Moviles Uruguay");
		break;		
		case 10:
			strcat(providerinfo, "AM Wireless Uruguay S.A.");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_Uzbekistan(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 1:
			strcat(providerinfo, "Buztel");
		break;
		case 2:
			strcat(providerinfo, "Uzmacom");
		break;
		case 4:
			strcat(providerinfo, "Unitel LLC");
		break;
		case 5:
			strcat(providerinfo, "Coscom");
		break;
		case 6:
			strcat(providerinfo, "Perfectum Mobile");
		break;
		case 7:
			strcat(providerinfo, "Uzdunrobita");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_Vanuatu(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 1:
			strcat(providerinfo, "Telecom Vanuatu Ltd");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_Venezuela(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 1:
		case 2:
		case 3:
			strcat(providerinfo, "Corporacion Digitel C.A.");
		break;
		case 4:
			strcat(providerinfo, "Telefonica Moviles Venezuela");
		break;		
		case 6:
			strcat(providerinfo, "Telecomunicaciones Movilnet");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_Vietnam(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 1:
			strcat(providerinfo, "Vietnam Mobile Telecom Services Company (VMS)");
		break;
		case 2:
			strcat(providerinfo, "Vietnam Telecom Services Company");
		break;
		case 3:
			strcat(providerinfo, "S-Telecom");
		break;
		case 4:
			strcat(providerinfo, "Viettel Telecom");
		break;
		case 5:
			strcat(providerinfo, "Hanoi Telecom");
		break;
		case 6:
		case 8:
			strcat(providerinfo, "EVNTelecom - EVN");
		break;
		case 7:
			strcat(providerinfo, "GTEL Mobile JSC");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_Yemen(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 1:
			strcat(providerinfo, "SabaFon");
		break;
		case 2:
			strcat(providerinfo, "SpaceTel");
		break;		
		case 3:
			strcat(providerinfo, "Yemen Mobile");
		break;
		case 4:
			strcat(providerinfo, "Y");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_Zambia(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 1:
			strcat(providerinfo, "Bharti Airtel");
		break;
		case 2:
			strcat(providerinfo, "MTN Group");
		break;		
		case 3:
			strcat(providerinfo, "Zambia Telecommunications Company Ltd");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_Zimbabwe(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 1:
			strcat(providerinfo, "Net*One Cellular (Pvt) Ltd");
		break;
		case 3:
			strcat(providerinfo, "Telecel Zimbabwe (PVT) Ltd");
		break;		
		case 4:
			strcat(providerinfo, "Econet Wireless (Private) Limited");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_Test(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 1:
			strcat(providerinfo, "Test Network");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}

static void get_provider_info_Djibouti(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 1:
			strcat(providerinfo, "Djibouti Telecom SA");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_EastTimor(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 2:
			strcat(providerinfo, "Timor Telecom");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_Kiribati(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 9:
			strcat(providerinfo, "Telecom Services Kiribati Ltd");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_FederatedStatesofMicronesia(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 1:
			strcat(providerinfo, "FSM EMMANUEL");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_Monaco(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 1:
			strcat(providerinfo, "Monaco Telecom");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}

static void get_provider_info_Montserrat(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 860:
			strcat(providerinfo, "Cable & Wireless");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_SaintPierreandMiquelon(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 1:
			strcat(providerinfo, "St. Pierre-et-Miquelon Telecom");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_Niue(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 1:
			strcat(providerinfo, "Telecom Niue");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}

static void get_provider_info_FrenchPolynesia(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 20:
			strcat(providerinfo, "Tikiphone SA");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_NewCaledonia (char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 1:
			strcat(providerinfo, "OPT New Caledonia");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_Anguilla(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 10:
			strcat(providerinfo, "Weblinks Limited");
		break;
		case 840:
			strcat(providerinfo, "Cable & Wireless");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_CaymanIslands(char *providerinfo, char *mnc)
{
	switch(atoi(mnc))
	{
		case 140:
			strcat(providerinfo, "Cable & Wireless (Cayman Islands) Limited");
		break;
		case 50:
			strcat(providerinfo, "Digicel Cayman Ltd.");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_BritishVirginIslands(char *providerinfo, char *mnc)
{
	switch(atoi(mnc))
	{
		case 170:
			strcat(providerinfo, "Cable & Wireless");
		break;
		case 570:
			strcat(providerinfo, "Caribbean Cellular Telephone");
		break;
		case 770:
			strcat(providerinfo, "Digicel (BVI) Limited");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}

static void get_provider_info_hongkong(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 0:
		case 2:
		case 10:
		case 18:
			strcat(providerinfo, "CSL Limited");
		break;
		case 1:
			strcat(providerinfo, "CITIC Telecom 1616");
		break;
		case 6:
		case 15:
		case 17:
			strcat(providerinfo, "SmarTone Mobile Communications Limited");
		break;
		case 3:
		case 4:
		case 14:
			strcat(providerinfo, "Hutchison Telecom");
		break;
		case 7:
			strcat(providerinfo, "China Unicom (Hong Kong) Limited");
		break;
		case 8:
			strcat(providerinfo, "Trident Telecom");
		break;
		case 9:
			strcat(providerinfo, "China Motion Telecom");
		break;
		case 11:
			strcat(providerinfo, "China-Hong Kong Telecom");
		break;
		case 12:
			strcat(providerinfo, "China Mobile Hong Kong Company Limited");
		break;
		case 16:
		case 19:
		case 29:
			strcat(providerinfo, "PCCW Limited");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
static void get_provider_info_china(char *providerinfo, char * mnc)
{
	switch(atoi(mnc))
	{
		case 0:
		case 2:
		case 7:
			strcat(providerinfo, "China Mobile");
		break;
		case 1:
		case 6:
			strcat(providerinfo, "China Unicom");
		break;
		case 3:
		case 4:
		case 11:
			strcat(providerinfo, "China Telecom");
		break;
		case 20:
			strcat(providerinfo, "China Tietong");
		break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
}
char *get_provider_info(char * networkprovider)
{
	char mcc[5];
	char mnc[5];
	char providerinfo[128]={0};
	memset(mcc, 0x00, sizeof(mcc));
	memset(mnc, 0x00, sizeof(mnc));
	strncpy(mcc, networkprovider, 3);
	strcpy(mnc, networkprovider+3);
	sprintf(providerinfo, "MCC:%s MNC:%s ", mcc, mnc);
	switch(atoi(mcc))
	{
		case 1:
			get_provider_info_Test(providerinfo, mnc);
			break;
		case 202:
			get_provider_info_Greece(providerinfo, mnc);
			break;
		case 204:
			get_provider_info_Netherlands(providerinfo, mnc);
			break;
		case 206:
			get_provider_info_Belgium(providerinfo, mnc);
			break;
		case 208:
			get_provider_info_France(providerinfo, mnc);
			break;
		case 212:
			get_provider_info_Monaco(providerinfo, mnc);
			break;
		case 213:
			get_provider_info_Andorra(providerinfo, mnc);
			break;
		case 214:
			get_provider_info_Spain(providerinfo, mnc);
			break;
		case 216:
			get_provider_info_Hungary(providerinfo, mnc);
			break;
		case 218:
			get_provider_info_BosniaandHerzegovina(providerinfo, mnc);
			break;
		case 219:
			get_provider_info_Croatia(providerinfo, mnc);
			break;
		case 220:
			get_provider_info_Serbia(providerinfo, mnc);
			break;
		case 222:
			get_provider_info_Italy(providerinfo, mnc);
			break;
		case 226:
			get_provider_info_Romania(providerinfo, mnc);
			break;
		case 228:
			get_provider_info_Switzerland(providerinfo, mnc);
			break;
		case 230:
			get_provider_info_CzechRepublic(providerinfo, mnc);
			break;
		case 231:
			get_provider_info_Slovakia(providerinfo, mnc);
			break;
		case 232:
			get_provider_info_Austria(providerinfo, mnc);
			break;
		case 234:
			get_provider_info_UnitedKingdom(providerinfo, mnc);
			break;
		case 235:
			get_provider_info_UnitedKingdom2(providerinfo, mnc);
			break;
		case 238:
			get_provider_info_Denmark(providerinfo, mnc);
			break;
		case 240:
			get_provider_info_Sweden(providerinfo, mnc);
			break;
		case 242:
			get_provider_info_Norway(providerinfo, mnc);
			break;
		case 244:
			get_provider_info_Finland(providerinfo, mnc);
			break;
		case 246:
			get_provider_info_Lithuania(providerinfo, mnc);
			break;
		case 247:
			get_provider_info_Latvia(providerinfo, mnc);
			break;
		case 248:
			get_provider_info_Estonia(providerinfo, mnc);
			break;
		case 250:
			get_provider_info_RussianFederation(providerinfo, mnc);
			break;
		case 255:
			get_provider_info_Ukraine(providerinfo, mnc);
			break;
		case 257:
			get_provider_info_Belarus(providerinfo, mnc);
			break;
		case 259:
			get_provider_info_Moldova(providerinfo, mnc);
			break;
		case 260:
			get_provider_info_Poland(providerinfo, mnc);
			break;
		case 262:
			get_provider_info_Germany(providerinfo, mnc);
			break;
		case 266:
			get_provider_info_Gibraltar(providerinfo, mnc);
			break;
		case 268:
			get_provider_info_Portugal(providerinfo, mnc);
			break;
		case 270:
			get_provider_info_Luxembourg(providerinfo, mnc);
			break;
		case 272:
			get_provider_info_Ireland(providerinfo, mnc);
			break;
		case 274:
			get_provider_info_Iceland(providerinfo, mnc);
			break;
		case 276:
			get_provider_info_Albania(providerinfo, mnc);
			break;
		case 278:
			get_provider_info_Malta(providerinfo, mnc);
			break;
		case 280:
			get_provider_info_Cyprus(providerinfo, mnc);
			break;
		case 282:
			get_provider_info_Georgia(providerinfo, mnc);
			break;
		case 283:
			get_provider_info_Armenia(providerinfo, mnc);
			break;
		case 284:
			get_provider_info_Bulgaria(providerinfo, mnc);
			break;
		case 286:
			get_provider_info_Turkey(providerinfo, mnc);
			break;
		case 288:
			get_provider_info_FaroeIslands(providerinfo, mnc);
			break;
		case 289:
			get_provider_info_Abkhazia(providerinfo, mnc);
			break;
		case 290:
			get_provider_info_Greenland(providerinfo, mnc);
			break;
		case 292:
			get_provider_info_SanMarino(providerinfo, mnc);
			break;
		case 293:
	//	case 212:
			get_provider_info_Kosovo(providerinfo, mnc);
			break;
		case 294:
			get_provider_info_Macedonia(providerinfo, mnc);
			break;
		case 295:
			get_provider_info_Liechtenstein(providerinfo, mnc);
			break;
		case 297:
			get_provider_info_Montenegro(providerinfo, mnc);
			break;
		case 302:
			get_provider_info_Canada(providerinfo, mnc);
			break;
		case 308:
			get_provider_info_SaintPierreandMiquelon(providerinfo, mnc);
			break;
		case 310:
			get_provider_info_UnitedStatesofAmerica(providerinfo, mnc);
			break;
		case 311:
			get_provider_info_UnitedStatesofAmerica2(providerinfo, mnc);
			break;
		case 313:
			get_provider_info_UnitedStatesofAmerica3(providerinfo, mnc);
			break;
		case 316:
			get_provider_info_UnitedStatesofAmerica4(providerinfo, mnc);
			break;
		case 330:
			get_provider_info_PuertoRico(providerinfo, mnc);
			break;
		case 334:
			get_provider_info_Mexico(providerinfo, mnc);
			break;
		case 338:
			get_provider_info_Jamaica(providerinfo, mnc);
			break;
		case 340:
			get_provider_info_Guadeloupe(providerinfo, mnc);
			break;
		case 342:
			get_provider_info_Barbados(providerinfo, mnc);
			break;
		case 344:
			get_provider_info_AntiguaandBarbuda(providerinfo, mnc);
			break;
		case 346:
			get_provider_info_CaymanIslands(providerinfo, mnc);
			break;
		case 348:
			get_provider_info_BritishVirginIslands(providerinfo, mnc);
			break;
		case 350:
			get_provider_info_Bermuda(providerinfo, mnc);
			break;
		case 352:
			get_provider_info_Grenada(providerinfo, mnc);
			break;
		case 354:
			get_provider_info_Montserrat(providerinfo, mnc);
			break;
		case 356:
			get_provider_info_SaintKittsandNevis(providerinfo, mnc);
			break;
		case 358:
			get_provider_info_SaintLucia(providerinfo, mnc);
			break;
		case 360:
			get_provider_info_SaintVincentandtheGrenadines(providerinfo, mnc);
			break;
		case 362:
			get_provider_info_NetherlandsAntilles(providerinfo, mnc);
			break;
		case 363:
			get_provider_info_Aruba(providerinfo, mnc);
			break;
		case 364:
			get_provider_info_Bahamas(providerinfo, mnc);
			break;
		case 365:
			get_provider_info_Anguilla(providerinfo, mnc);
			break;
		case 366:
			get_provider_info_Dominica(providerinfo, mnc);
			break;
		case 368:
			get_provider_info_Cuba(providerinfo, mnc);
			break;
		case 370:
			get_provider_info_DominicanRepublic(providerinfo, mnc);
			break;
		case 372:
			get_provider_info_Haiti(providerinfo, mnc);
			break;
		case 374:
			get_provider_info_TrinidadandTobago(providerinfo, mnc);
			break;
		case 376:
			get_provider_info_TurksandCaicosIslands(providerinfo, mnc);
			break;
		case 400:
			get_provider_info_Azerbaijan(providerinfo, mnc);
			break;
		case 401:
			get_provider_info_Kazakhstan(providerinfo, mnc);
			break;
		case 402:
			get_provider_info_Bhutan(providerinfo, mnc);
			break;
		case 404:
			get_provider_info_India(providerinfo, mnc);
			break;
		case 405:
			get_provider_info_India2(providerinfo, mnc);
			break;
		case 410:
			get_provider_info_Pakistan(providerinfo, mnc);
			break;
		case 412:
			get_provider_info_Afghanistan(providerinfo, mnc);
			break;
		case 413:
			get_provider_info_SriLanka(providerinfo, mnc);
			break;
		case 414:
			get_provider_info_Myanmar(providerinfo, mnc);
			break;
		case 415:
			get_provider_info_Lebanon(providerinfo, mnc);
			break;
		case 416:
			get_provider_info_Jordan(providerinfo, mnc);
			break;
		case 417:
			get_provider_info_Syria(providerinfo, mnc);
			break;
		case 418:
			get_provider_info_Iraq(providerinfo, mnc);
			break;
		case 419:
			get_provider_info_Kuwait(providerinfo, mnc);
			break;
		case 420:
			get_provider_info_SaudiArabia(providerinfo, mnc);
			break;
		case 421:
			get_provider_info_Yemen(providerinfo, mnc);
			break;
		case 422:
			get_provider_info_Oman(providerinfo, mnc);
			break;
		case 424:
			get_provider_info_UnitedArabEmirates(providerinfo, mnc);
			break;
		case 425:
			get_provider_info_Israel(providerinfo, mnc);
			break;
		case 426:
			get_provider_info_Bahrain(providerinfo, mnc);
			break;
		case 427:
			get_provider_info_Qatar(providerinfo, mnc);
			break;
		case 428:
			get_provider_info_Mongolia(providerinfo, mnc);
			break;
		case 429:
			get_provider_info_Nepal(providerinfo, mnc);
			break;
		case 432:
			get_provider_info_Iran(providerinfo, mnc);
			break;
		case 434:
			get_provider_info_Uzbekistan(providerinfo, mnc);
			break;
		case 436:
			get_provider_info_Tajikistan(providerinfo, mnc);
			break;
		case 437:
			get_provider_info_Kyrgyzstan(providerinfo, mnc);
			break;
		case 438:
			get_provider_info_Turkmenistan(providerinfo, mnc);
			break;
		case 440:
			get_provider_info_Japan(providerinfo, mnc);
			break;
		case 450:
			get_provider_info_SouthKorea(providerinfo, mnc);
			break;
		case 452:
			get_provider_info_Vietnam(providerinfo, mnc);
			break;
		case 454:
			get_provider_info_hongkong(providerinfo, mnc);
			break;
		case 455:
			get_provider_info_Macau(providerinfo, mnc);
			break;
		case 456:
			get_provider_info_Cambodia(providerinfo, mnc);
			break;
		case 457:
			get_provider_info_Laos(providerinfo, mnc);
			break;
		case 460:
			get_provider_info_china(providerinfo, mnc);
			break;
		case 466:
			get_provider_info_Taiwan(providerinfo, mnc);
			break;
		case 467:
			get_provider_info_NorthKorea(providerinfo, mnc);
			break;
		case 470:
			get_provider_info_Bangladesh(providerinfo, mnc);
			break;
		case 472:
			get_provider_info_Maldives(providerinfo, mnc);
			break;
		case 502:
			get_provider_info_Malaysia(providerinfo, mnc);
			break;
		case 505:
			get_provider_info_Australia(providerinfo, mnc);
			break;
		case 510:
			get_provider_info_Indonesia(providerinfo, mnc);
			break;
		case 514:
			get_provider_info_EastTimor(providerinfo, mnc);
			break;
		case 515:
			get_provider_info_Philippines(providerinfo, mnc);
			break;
		case 520:
			get_provider_info_Thailand(providerinfo, mnc);
			break;
		case 525:
			get_provider_info_Singapore(providerinfo, mnc);
			break;
		case 528:
			get_provider_info_Brunei(providerinfo, mnc);
			break;
		case 530:
			get_provider_info_NewZealand(providerinfo, mnc);
			break;
		case 536:
			get_provider_info_Nauru(providerinfo, mnc);
			break;
		case 537:
			get_provider_info_PapuaNewGuinea(providerinfo, mnc);
			break;
		case 539:
			get_provider_info_Tonga(providerinfo, mnc);
			break;
		case 540:
			get_provider_info_SolomonIslands(providerinfo, mnc);
			break;
		case 541:
			get_provider_info_Vanuatu(providerinfo, mnc);
			break;
		case 542:
			get_provider_info_Fiji(providerinfo, mnc);
			break;
		case 544:
			get_provider_info_AmericanSamoa(providerinfo, mnc);
			break;
		case 545:
			get_provider_info_Kiribati(providerinfo, mnc);
			break;
		case 546:
			get_provider_info_NewCaledonia(providerinfo, mnc);
			break;
		case 547:
			get_provider_info_FrenchPolynesia(providerinfo, mnc);
			break;
		case 548:
			get_provider_info_CookIslands(providerinfo, mnc);
			break;
		case 549:
			get_provider_info_Samoa(providerinfo, mnc);
			break;
		case 550:
			get_provider_info_FederatedStatesofMicronesia(providerinfo, mnc);
			break;
		case 552:
			get_provider_info_Palau(providerinfo, mnc);
			break;
		case 553:
			get_provider_info_Tuvalu(providerinfo, mnc);
			break;
		case 555:
			get_provider_info_Niue(providerinfo, mnc);
			break;
		case 602:
			get_provider_info_Egypt(providerinfo, mnc);
			break;
		case 603:
			get_provider_info_Algeria(providerinfo, mnc);
			break;
		case 604:
			get_provider_info_Morocco(providerinfo, mnc);
			break;
		case 605:
			get_provider_info_Tunisia(providerinfo, mnc);
			break;
		case 606:
			get_provider_info_Libya(providerinfo, mnc);
			break;
		case 607:
			get_provider_info_Gambia(providerinfo, mnc);
			break;
		case 608:
			get_provider_info_Senegal(providerinfo, mnc);
			break;
		case 609:
			get_provider_info_Mauritania(providerinfo, mnc);
			break;
		case 610:
			get_provider_info_Mali(providerinfo, mnc);
			break;
		case 611:
			get_provider_info_Guinea(providerinfo, mnc);
			break;
		case 612:
			get_provider_info_IvoryCoast(providerinfo, mnc);
			break;
		case 613:
			get_provider_info_BurkinaFaso(providerinfo, mnc);
			break;
		case 614:
			get_provider_info_Niger(providerinfo, mnc);
			break;
		case 615:
			get_provider_info_Togo(providerinfo, mnc);
			break;
		case 616:
			get_provider_info_Benin(providerinfo, mnc);
			break;
		case 617:
			get_provider_info_Mauritius(providerinfo, mnc);
			break;
		case 618:
			get_provider_info_Liberia(providerinfo, mnc);
			break;
		case 619:
			get_provider_info_SierraLeone(providerinfo, mnc);
			break;
		case 620:
			get_provider_info_Ghana(providerinfo, mnc);
			break;
		case 621:
			get_provider_info_Nigeria(providerinfo, mnc);
			break;
		case 622:
			get_provider_info_Chad(providerinfo, mnc);
			break;
		case 623:
			get_provider_info_CentralAfricanRepublic(providerinfo, mnc);
			break;
		case 624:
			get_provider_info_Cameroon(providerinfo, mnc);
			break;
		case 625:
			get_provider_info_CapeVerde(providerinfo, mnc);
			break;
		case 626:
			get_provider_info_SaoTomeandPrincipe(providerinfo, mnc);
			break;
		case 627:
			get_provider_info_EquatorialGuinea(providerinfo, mnc);
			break;
		case 628:
			get_provider_info_Gabon(providerinfo, mnc);
			break;
		case 629:
			get_provider_info_RepublicoftheCongo(providerinfo, mnc);
			break;
		case 630:
			get_provider_info_DemocraticRepublicoftheCongo(providerinfo, mnc);
			break;
		case 631:
			get_provider_info_Angola(providerinfo, mnc);
			break;
		case 632:
			get_provider_info_GuineaBissau(providerinfo, mnc);
			break;
		case 633:
			get_provider_info_Seychelles(providerinfo, mnc);
			break;
		case 634:
			get_provider_info_Sudan(providerinfo, mnc);
			break;
		case 635:
			get_provider_info_Rwanda(providerinfo, mnc);
			break;
		case 636:
			get_provider_info_Ethiopia(providerinfo, mnc);
			break;
		case 637:
			get_provider_info_Somalia(providerinfo, mnc);
			break;
		case 638:
			get_provider_info_Djibouti(providerinfo, mnc);
			break;
		case 639:
			get_provider_info_Kenya(providerinfo, mnc);
			break;
		case 640:
			get_provider_info_Tanzania(providerinfo, mnc);
			break;
		case 641:
			get_provider_info_Uganda(providerinfo, mnc);
			break;
		case 642:
			get_provider_info_Burundi(providerinfo, mnc);
			break;
		case 643:
			get_provider_info_Mozambique(providerinfo, mnc);
			break;
		case 645:
			get_provider_info_Zambia(providerinfo, mnc);
			break;
		case 646:
			get_provider_info_Madagascar(providerinfo, mnc);
			break;
		case 647:
			get_provider_info_Reunion(providerinfo, mnc);
			break;
		case 648:
			get_provider_info_Zimbabwe(providerinfo, mnc);
			break;
		case 649:
			get_provider_info_Namibia(providerinfo, mnc);
			break;
		case 650:
			get_provider_info_Malawi(providerinfo, mnc);
			break;
		case 651:
			get_provider_info_Lesotho(providerinfo, mnc);
			break;
		case 652:
			get_provider_info_Botswana(providerinfo, mnc);
			break;
		case 653:
			get_provider_info_Swaziland(providerinfo, mnc);
			break;
		case 654:
			get_provider_info_Comoros(providerinfo, mnc);
			break;
		case 655:
			get_provider_info_SouthAfrica(providerinfo, mnc);
			break;
		case 657:
			get_provider_info_Eritrea(providerinfo, mnc);
			break;
		case 702:
			get_provider_info_Belize(providerinfo, mnc);
			break;
		case 704:
			get_provider_info_Guatemala(providerinfo, mnc);
			break;
		case 706:
			get_provider_info_ElSalvador(providerinfo, mnc);
			break;
		case 708:
			get_provider_info_Honduras(providerinfo, mnc);
			break;
		case 710:
			get_provider_info_Nicaragua(providerinfo, mnc);
			break;
		case 712:
			get_provider_info_CostaRica(providerinfo, mnc);
			break;
		case 714:
			get_provider_info_Panama(providerinfo, mnc);
			break;
		case 716:
			get_provider_info_Peru(providerinfo, mnc);
			break;
		case 720:
			get_provider_info_Argentina(providerinfo, mnc);
			break;
		case 724:
			get_provider_info_Brazil(providerinfo, mnc);
			break;
		case 730:
			get_provider_info_Chile(providerinfo, mnc);
			break;
		case 732:
			get_provider_info_Colombia(providerinfo, mnc);
			break;
		case 734:
			get_provider_info_Venezuela(providerinfo, mnc);
			break;
		case 736:
			get_provider_info_Bolivia(providerinfo, mnc);
			break;
		case 738:
			get_provider_info_Guyana(providerinfo, mnc);
			break;
		case 740:
			get_provider_info_Ecuador(providerinfo, mnc);
			break;
		case 744:
			get_provider_info_Paraguay(providerinfo, mnc);
			break;
		case 746:
			get_provider_info_Suriname(providerinfo, mnc);
			break;
		case 748:
			get_provider_info_Uruguay(providerinfo, mnc);
			break;
		case 901:
			get_provider_info_International(providerinfo, mnc);
			break;
		default:
			strcpy(providerinfo, "UNKNOWN");
		break;
	}
	return (char *)providerinfo;
}
