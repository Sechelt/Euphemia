#include "LibInfo.h"

#include <WGeometryWidget.h>
#include <WLayoutWidget.h>

#include "FRWidget.h"

#include "FRForm.h"
#include "FRFormEditorWidget.h"

FRWidget::FRWidget( FRForm *pForm, const QString &stringName )
    : FRCanvas( pForm, stringName )
{
}

FRWidget::~FRWidget()
{
}

void FRWidget::setVisible( bool b )
{
   if ( !pObject ) return;
   ((QWidget *)pObject)->setVisible( b );
}

void FRWidget::setGeometry( const QRect &rect )
{
   r = rect;
   if ( pObject )
   {
       QWidget *pWidget = (QWidget*)pObject;
       pWidget->setGeometry( r );
   }
   emit signalChangedGeometry( r );
}

void FRWidget::setSizePolicy( const QSizePolicy &t )
{
    sizePolicy = t;
    if ( pObject )
    {
        QWidget *pWidget = (QWidget*)pObject;
        pWidget->setSizePolicy( sizePolicy );
    }
    emit signalChangedSizePolicy( sizePolicy );
}

void FRWidget::setSizeConstraints( const QSize &sizeMin, const QSize &sizeMax )
{
    sizeMinimum = sizeMin;
    sizeMaximum = sizeMax;
    if ( pObject )
    {
        QWidget *pWidget = (QWidget*)pObject;
        pWidget->setMinimumSize( sizeMin );
        pWidget->setMaximumSize( sizeMax );
    }
    emit signalChangedSizeConstraints( sizeMinimum, sizeMaximum );
}

void FRWidget::setSizeIncrement( const QSize &size )
{
    sizeIncrement = size;
    if ( pObject )
    {
        QWidget *pWidget = (QWidget*)pObject;
        pWidget->setSizeIncrement( sizeIncrement );
    }
    emit signalChangedSizeIncrement( sizeIncrement );
}

void FRWidget::setMargins( const QMargins &m )
{
    margins = m;
    if ( pObject )
    {
        QWidget *pWidget = (QWidget*)pObject;
        pWidget->setContentsMargins( margins );
    }
    emit signalChangedMargins( margins );
}

AWDataWidget *FRWidget::getObjectWidget( QWidget *pWidgetParent )
{
    AWDataWidget *p = FRCanvas::getObjectWidget( pWidgetParent );

    return p;
}

AWPropWidget *FRWidget::getPropWidget( QWidget *pWidgetParent )
{
    AWPropWidget *pPropWidget = FRCanvas::getPropWidget( pWidgetParent );

    // geometry
    {
        WGeometryWidgetInt *p = new WGeometryWidgetInt( getGeometry(), pPropWidget );
        connect( p, SIGNAL(signalChangedGeometry(const QRect &)), this, SLOT(slotGeometry(const QRect &)) );
        connect( this, SIGNAL(signalChangedGeometry(const QRect &)), p, SLOT(slotGeometry(const QRect &)) );
        pPropWidget->addWidget( tr("Geometry"), p );
    }
    // layout
    {
        WLayoutWidgetInt *p = new WLayoutWidgetInt( pPropWidget );
        // size policy
        p->setSizePolicy( getSizePolicy() );
        connect( p, SIGNAL(signalChangedSizePolicy(const QSizePolicy &)), this, SLOT(slotSizePolicy(const QSizePolicy &)) );
        connect( this, SIGNAL(signalChangedSizePolicy(const QSizePolicy &)), p, SLOT(slotSizePolicy(const QSizePolicy &)) );
        // margins
        p->setMargins( margins );
        connect( p, SIGNAL(signalChangedMargins(const QMargins &)), this, SLOT(slotMargins(const QMargins &)) );
        connect( this, SIGNAL(signalChangedMargins(const QMargins &)), p, SLOT(slotMargins(const QMargins &)) );
        // constraints
        p->setSizeConstraints( getSizeMinimum(), getSizeMaximum() );
        connect( p, SIGNAL(signalChangedSizeConstraints(const QSize &,const QSize &)), this, SLOT(slotSizeConstraints(const QSize &,const QSize &)) );
        connect( this, SIGNAL(signalChangedSizeConstraints(const QSize &,const QSize &)), p, SLOT(slotSizeConstraints(const QSize &,const QSize &)) );
        // increment
        p->setSizeIncrement( getSizeIncrement() );
        connect( p, SIGNAL(signalChangedSizeIncrement(const QSize &)), this, SLOT(slotSizeIncrement(const QSize &)) );
        connect( this, SIGNAL(signalChangedSizeIncrement(const QSize &)), p, SLOT(slotSizeIncrement(const QSize &)) );

        pPropWidget->addWidget( tr("Layout"), p );
    }

    return pPropWidget;
}

