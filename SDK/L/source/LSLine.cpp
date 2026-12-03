/*
 * Copyright 2020-2026, Peter Harvey <pharvey@codebydesign.com>
 * All rights reserved.
 *
 * This file is part of the Blue codebase.
 * [placeholder]
 *
 */

#include "LibInfo.h"
#include "LSLine.h"
#include "LSObject.h"

/****************************************************************
 * LSLine
 ****************************************************************/
LSLine::LSLine()
{
}

void LSLine::setBegin( LineEndStyles n )
{
    if ( n == nBegin ) return;
    nBegin = n;
    nBegin2 = n;
    emit signalChanged();
}

void LSLine::setEnd( LineEndStyles n )
{
    if ( n == nEnd ) return;
    nEnd = n;
    nEnd2 = n;
    emit signalChanged();
}

void LSLine::setBeginSize( qreal n )
{
    if ( n == nBeginSize ) return;
    nBeginSize = n;
    nBeginSize2 = n;
    emit signalChanged();
}

void LSLine::setEndSize( qreal n )
{
    if ( n == nEndSize ) return;
    nEndSize = n;
    nEndSize2 = n;
    emit signalChanged();
}

void LSLine::setSelected( LineEndStyles nBegin, LineEndStyles nEnd, qreal nBeginSize, qreal nEndSize )
{
    this->nBegin    = nBegin;
    this->nEnd      = nEnd;
    this->nBeginSize= nBeginSize;
    this->nEndSize  = nEndSize;
    emit signalSync();
}

QWidget *LSLine::getButton( QWidget *pParent )
{
    return new LSLineButton( pParent );
}

QWidget *LSLine::getToolBar( QWidget *pParent )
{
    return new LSLineToolBar( pParent );
}

QWidget *LSLine::getPanel( QWidget *pParent )
{
    return new LSLinePanel( pParent );
}

QWidget *LSLine::getSwatch( QWidget *pParent )
{
    return new LSLineSwatch( pParent );
}

QWidget *LSLine::getAdditionalPanels( QWidget *pParent )
{
    // do NOT include our own panel
    QToolBox *p = new QToolBox( pParent );

    // could just instantiate the setting editor classes but 
    // lets get them from the global setting instance for better code resiliency
    SSetting *  pSettingPen        = g_SSettings->getSetting( "SPen" );         Q_ASSERT( pSettingPen );
    SSetting *  pSettingTextFormat = g_SSettings->getSetting( "SText" );        Q_ASSERT( pSettingTextFormat );
    SSetting *  pSettingTextContent= g_SSettings->getSetting( "STextContent" ); Q_ASSERT( pSettingTextContent );
    SSetting *  pSettingRender     = g_SSettings->getSetting( "LSRender" );     Q_ASSERT( pSettingRender );

    QWidget *pPanelPen        = pSettingPen->getPanel( p ); 
    QWidget *pPanelTextFormat = pSettingTextFormat->getPanel( p ); 
    QWidget *pPanelTextContent= pSettingTextContent->getPanel( p ); 
    QWidget *pPanelRender     = pSettingRender->getPanel( p );

    if ( pPanelPen )            p->addItem( pPanelPen, QIcon(), "Pen" );                    else qWarning( "[%s][%s][%d] WARNING: expected a panel but got a nullptr.\n", __FILE__, __FUNCTION__, __LINE__ );
    if ( pPanelTextFormat )     p->addItem( pPanelTextFormat, QIcon(), "Text Format" );     else qWarning( "[%s][%s][%d] WARNING: expected a panel but got a nullptr.\n", __FILE__, __FUNCTION__, __LINE__ );
    if ( pPanelTextContent )    p->addItem( pPanelTextContent, QIcon(), "Text Content" );   else qWarning( "[%s][%s][%d] WARNING: expected a panel but got a nullptr.\n", __FILE__, __FUNCTION__, __LINE__ );
    if ( pPanelRender )         p->addItem( pPanelRender, QIcon(), "Render" );              else qWarning( "[%s][%s][%d] WARNING: expected a panel but got a nullptr.\n", __FILE__, __FUNCTION__, __LINE__ );

    return p;
}

void LSLine::doDialog( QWidget *pParent )
{
    SDialog dialog( pParent, metaObject()->className(), tr("Line"), getPanelDialog( nullptr ) );
    dialog.exec();
}

void LSLine::doReset()
{
    nBegin      = nBegin2;    
    nEnd        = nEnd2;      
    nBeginSize  = nBeginSize2;
    nEndSize    = nEndSize2;  

    emit signalSync();
}

