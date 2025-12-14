

#include "precomp.h"





INT IsTextUTF8( LPSTR lpstrInputStream, INT iLen )
{
    INT   i;
    DWORD cOctets;  
    UCHAR chr;
    BOOL  bAllAscii= TRUE;

    cOctets= 0;
    for( i=0; i < iLen; i++ ) {
        chr= *(lpstrInputStream+i);

        if( (chr&0x80) != 0 ) bAllAscii= FALSE;

        if( cOctets == 0 )  {
            
            
            
            if( chr >= 0x80 ) {  
               
               
               
               do {
                  chr <<= 1;
                  cOctets++;
               }
               while( (chr&0x80) != 0 );

               cOctets--;                        
               if( cOctets == 0 ) return FALSE;  
            }
        }
        else {
            
            if( (chr&0xC0) != 0x80 ) {
                return FALSE;
            }
            cOctets--;                           
        }
    }

    
    
    

    if( cOctets > 0 ) {   
        return FALSE;
    }

    if( bAllAscii ) {     
        return FALSE;
    }

    return TRUE;
}





INT IsInputTextUnicode  (LPSTR lpstrInputStream, INT iLen)
{
    INT  iResult= ~0; 
    BOOL bUnicode;

    bUnicode= IsTextUnicode( lpstrInputStream, iLen, &iResult);

    
    

#ifdef UNUSEDCODE
{

    if (bUnicode                                         &&
       ((iResult & IS_TEXT_UNICODE_STATISTICS)    != 0 ) &&
       ((iResult & (~IS_TEXT_UNICODE_STATISTICS)) == 0 )    )
    {
        CPINFO cpiInfo;
        CHAR* pch= (CHAR*)lpstrInputStream;
        INT  cb;

        
        
        
        
        

        GetCPInfo( CP_ACP, &cpiInfo);

        if( cpiInfo.MaxCharSize > 1 )
        {
            for( cb=0; cb<iLen; cb++ )
            {
                if( IsDBCSLeadByte(*pch++) )
                {
                    return FALSE;
                }
            }
        }
     }
}

#endif

     return bUnicode;
}
