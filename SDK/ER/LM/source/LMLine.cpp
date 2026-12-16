#include "LibInfo.h"
#include "LMLine.h"

#include "LMModel.h" 
#include "LMRulesUsedWidget.h"
#include "LMNotesWidget.h"
#include "LMLineWidget.h"

LMLine::LMLine( LMModel *pParent )
: DLinePoly( pParent ), LMObject( this )
{
#ifdef DEBUG_DESTRUCTORS
    qDebug( "[PAH][%s][%d] CONSTRUCT BEGIN: %s %p", __FILE__, __LINE__, metaObject()->className(), this );
#endif

    // dark purple theme
    font.color = QColor( Qt::black );
    pen.setColor( "#0000ff" );
    brush.setColor( "#9932cc" );
    brush.setStyle( Qt::SolidPattern );

    // we should always be truncated
    bTruncateBegin = true;
    bTruncateEnd = true;

#ifdef DEBUG_DESTRUCTORS
    qDebug( "[PAH][%s][%d] CONSTRUCT END: %s %p", __FILE__, __LINE__, metaObject()->className(), this );
#endif
}

LMLine::~LMLine()
{
#ifdef DEBUG_DESTRUCTORS
    qDebug( "[PAH][%s][%d] DESTRUCT BEGIN: %s %p", __FILE__, __LINE__, metaObject()->className(), this );
#endif

#ifdef DEBUG_DESTRUCTORS
    qDebug( "[PAH][%s][%d] DESTRUCT END: %s %p", __FILE__, __LINE__, metaObject()->className(), this );
#endif
}

AWDataWidget *LMLine::getObjectWidget( QWidget *pWidgetParent )
{
    AWDataWidget *p = DLinePoly::getObjectWidget( pWidgetParent );

    // remove this because we do not need text (display/alignment)
    p->removeByName( tr("Line") );

    // add new
    p->insertTab( 1, new LMRulesUsedWidget( this, p ), tr("Rules") );
    p->insertTab( 1, new LMNotesWidget( this, p ), tr("Notes") );
    p->insertTab( 1, new LMLineWidget( this, p ), tr("Line") );

    p->setCurrentIndex( 0 );

    return p;
}

AWPropWidget *LMLine::getPropWidget( QWidget *pWidgetParent )
{
    AWPropWidget *p = DLinePoly::getPropWidget( pWidgetParent );

    p->removeWidget( tr("Text") );

    p->addWidget( tr("Notes"), new LMNotesWidget( this, p ) );
    // LMRulesUsedWidget does not handle its objects being disconnected and/or delete from elsewhere
    // p->addWidget( tr("Rules"), new LMRulesUsedWidget( this, p ) );

    return p;

}

QDomElement LMLine::doSave( QDomDocument *pdomDoc, QDomElement *pdomElemParent )
{
    QDomElement domElemThis = DLinePoly::doSave( pdomDoc, pdomElemParent );
    doSaveLMObject( pdomDoc, &domElemThis );

    return domElemThis;
}

bool LMLine::doLoad( QDomElement *pdomElemThis )
{
    DLinePoly::doLoad( pdomElemThis );
    doLoadLMObject( pdomElemThis );

    return true;
}




