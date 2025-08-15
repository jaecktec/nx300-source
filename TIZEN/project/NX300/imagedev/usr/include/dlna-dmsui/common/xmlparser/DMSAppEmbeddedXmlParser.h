
#ifndef DMSAPPEMBEDDEDXMLPARSER_H
#define DMSAPPEMBEDDEDXMLPARSER_H



#include "DMSAppXmldef.h"


/* ---------------------------- *
 *  Definition of Sub-Functons  *
 * ---------------------------- */


class DMSAppEmXmlParser
{
	public:
	static SMPInt IsMatched (SMPChar CurrSMPString, const SMPChar* tokens, SMPInt max_num);
	static SMPInt InitializeCParser (struct DomParser *, DMSAppString* , SMPInt) ;
	static SMPInt ParseXmlData (struct DomParser *) ;
	static SMPInt SkipSpaces (struct DomParser *) ;
	static SMPInt SkipSpecialSpaces (struct DomParser *) ;
	static SMPInt GetNextToken (struct DomParser *) ;
	static SMPInt GetNextToken2 (struct DomParser *, SMPChar) ;
	static SMPInt getNextToken (SMPChar** , SMPChar* , SMPBool, SMPChar** , SMPInt *) ;
	static SMPInt getNextToken2 (SMPChar** , SMPChar* , SMPChar** , SMPInt *, SMPChar) ;


	~DMSAppEmXmlParser() ;


private:

	DMSAppEmXmlParser() ;

};

#endif //DMSAPPEMBEDDEDXMLPARSER_H