// QWidget has no easy means to return what layout (if any) it is in
// -    we could keep track of the layout as the widget is added/removed 
//      but we search for it instead
QLayout *FRWidget::getLayout() 
{
    return getParentLayout( (QWidget*)pObject );
}

QDomElement FRWidget::doSave( QDomDocument *pdomDoc, QDomElement *pdomElemParent )
{
    QDomElement domElemThis = FRCanvas::doSave( pdomDoc, pdomElemParent );

    domElemThis.setAttribute( "SizeConstraintsNull", bSizeConstraintsNull );

    if ( !bSizeConstraintsNull )
    {
        // size policy
        domElemThis.setAttribute( "SizePolicy.x", sizePolicy.horizontalPolicy() );
        domElemThis.setAttribute( "SizePolicy.y", sizePolicy.verticalPolicy() );
        // size constraints
        domElemThis.setAttribute( "Min.x", sizeMinimum.width() );
        domElemThis.setAttribute( "Min.y", sizeMinimum.height() );
        domElemThis.setAttribute( "Max.x", sizeMaximum.width() );
        domElemThis.setAttribute( "Max.y", sizeMaximum.height() );
        // size increment
        domElemThis.setAttribute( "Inc.x", sizeIncrement.width() );
        domElemThis.setAttribute( "Inc.y", sizeIncrement.height() );
        // margins
        domElemThis.setAttribute( "Margin.N", margins.top() );
        domElemThis.setAttribute( "Margin.S", margins.bottom() );
        domElemThis.setAttribute( "Margin.W", margins.left() );
        domElemThis.setAttribute( "Margin.E", margins.right() );
    }

    return domElemThis;
}

bool FRWidget::doLoad( QDomElement *pdomElemThis )
{
    FRCanvas::doLoad( pdomElemThis );

    QString stringAttribute;

    bSizeConstraintsNull = pdomElemThis->attribute( "SizeConstraintsNull", "1" ).toInt();

    if ( !bSizeConstraintsNull )
    {
        // size policy
        sizePolicy.setHorizontalPolicy( (QSizePolicy::Policy)(pdomElemThis->attribute( "SizePolicy.x", "0" ).toInt()) );
        sizePolicy.setVerticalPolicy( (QSizePolicy::Policy)(pdomElemThis->attribute( "SizePolicy.y", "0" ).toInt()) );
        // size constraints
        sizeMinimum.setWidth( pdomElemThis->attribute( "Min.x", "0" ).toInt() );
        sizeMinimum.setHeight( pdomElemThis->attribute( "Min.y", "0" ).toInt() );
        sizeMaximum.setWidth( pdomElemThis->attribute( "Max.x", "0" ).toInt() );
        sizeMaximum.setHeight( pdomElemThis->attribute( "Max.y", "0" ).toInt() );
        // size increment
        sizeIncrement.setWidth( pdomElemThis->attribute( "Inc.x", "0" ).toInt() );
        sizeIncrement.setHeight( pdomElemThis->attribute( "Inc.y", "0" ).toInt() );
        // margins
        margins.setTop( pdomElemThis->attribute( "Margin.N", "0" ).toInt() );
        margins.setBottom( pdomElemThis->attribute( "Margin.S", "0" ).toInt() );
        margins.setLeft( pdomElemThis->attribute( "Margin.W", "0" ).toInt() );
        margins.setRight( pdomElemThis->attribute( "Margin.E", "0" ).toInt() );
    }

    return true;
}