void LSLine::doSave( QDomDocument *pdomDoc, QDomElement *pdomElem )
{
    Q_UNUSED(pdomElem);

    QDomElement domElem = pdomDoc->createElement( "LSLine" );

    domElem.setAttribute( "Begin", nBegin );
    domElem.setAttribute( "End", nEnd );
    domElem.setAttribute( "BeginSize", nBeginSize );
    domElem.setAttribute( "EndSize", nEndSize );
}

void LSLine::doLoad( QDomElement *pdomElem )
{
    nBegin = LineEndStyles(pdomElem->attribute( "Begin", QString::number( int(nBegin) ) ).toInt());
    nEnd = LineEndStyles(pdomElem->attribute( "End", QString::number( int(nEnd) ) ).toInt());
    nBeginSize = pdomElem->attribute( "BeginSize", "5" ).toDouble(); 
    nEndSize = pdomElem->attribute( "EndSize", "5" ).toDouble(); 
}

/****************************************************************
 * LSLineButton
 ****************************************************************/
LSLineButton::LSLineButton( QWidget *pParent )
    : QToolButton( pParent )
{
    setObjectName( "LSLineButton" );
    setWindowTitle( tr("Line Button") );

    pSetting = (LSLine*)g_SSettings->getSetting( "LSLine" ); Q_ASSERT( pSetting );

    setIcon( getIcon() );

    connect( pSetting, SIGNAL(signalChanged()), SLOT(slotRefresh()) );
    connect( pSetting, SIGNAL(signalSync()), SLOT(slotRefresh()) );
    connect( this, SIGNAL(clicked()), SLOT(slotClicked()) );
}

void LSLineButton::slotRefresh()
{
    setIcon( getIcon() );
}

void LSLineButton::slotClicked()
{
    pSetting->doDialog( this );
}

QPixmap LSLineButton::getIcon()
{
    // dynamic

    /*
    QPixmap pixmap( ":W/Pen16" );
    QPainter p( &pixmap );
    p.fillRect( QRect( 0, 13, 16, 5 ), pLine->getValue().color() );
    return pixmap;
    */

    // static
    return QPixmap( ":W/Arrow" );
}

/****************************************************************
 * LSLineToolBar
 ****************************************************************/
LSLineToolBar::LSLineToolBar( QWidget *pParent )
    : QWidget( pParent )
{
    setObjectName( "LSLineToolBar" );

    pSetting = (LSLine*)g_SSettings->getSetting( "LSLine" ); Q_ASSERT( pSetting );

    QHBoxLayout *pLayout = new QHBoxLayout( this );

    pBegin = new QComboBox( this );
    pBegin->addItem( "None", LSLine::LineEndNone );
    pBegin->addItem( "Arrow", LSLine::LineEndArrow );
    pBegin->addItem( "Ball", LSLine::LineEndBall );
    pBegin->setCurrentIndex( pBegin->findData( (int)pSetting->getBegin() ) );
    pBegin->setToolTip( tr("beginning of line") );
    pLayout->addWidget( pBegin );
    connect( pBegin, SIGNAL(currentIndexChanged(int)), SLOT(slotBegin(int)) );

    pBeginSize = new QDoubleSpinBox( this );
    pBeginSize->setToolTip( tr("size of begin") );
    pBeginSize->setMinimum( 5 );
    pBeginSize->setMaximum( 100 );
    pBeginSize->setValue( pSetting->getBeginSize() );
    pLayout->addWidget( pBeginSize );
    connect( pBeginSize, SIGNAL(valueChanged(qreal)), SLOT(slotBeginSize(qreal)) );

    pEnd = new QComboBox( this );
    pEnd->addItem( "None", LSLine::LineEndNone );
    pEnd->addItem( "Arrow", LSLine::LineEndArrow );
    pEnd->addItem( "Ball", LSLine::LineEndBall );
    pEnd->setCurrentIndex( pEnd->findData( (int)pSetting->getEnd() ) );
    pEnd->setToolTip( tr("end of line") );
    pLayout->addWidget( pEnd );
    connect( pEnd, SIGNAL(currentIndexChanged(int)), SLOT(slotEnd(int)) );

    pEndSize = new QDoubleSpinBox( this );
    pEndSize->setToolTip( tr("size of end") );
    pEndSize->setMinimum( 5 );
    pEndSize->setMaximum( 100 );
    pEndSize->setValue( pSetting->getEndSize() );
    pLayout->addWidget( pEndSize );
    connect( pEndSize, SIGNAL(valueChanged(qreal)), SLOT(slotEndSize(qreal)) );

    {
        //
        pMore = new QToolButton( this );
        pMore->setToolTip( tr("more") );
        pMore->setText( ":" );
        connect( pMore, SIGNAL(clicked()), SLOT(slotMore()) );
        // add popup arrow to invoke panel as a popup window
        QMenu *pMenu = new QMenu( pMore );
        QWidget *pPopUp = pSetting->getPanelPopUp( pMenu );
        if ( pPopUp )
        {
            QWidgetAction *pWidgetAction = new QWidgetAction( pMenu );
            pWidgetAction->setDefaultWidget( pPopUp );
            pMenu->addAction( pWidgetAction );
            pMore->setMenu( pMenu );
            pMore->setPopupMode( QToolButton::MenuButtonPopup );
        }
        else
            delete pMenu;

        pLayout->addWidget( pMore );
    }

    pLayout->addStretch( 11 );

    connect( pSetting, SIGNAL(signalChanged()), SLOT(slotRefresh()) );
    connect( pSetting, SIGNAL(signalSync()), SLOT(slotRefresh()) );
}

