#include "LibInfo.h"
#include "LMRectangle.h"

#include <WText.h>
#include <WBrush.h>
#include <WPen.h>

#include "LMModel.h" 
#include "LMRulesUsedWidget.h"
#include "LMNotesWidget.h"

LMRectangle::LMRectangle( LMModel *pParent )
: DRectangle( pParent ), LMObject( this )
{
#ifdef DEBUG_DESTRUCTORS
    qDebug( "[PAH][%s][%d] CONSTRUCT BEGIN: %s %p", __FILE__, __LINE__, metaObject()->className(), this );
#endif

    // nTextAlign will only be used in the entity/inherit caption and we want the default to be center
    nTextHAlign = Qt::AlignCenter;

    // dark purple theme
    font.color = QColor( Qt::white );
    pen.setColor( "#0000ff" );
    brush.setColor( "#9932cc" );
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

LMRectangle::~LMRectangle()
{
#ifdef DEBUG_DESTRUCTORS
    qDebug( "[PAH][%s][%d] DESTRUCT BEGIN: %s %p", __FILE__, __LINE__, metaObject()->className(), this );
#endif

#ifdef DEBUG_DESTRUCTORS
    qDebug( "[PAH][%s][%d] DESTRUCT END: %s %p", __FILE__, __LINE__, metaObject()->className(), this );
#endif
}

AWDataWidget *LMRectangle::getObjectWidget( QWidget *pWidgetParent )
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
    p->insertTab( 1, new LMRulesUsedWidget( this, p ), tr("Rules") );
    p->insertTab( 1, new LMNotesWidget( this, p ), tr("Notes") );

    p->setCurrentIndex( 0 );

    return p;
}

AWPropWidget *LMRectangle::getPropWidget( QWidget *pWidgetParent )
{
    AWPropWidget *p = DRectangle::getPropWidget( pWidgetParent );

    p->removeWidget( tr("Text") );
    p->removeWidget( tr("Layout") );

    p->addWidget( tr("Notes"), new LMNotesWidget( this, p ) );
    // LMRulesUsedWidget does not handle its objects being disconnected and/or delete from elsewhere
    // p->addWidget( tr("Rules"), new LMRulesUsedWidget( this, p ) );

    return p;

}

QDomElement LMRectangle::doSave( QDomDocument *pdomDoc, QDomElement *pdomElemParent )
{
    QDomElement domElemThis = DRectangle::doSave( pdomDoc, pdomElemParent );
    doSaveLMObject( pdomDoc, &domElemThis );

    return domElemThis;
}

bool LMRectangle::doLoad( QDomElement *pdomElemThis )
{
    DRectangle::doLoad( pdomElemThis );
    doLoadLMObject( pdomElemThis );

    return true;
}




