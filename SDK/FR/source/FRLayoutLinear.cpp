#include "LibInfo.h"
#include "FRLayoutLinear.h"

#include "FRForm.h"

FRLayoutLinear::FRLayoutLinear( FRForm *pForm, const QString &stringName )
    : FRLayout( pForm, stringName )
{
}

FRLayoutLinear::~FRLayoutLinear()
{
}

void FRLayoutLinear::setVisible( bool b )
{
    // for when we have a background colour ie when debugging
    if ( pWidget )
        pWidget->setVisible( b );
}

QDomElement FRLayoutLinear::doSave( QDomDocument *pdomDoc, QDomElement *pdomElemParent )   
{                                                                                    
    QDomElement domElemThis = FRLayout::doSave( pdomDoc, pdomElemParent );           

    for ( int n = 0; n < vectorItems.count(); n++ )
    {
        FRCanvasObject *p = vectorItems.at( n );
        p->getOID();
        domElemThis.setAttribute( QString( "C%1" ).arg( n ), QString::number( p->getOID() ) );
    }

    return domElemThis;                                                              
}                                                                                    
                                                                                     
bool FRLayoutLinear::doLoad( QDomElement *pdomElemThis )                                   
{                                                                                    
   FRLayout::doLoad( pdomElemThis );                                                

   // need to load all layout items before getting items back into layouts
   // so do rest in doPostLoad
   for ( int n = 0; ; n++ )
   {
       QString stringOID = pdomElemThis->attribute( QString( "C%1" ).arg( n ) );
       if ( stringOID.isEmpty() ) break;
       int nOID = stringOID.toInt();
       vectorItemOIDs.append( nOID ); 
   }

   return true;                                                                     
}                                                                                    

void FRLayoutLinear::doPostLoad()                                                          
{
    FRLayout::doPostLoad();

    if ( !g_Transaction->isLoad() ) return; 

    for ( int n = 0; n < vectorItemOIDs.count(); n++ )
    {
        ADObject *p = pForm->ADObject::getObject( vectorItemOIDs.at( n ) );
        Q_ASSERT( p );
        Q_ASSERT( p->inherits( "FRCanvasObject" ) );
        vectorItems.append( (FRCanvasObject*)p ); 
    }
}