void LSLineToolBar::slotRefresh()
{
    pBegin->setCurrentIndex( pBegin->findData( (int)pSetting->getBegin() ) );
    pBeginSize->setValue( pSetting->getBeginSize() );

    pEnd->setCurrentIndex( pEnd->findData( (int)pSetting->getEnd() ) );
    pEndSize->setValue( pSetting->getEndSize() );
}

void LSLineToolBar::slotBegin( int n )
{
    pSetting->setBegin( (LSLine::LineEndStyles)pBegin->itemData( n ).toInt() );
}

void LSLineToolBar::slotBeginSize( qreal n )
{
    pSetting->setBeginSize( n );
}

void LSLineToolBar::slotEnd( int n )
{
    pSetting->setEnd( (LSLine::LineEndStyles)pEnd->itemData( n ).toInt() );
}

void LSLineToolBar::slotEndSize( qreal n )
{
    pSetting->setEndSize( n );
}

void LSLineToolBar::slotMore()
{
    pSetting->doDialog( this );
}

/****************************************************************
 * LSLinePanel
 ****************************************************************/
LSLinePanel::LSLinePanel( QWidget *pParent )
    : QWidget( pParent )
{
    setObjectName( "LSLinePanel" );
    setWindowTitle( tr("Line") );

    pSetting = (LSLine*)g_SSettings->getSetting( "LSLine" ); Q_ASSERT( pSetting );

    pBegin = new QComboBox( this );
    pBegin->addItem( "None", LSLine::LineEndNone );
    pBegin->addItem( "Arrow", LSLine::LineEndArrow );
    pBegin->addItem( "Ball", LSLine::LineEndBall );
    pBegin->setCurrentIndex( pBegin->findData( (int)pSetting->getBegin() ) );
    pBegin->setToolTip( tr("beginning of line") );
    connect( pBegin, SIGNAL(currentIndexChanged(int)), SLOT(slotBegin(int)) );

    pBeginSize = new QDoubleSpinBox( this );
    pBeginSize->setToolTip( tr("size of begin") );
    pBeginSize->setMinimum( 5 );
    pBeginSize->setMaximum( 100 );
    pBeginSize->setValue( pSetting->getBeginSize() );
    connect( pBeginSize, SIGNAL(valueChanged(qreal)), SLOT(slotBeginSize(qreal)) );

    pEnd = new QComboBox( this );
    pEnd->addItem( "None", LSLine::LineEndNone );
    pEnd->addItem( "Arrow", LSLine::LineEndArrow );
    pEnd->addItem( "Ball", LSLine::LineEndBall );
    pEnd->setCurrentIndex( pEnd->findData( (int)pSetting->getEnd() ) );
    pEnd->setToolTip( tr("end of line") );
    connect( pEnd, SIGNAL(currentIndexChanged(int)), SLOT(slotEnd(int)) );

    pEndSize = new QDoubleSpinBox( this );
    pEndSize->setToolTip( tr("size of end") );
    pEndSize->setMinimum( 5 );
    pEndSize->setMaximum( 100 );
    pEndSize->setValue( pSetting->getEndSize() );
    connect( pEndSize, SIGNAL(valueChanged(qreal)), SLOT(slotEndSize(qreal)) );

    // FORM
    QHBoxLayout *pLayoutStretch = new QHBoxLayout( this );
    QFormLayout *pLayoutForm = new QFormLayout();
    pLayoutForm->addRow( tr("Begin:"), pBegin );
    pLayoutForm->addRow( tr("Size:"), pBeginSize );
    pLayoutForm->addRow( tr("End:"), pEnd );
    pLayoutForm->addRow( tr("Size:"), pEndSize );
    pLayoutStretch->addLayout( pLayoutForm );
    pLayoutStretch->addStretch( 10 );

    connect( pSetting, SIGNAL(signalChanged()), SLOT(slotRefresh()) );
    connect( pSetting, SIGNAL(signalSync()), SLOT(slotRefresh()) );
}