void FRWidget::slotGeometry( const QRect &rect )
{
    if ( rect == getGeometry() ) return;
    setGeometry( rect );
    setModified();
}

void FRWidget::slotSizePolicy( const QSizePolicy &t )
{
    if ( t == sizePolicy ) return;
    setSizePolicy( t );
    setModified();
}

void FRWidget::slotSizeConstraints( const QSize &sizeMin, const QSize &sizeMax )
{
    if ( sizeMin == sizeMinimum && sizeMax == sizeMaximum ) return;
    setSizeConstraints( sizeMin, sizeMax );
    setModified();
}

void FRWidget::slotSizeIncrement( const QSize &size )
{
    if ( size == sizeIncrement ) return;
    setSizeIncrement( size );
    setModified();
}

void FRWidget::slotMargins( const QMargins &m )
{
    if ( m == margins ) return;
    setMargins( m );
    setModified();
}

QLayout *FRWidget::getParentLayout( QWidget *pWidget, QLayout *pLayout )
{
    if ( !pWidget || !pWidget->parentWidget() ) return nullptr;
    if ( !pLayout ) 
    {
        pLayout = pWidget->parentWidget()->layout();
        if ( !pLayout ) return nullptr;
    }

    for ( int i = 0; i < pLayout->count(); ++i ) 
    {
        QLayoutItem *pItem = pLayout->itemAt( i );
        if ( pItem->widget() == pWidget ) 
        {
            return pLayout;
        }
        if ( pItem->layout() ) 
        {
            if ( QLayout *p = getParentLayout( pWidget, pItem->layout() ) ) 
            {
                return p;
            }
        }
    }
    return nullptr;
}

void FRWidget::doPostCreateObject( FRFormEditorCanvas *pParent )
{
    Q_ASSERT( pObject );
    QWidget *pWidget = (QWidget*)pObject;

    pWidget->setGeometry( getGeometry() );

    if ( bSizeConstraintsNull )
    {
        // adopt size constraint defaults from widget
        sizePolicy      = pWidget->sizePolicy();
        sizeMinimum     = pWidget->minimumSize();
        sizeMaximum     = pWidget->maximumSize();
        sizeIncrement   = pWidget->sizeIncrement();
        bSizeConstraintsNull = false;
    }
    else
    {
        // set size constraints
        pWidget->setSizePolicy( sizePolicy );
        pWidget->setMinimumSize( sizeMinimum );
        pWidget->setMaximumSize( sizeMaximum );
        pWidget->setSizeIncrement( sizeIncrement );
    }

//    pWidget->setEnabled( false );
    pWidget->setAttribute( Qt::WA_TransparentForMouseEvents );
    pWidget->setVisible( true );
    pParent->getOverlay()->raise();
    pWidget->installEventFilter( this );
}

// Catch geometry changes to QWidget. This may be caused by;
// - mouse manipulation driven by FRForm through FRWidget::slotGeometry
// - layout manipulation driven by a QLayout
bool FRWidget::eventFilter( QObject *p, QEvent *pEvent )
{
    // we only care if its from our pObject
    if ( p != pObject ) 
        return FRCanvas::eventFilter( p, pEvent );

    // we only care when we are being managed by a layout
    if ( !inLayout() )
        return FRCanvas::eventFilter( p, pEvent );

    // only care about these events
    QWidget *pWidget = qobject_cast<QWidget *>( p );
    if ( pEvent->type() == QEvent::Move )
    {
        bool bReturn = FRCanvas::eventFilter( p, pEvent );
        setGeometryByLayout( pWidget->geometry() ); 
        return bReturn;
    } 
    else if ( pEvent->type() == QEvent::Resize ) 
    {
        bool bReturn = FRCanvas::eventFilter( p, pEvent );
        setGeometryByLayout( pWidget->geometry() ); 
        return bReturn;
    }

    // pass through
    return FRCanvas::eventFilter( p, pEvent );
}


