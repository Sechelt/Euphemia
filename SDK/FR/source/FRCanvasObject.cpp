#include "LibInfo.h"
#include "FRCanvasObject.h"

#include "FRForm.h"
#include "FRFormEditorWidget.h"

FRCanvasObject::FRCanvasObject( FRForm *pForm, const QString &stringName )
    : FRObject( pForm, stringName )
{
    r = QRect( 0, 0, 50, 50 ); // value better than none
}

FRCanvasObject::~FRCanvasObject()
{
    if ( pObject )
    {
        delete pObject;
        pObject = nullptr;
    }
}

void FRCanvasObject::setGeometryByLayout( const QRect &r )
{
    // layout has already changed geometry on pObject 
    // we just accept it
    this->r = r;
    signalChangedGeometry( r );
}

AWDataWidget *FRCanvasObject::getObjectWidget( QWidget *pWidgetParent )
{
    AWDataWidget *p = FRObject::getObjectWidget( pWidgetParent );
    return p;
}

AWPropWidget *FRCanvasObject::getPropWidget( QWidget *pWidgetParent )
{
    AWPropWidget *pPropWidget = FRObject::getPropWidget( pWidgetParent );
    return pPropWidget;
}

QDomElement FRCanvasObject::doSave( QDomDocument *pdomDoc, QDomElement *pdomElemParent )   
{                                                                                    
    QDomElement domElemThis = AWObject::doSave( pdomDoc, pdomElemParent );           

    // pos
    domElemThis.setAttribute( "x", r.left() );
    domElemThis.setAttribute( "y", r.top() );
    // size
    domElemThis.setAttribute( "Width", r.width() );
    domElemThis.setAttribute( "Height", r.height() );

    return domElemThis;                                                              
}                                                                                    
                                                                                     
bool FRCanvasObject::doLoad( QDomElement *pdomElemThis )                                   
{                                                                                    
   AWObject::doLoad( pdomElemThis );                                                

   // pos
   r.setLeft( pdomElemThis->attribute( "x", "10" ).toInt() ); 
   r.setTop( pdomElemThis->attribute( "y", "10" ).toInt() );
   // size
   r.setWidth( pdomElemThis->attribute( "Width", "100" ).toInt() );
   r.setHeight( pdomElemThis->attribute( "Height", "100" ).toInt() );

   return true;                                                                     
}                                                                                    

void FRCanvasObject::doDeleteObject()
{
    delete pObject;
    pObject = nullptr;
}


