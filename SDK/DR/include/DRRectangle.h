/*
 * Copyright (c) 2020-2027, Peter Harvey <pharvey@codebydesign.com>
 * License: GPLv3 or Commercial. 
 *
 * This file is part of the Blue codebase.
 * [placeholder]
 *
 */

#ifndef H_DRRectangle
#define H_DRRectangle

#include <SSetting.h>

#include "DRRectangleBase.h"

/*!
 * \brief Extends \sa DRRectangleBase for rectangle shapes that want to be able to show the rectangle.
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
    // index of additional handles
    int nIndexHandleHRound = 0;
    int nIndexHandleVRound = 1;

    qreal   getXRadius( const QPointF &point );
    qreal   getYRadius( const QPointF &point );
    QPointF getXRadiusPoint( qreal nXRadius );
    QPointF getYRadiusPoint( qreal nYRadius );

    virtual void doDraw( QPainter * ) override;

    virtual void doCreateHandlesStandard() override;
    virtual void doSyncHandlesStandard() override;

    virtual void doConnectSettings() override;
    // virtual void doDisconnectSettings() override;

protected slots:
    virtual void slotRefreshRectangle() override;
};

#endif
