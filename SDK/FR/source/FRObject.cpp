#include "LibInfo.h"
#include "FRObject.h"

#include "FRForm.h"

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
    return p;
}

AWPropWidget *FRObject::getPropWidget( QWidget *pWidgetParent )
{
    AWPropWidget *pPropWidget = AWObject::getPropWidget( pWidgetParent );
    return pPropWidget;
}

//
FRCanvas::FRCanvas( FRForm *pForm, const QString &stringName )
    : FRObject( pForm, stringName )
{
    r = QRect( 0, 0, 32, 32 ); // value better than none
}

FRCanvas::~FRCanvas()
{
    if ( pObject )
    {
        delete pObject;
        pObject = nullptr;
    }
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

void FRCanvas::doDeleteObject()
{
    delete pObject;
    pObject = nullptr;
}

//
FRWidget::FRWidget( FRForm *pForm, const QString &stringName )
    : FRCanvas( pForm, stringName )
{
}

FRWidget::~FRWidget()
{
}

void FRWidget::setPos( const QPoint &point )
{
   r.moveTopLeft( point );
   if ( !pObject ) return;
   QWidget *pWidget = (QWidget*)pObject;
   pWidget->setGeometry( r );
}

void FRWidget::setGeometry( const QRect &rect )
{
   r = rect;
   if ( !pObject ) return;
   QWidget *pWidget = (QWidget*)pObject;
   pWidget->setGeometry( r );
}

void FRWidget::setVisible( bool b )
{
   if ( !pObject ) return;
   ((QWidget *)pObject)->setVisible( b );
}

void FRWidget::doCreateObject( FRFormEditorCanvas *pParent )
{
//    pObject = new QWidget( pParent );
}


