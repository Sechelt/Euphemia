#include "LibInfo.h"
#include "PMRectangle.h"

#include <WText.h>
#include <WPen.h>
#include <WBrush.h>

#include "PMModel.h" 

#include "PMRulesUsedWidget.h"
#include "PMNotesWidget.h"

PMRectangle::PMRectangle( PMModel *pParent )
: DRectangle( pParent ), PMObject( this )
{
#ifdef DEBUG_DESTRUCTORS
    qDebug( "[PAH][%s][%d] CONSTRUCT BEGIN: %s %p", __FILE__, __LINE__, metaObject()->className(), this );
#endif

    // nTextAlign will only be used in the table/view caption and we want the default to be center
    nTextHAlign = Qt::AlignCenter;

    // slate green theme
    font.color = QColor( Qt::black );
    pen.setColor( Qt::black );
    brush.setColor( "#637877" );
    brush.setStyle( Qt::SolidPattern );

    // plain theme
    // pen.setColor( Qt::black );
    // font.color = QColor( Qt::black );
    // brush.setColor( Qt::white );
    // brush.setStyle( Qt::SolidPattern );

#ifdef DEBUG_DESTRUCTORS
    qDebug( "[PAH][%s][%d] CONSTRUCT END: %s %p", __FILE__, __LINE__, metaObject()->className(), this );
#endif
}

PMRectangle::~PMRectangle()
{
#ifdef DEBUG_DESTRUCTORS
    qDebug( "[PAH][%s][%d] DESTRUCT BEGIN: %s %p", __FILE__, __LINE__, metaObject()->className(), this );
#endif

#ifdef DEBUG_DESTRUCTORS
    qDebug( "[PAH][%s][%d] DESTRUCT END: %s %p", __FILE__, __LINE__, metaObject()->className(), this );
#endif
}

AWDataWidget *PMRectangle::getObjectWidget( QWidget *pWidgetParent )
{
    AWDataWidget *p = DRectangle::getObjectWidget( pWidgetParent );

    // remove this because we do not need text (display/alignment)
    p->removeByName( tr("Rectangle") );

    // add these back

    // font
    {
        WTextPanel *pTextPanel = new WTextPanel( getText(), p );
        connect( pTextPanel, SIGNAL(signalChanged(const CBD::CBDText &)), SLOT(slotText(const CBD::CBDText &)) );
        connect( this, SIGNAL(signalChanged(const CBD::CBDText &)), pTextPanel, SLOT(slotRefresh(const CBD::CBDText &)) );
        p->insertTab( 1, pTextPanel, tr("Font") );
    }
    // brush
    {
        WBrushPanel *pBrushPanel = new WBrushPanel( getBrush(), p );
        connect( pBrushPanel, SIGNAL(signalChanged(const QBrush &)), SLOT(slotBrush(const QBrush &)) );
        connect( this, SIGNAL(signalChanged(const QBrush &)), pBrushPanel, SLOT(slotRefresh(const QBrush &)) );
        p->insertTab( 1, pBrushPanel, tr("Brush") );
    }
    // pen
    {
        WPenPanel *pPenPanel = new WPenPanel( getPen(), p );
        connect( pPenPanel, SIGNAL(signalChanged(const QPen &)), SLOT(slotPen(const QPen &)) );
        connect( this, SIGNAL(signalChanged(const QPen &)), pPenPanel, SLOT(slotRefresh(const QPen &)) );
        p->insertTab( 1, pPenPanel, tr("Pen") );
    }

    // add new

    p->insertTab( 1, new PMRulesUsedWidget( this, p ), tr("Rules") );
    p->insertTab( 1, new PMNotesWidget( this, p ), tr("Notes") );

    p->setCurrentIndex( 0 );

    return p;
}

AWPropWidget *PMRectangle::getPropWidget( QWidget *pWidgetParent )
{
    AWPropWidget *pPropWidget = DRectangle::getPropWidget( pWidgetParent );
    return pPropWidget;

}

QDomElement PMRectangle::doSave( QDomDocument *pdomDoc, QDomElement *pdomElemParent )
{
    QDomElement domElemThis = DRectangle::doSave( pdomDoc, pdomElemParent );
    doSavePMObject( pdomDoc, &domElemThis );

    return domElemThis;
}

bool PMRectangle::doLoad( QDomElement *pdomElemThis )
{
    DRectangle::doLoad( pdomElemThis );
    doLoadPMObject( pdomElemThis );

    return true;
}



