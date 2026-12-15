#include "LibInfo.h"
#include "LMNotesWidget.h"

LMNotesWidget::LMNotesWidget( LMObject *pObject, QWidget *pParent )
    : QTabWidget( pParent )
{
    pTextEditDescription = new QTextEdit( this );
    pTextEditDescription->setPlainText( pObject->getDescription() );
    connect( pTextEditDescription, SIGNAL(textChanged()), SLOT(slotDescription()) );
    addTab( pTextEditDescription, tr("Description") );
     
    pTextEditAnnotation = new QTextEdit( this );
    pTextEditAnnotation->setPlainText( pObject->getAnnotation() );
    connect( pTextEditAnnotation, SIGNAL(textChanged()), SLOT(slotAnnotation()) );
    addTab( pTextEditAnnotation, tr("Annotation") );
}

void LMNotesWidget::slotDescription()  
{
    pObject->setDescription( pTextEditDescription->toPlainText() );
}

void LMNotesWidget::slotAnnotation()   
{ 
    pObject->setAnnotation( pTextEditAnnotation->toPlainText() );
}