void LSLinePanel::slotRefresh()
{
    pBegin->setCurrentIndex( pBegin->findData( (int)pSetting->getBegin() ) );
    pBeginSize->setValue( pSetting->getBeginSize() );

    pEnd->setCurrentIndex( pEnd->findData( (int)pSetting->getEnd() ) );
    pEndSize->setValue( pSetting->getEndSize() );
}

void LSLinePanel::slotBegin( int n )
{
    pSetting->setBegin( (LSLine::LineEndStyles)pBegin->itemData( n ).toInt() );
}

void LSLinePanel::slotBeginSize( qreal n )
{
    pSetting->setBeginSize( n );
}

void LSLinePanel::slotEnd( int n )
{
    pSetting->setEnd( (LSLine::LineEndStyles)pEnd->itemData( n ).toInt() );
}

void LSLinePanel::slotEndSize( qreal n )
{
    pSetting->setEndSize( n );
}

/****************************************************************
 * LSLineSwatch
 ****************************************************************/
LSLineSwatch::LSLineSwatch( QWidget *pParent )
    : QWidget( pParent )
{
    pSetting = (LSLine*)g_SSettings->getSetting( "LSLine" ); Q_ASSERT( pSetting );
    pPen    = (SPen*)g_SSettings->getSetting( "SPen" ); Q_ASSERT( pPen );
    pBrush  = (SBrush*)g_SSettings->getSetting( "SBrush" ); Q_ASSERT( pBrush );

    connect( pSetting, SIGNAL(signalChanged()), SLOT(slotRefresh()) );
    connect( pSetting, SIGNAL(signalSync()), SLOT(slotRefresh()) );
}

void LSLineSwatch::slotRefresh()
{
    update();
}

void LSLineSwatch::paintEvent( QPaintEvent *pEvent )
{
    Q_UNUSED(pEvent);

    // paint swatch here
    QPainter painter( this );
    // apply context

    painter.setPen( pPen->getValue() );
    painter.setBrush( pBrush->getValue() );

    painter.fillRect( rect(), QBrush( CBD::getContrastingColor( painter.pen().color() ) ) );

    // draw shape (could be fat line)
    pointBegin = QPointF( 0, height() / 2 );
    pointEnd = QPointF( width(), height() / 2 );

    painter.drawLine( pointBegin, pointEnd );                         

    doDrawLineEnd( &painter, pSetting->getBegin(), QLineF( pointBegin, pointEnd ) );
    doDrawLineEnd( &painter, pSetting->getEnd(), QLineF( pointEnd, pointBegin ) );
}

QSize LSLineSwatch::sizeHint() const
{
    return QSize( 48, 48 );
}

void LSLineSwatch::doDrawLineEnd( QPainter *pPainter, LSLine::LineEndStyles nStyle, const QLineF &line )
{
    switch ( nStyle )
    {
        case LSLine::LineEndArrow:
            doDrawLineEndArrow( pPainter, line );
            break;
        case LSLine::LineEndBall:
            doDrawLineEndBall( pPainter, line );
            break;
        case LSLine::LineEndNone:
            break;
    };
}

void LSLineSwatch::doDrawLineEndArrow( QPainter *pPainter, const QLineF &line )
{
    // draw at p1
    const qreal Pi = 3.14;
    double angle = ::acos( line.dx() / line.length() );

    qreal nSize = 6;
    if ( line.p1() == pointBegin )
        nSize = pSetting->getBeginSize();
    else
        nSize = pSetting->getEndSize();

    if ( line.dy() >= 0 )
        angle = (Pi * 2) - angle;

    QPointF arrowP1 = line.p1() + QPointF( sin( angle + Pi / 3 ) * nSize,
                                           cos( angle + Pi / 3 ) * nSize );
    QPointF arrowP2 = line.p1() + QPointF( sin( angle + Pi - Pi / 3 ) * nSize,
                                           cos( angle + Pi - Pi / 3 ) * nSize );

    QPolygonF polygonArrow;
    polygonArrow << line.p1() << arrowP1 << arrowP2;
    pPainter->drawPolygon( polygonArrow );
}

void LSLineSwatch::doDrawLineEndBall( QPainter *pPainter, const QLineF &line )
{
    // draw at p1
    qreal nSize = 6;
    if ( line.p1() == pointBegin )
        nSize = pSetting->getBeginSize();
    else
        nSize = pSetting->getEndSize();

    pPainter->drawEllipse( line.p1(), nSize, nSize );
}



