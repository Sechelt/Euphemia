#include "LibInfo.h"
#include "FRObject.h"

#include "FRForm.h"
#include "FRFormEditorWidget.h"

//
FRObject::FRObject( FRForm *pForm, const QString &stringName )
    : AWObject( pForm, stringName )
{
    this->pForm = pForm;
    bSelectable = true;
}

FRObject::~FRObject()
{
}

AWDataWidget *FRObject::getObjectWidget( QWidget *pWidgetParent )
{
    AWDataWidget *p = AWObject::getObjectWidget( pWidgetParent );

    p->removeByClass( "AWFactoryWidget" );

    return p;
}

AWPropWidget *FRObject::getPropWidget( QWidget *pWidgetParent )
{
    AWPropWidget *pPropWidget = AWObject::getPropWidget( pWidgetParent );
    return pPropWidget;
}

ADObjectSelectionManager *FRObject::getSelectionManager()
{ 
    return pForm->getSelectionManager(); 
}

//
FRCanvas::FRCanvas( FRForm *pForm, const QString &stringName )
    : FRObject( pForm, stringName )
{
    r = QRect( 0, 0, 50, 50 ); // value better than none
}

FRCanvas::~FRCanvas()
{
    if ( pObject )
    {
        delete pObject;
        pObject = nullptr;
    }
}

void FRCanvas::setGeometryByLayout( const QRect &r )
{
    // layout has already changed geometry on pObject 
    this->r = r;
    signalChangedGeometry( r );
}

AWDataWidget *FRCanvas::getObjectWidget( QWidget *pWidgetParent )
{
    AWDataWidget *p = FRObject::getObjectWidget( pWidgetParent );
    return p;
}

AWPropWidget *FRCanvas::getPropWidget( QWidget *pWidgetParent )
{
    AWPropWidget *pPropWidget = FRObject::getPropWidget( pWidgetParent );
    return pPropWidget;
}

QDomElement FRCanvas::doSave( QDomDocument *pdomDoc, QDomElement *pdomElemParent )   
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
                                                                                     
bool FRCanvas::doLoad( QDomElement *pdomElemThis )                                   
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

void FRCanvas::doDeleteObject()
{
    delete pObject;
    pObject = nullptr;
}


