#ifndef _ipsec_x509_h
#define _ipsec_x509_h
void generateX509CA(char *ipsec_privateKeyLength,char *ipsec_countryName,
	char *ipsec_province,char *ipsec_locality, char *ipsec_organizationName, 
	char *ipsec_orgUnitName,char *ipsec_commonName, char *ipsec_emailAddr,char *ipsec_certName,  char *ipsec_x509Days);
void importX509CA(char *ipsec_certNameRootCA, char *rootX509CaText,char *rootX509KeyTextImport);
void ipsec_generateX509CASelfSign(char *ipsec_privateKeyLength,char *ipsec_countryName, 
	char *ipsec_province,char *ipsec_locality, char *ipsec_organizationName, 
	char *ipsec_orgUnitName,char *ipsec_commonName, char *ipsec_emailAddr,
	char *ipsec_certName,  char *ipsec_x509Days);

#endif
