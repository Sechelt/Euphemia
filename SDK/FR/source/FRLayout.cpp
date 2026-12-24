#include "LibInfo.h"
#include "FRLayout.h"

#include "FRForm.h"

FRLayout::FRLayout( FRForm *pForm, const QString &stringName )
    : FRCanvas( pForm, stringName )
{
}

FRLayout::~FRLayout()
{
}

// our geometry in editor coords
// our layout geometry in pWidget coords - even for nested layouts
void FRLayout::setGeometry( const QRect &rect )
{
    r = rect;
    if ( pWidget )
    {
        pWidget->setGeometry( r );
    }
    else
    {
        // break out of parent layout?
    }

    emit signalChangedGeometry( r );
}

// our geometry in editor coords
// our layout geometry in pWidget coords - even for nested layouts
QRect FRLayout::getGeometry()
{
    return r;
}

QLayout *FRLayout::getLayout()
{
    if ( !pObject ) return nullptr;
    QLayout *pLayout = (QLayout*)pObject;
    return qobject_cast<QLayout*>(pLayout->parent());
}

// our geometry in editor coords
// our layout geometry in pWidget coords - even for nested layouts
void FRLayout::slotGeometry( const QRect &rect )
{
    if ( rect == getGeometry() ) return;
    setGeometry( rect );
    setModified();
}

void FRLayout::doPostCreateObject()
{
    Q_ASSERT( pObject );

    if ( pWidget )
        pWidget->setGeometry( getGeometry() );

//    QLayout *pLayout = (QLayout *)pObject;
//    pLayout->installEventFilter( this );
}

// Catch geometry changes to QLayout. This may be caused by;
// - mouse manipulation driven by FRForm through FRWidget::slotGeometry
// - layout manipulation driven by a QLayout
/*
bool FRLayout::eventFilter( QObject *p, QEvent *pEvent )
{
    if ( p != pObject ) return FRCanvas::eventFilter( p, pEvent );

    QLayout *pLayout = qobject_cast<QLayout *>( p );

    if ( pEvent->type() == QEvent::Move )
    {
        bool bReturn = FRCanvas::eventFilter( p, pEvent );
        slotGeometry( pLayout->geometry() ); // use slot not set to avoid looping
        return bReturn;
    } 
    else if ( pEvent->type() == QEvent::Resize ) 
    {
        bool bReturn = FRCanvas::eventFilter( p, pEvent );
        slotGeometry( pLayout->geometry() ); // use slot not set to avoid looping
        return bReturn;
    }

    return FRCanvas::eventFilter( p, pEvent );
}
*/

