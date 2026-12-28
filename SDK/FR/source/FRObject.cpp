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


