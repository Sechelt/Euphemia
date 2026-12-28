#include "LibInfo.h"
#include "FRLayout.h"

#include "FRForm.h"
#include "FRFormEditorWidget.h"

FRLayout::FRLayout( FRForm *pForm, const QString &stringName )
    : FRCanvasObject( pForm, stringName )
{
}

FRLayout::~FRLayout()
{
}

void FRLayout::setGeometry( const QRect &rect )
{
    // editor object?
    if ( pObject )
    {
        // we are 'floating'?
        if ( pWidget )
        {
            r = rect;
            pWidget->setGeometry( r );
        }
        else
        {
            // then we must be a nested layout
            // so we are 'managed' - we can not set the geometry
            // but the parent layout will via \sa setGeometryByLayout
        }
    }
    else
    {
        r = rect;
    }

    emit signalChangedGeometry( r );
}

QMenu *FRLayout::getContextMenu( QWidget *pParent )
{
    QMenu *pMenu = AWObject::getContextMenu( pParent );

    if ( isRoot() )
    {
        for ( QAction *pAction : pMenu->actions() ) 
        {
            if ( pAction->text() == tr("Delete") ) 
            {
                pMenu->removeAction( pAction );
                break;
            }
        }
    }

    return pMenu; // caller invokes and then deletes
}

/*
QLayout *FRLayout::getLayout()
{
    if ( !pObject ) return nullptr;
    QLayout *pLayout = (QLayout*)pObject;
    return qobject_cast<QLayout*>(pLayout->parent());
}
*/

QDomElement FRLayout::doSave( QDomDocument *pdomDoc, QDomElement *pdomElemParent )   
{                                                                                    
    QDomElement domElemThis = FRCanvasObject::doSave( pdomDoc, pdomElemParent );           

    if ( bRoot ) domElemThis.setAttribute( "Root", "1" );

    return domElemThis;                                                              
}                                                                                    
                                                                                     
bool FRLayout::doLoad( QDomElement *pdomElemThis )                                   
{                                                                                    
   FRCanvasObject::doLoad( pdomElemThis );                                                

   bRoot = pdomElemThis->attribute( "Root", "0" ).toInt(); 

   return true;                                                                     
}                                                                                    

// our geometry in editor coords
void FRLayout::slotGeometry( const QRect &rect )
{
    if ( rect == getGeometry() ) return;
    setGeometry( rect );
    setModified();
}

void FRLayout::doPostCreateObject( FRFormEditorCanvas *pParent )
{
    Q_ASSERT( pObject );

    if ( pWidget )
        pWidget->setGeometry( getGeometry() );
    pParent->getOverlay()->raise();
}


