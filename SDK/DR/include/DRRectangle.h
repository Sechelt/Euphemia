/*
 * Copyright 2020-2026, Peter Harvey <pharvey@codebydesign.com>
 * All rights reserved.
 *
 * This file is part of the Blue codebase.
 * [placeholder]
 *
 */

#ifndef H_DRRectangle
#define H_DRRectangle

#include <SSetting.h>

#include "DRRectangleBase.h"

class DRSRectangle;

/*!
 * \brief Extends \sa DRRectangleBase for rectangle shapes that want to be able to show the rectangle.
 * 
 * This adds \sa DRSRectangle settings.
 * 
 * \author pharvey (2026-11-28)
 */
class DRRectangle : public DRRectangleBase
{
    Q_OBJECT
public:
    DRRectangle( DRDraw *pCanvas, const QPointF &pointPos = QPointF() );
    virtual ~DRRectangle();

    virtual QPixmap     getIcon() override;
    virtual QRectF      getRect() const override { return r.normalized(); }
    virtual QImage      getImage() override;

    virtual void        doMove( LHandle *, const QPointF & ) override;
    // save/load
    virtual QDomElement doSave( QDomDocument *pdomDoc, QDomElement *pdomElemParent ) override;
    virtual bool        doLoad( QDomElement *pdomElem ) override;

protected:
    DRSRectangle *  pSettingRectangle;
    Qt::SizeMode    nSizeMode   = Qt::AbsoluteSize;
    qreal           nXRadius    = 0;
    qreal           nYRadius    = 0;

    // index of additional handles
    int nIndexHandleHRound = 0;
    int nIndexHandleVRound = 1;

    qreal   getXRadius( const QPointF &point );
    qreal   getYRadius( const QPointF &point );
    qreal   getXRadiusValidated( qreal nXRadius );
    qreal   getYRadiusValidated( qreal nXRadius );
    QPointF getXRadiusPoint( qreal nXRadius );
    QPointF getYRadiusPoint( qreal nYRadius );

    virtual void doDraw( QPainter * ) override;

    virtual void doCreateHandlesStandard() override;
    virtual void doSyncHandlesStandard() override;

    virtual void doConnectSettings() override;
    virtual void doDisconnectSettings() override;

protected slots:
    virtual void slotRefreshRectangle() override;
};

/*!
 * \brief Extends \sa DRSRectangleBase because we want to provide different control widgets.
 * 
 * Does not introduce any new settings but utilizes all properties.
 * 
 * \author pharvey (2026-11-28)
 */
class DRSRectangle : public DRSRectangleBase 
{
    Q_OBJECT
public:
    DRSRectangle();

    // embrace DRSRectangleBase::LSRectangle fully
    // bind will show up with rest so no need for DRSRectangleBase version of panel etc
    virtual QWidget *   getButton( QWidget *pParent ) override;
    virtual QWidget *   getToolBar( QWidget *pParent ) override;
    virtual QWidget *   getPanel( QWidget *pParent ) override;
//    virtual QWidget *   getAdditionalPanels( QWidget *pParent ) override;
    virtual QWidget *   getSwatch( QWidget *pParent ) override;

    virtual void doSave( QDomDocument *pdomDoc, QDomElement *pdomElem ) override;   // does nothing
    virtual void doLoad( QDomElement *pdomElem ) override;                          // does nothing

};

#endif
