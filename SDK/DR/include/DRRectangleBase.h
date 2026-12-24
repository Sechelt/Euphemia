/*
 * Copyright (c) 2020-2027, Peter Harvey <pharvey@codebydesign.com>
 * License: GPLv3 or Commercial. 
 *
 * This file is part of the Blue codebase.
 * [placeholder]
 *
 */

#ifndef H_DRRectangleBase
#define H_DRRectangleBase

#include <LSRectangle.h>

#include "DRObject.h"

class DRSRectangleBase;

/*!
 * \brief Extends \sa DRObject for rectangle shapes (even when rectangle is not visible).
 * 
 * This adds \sa DRSRectangleBase settings.
 * 
 * \author pharvey (2026-11-28)
 */
class DRRectangleBase : public DRObject
{
    Q_OBJECT
public:
    DRRectangleBase( DRDraw *pCanvas, const QPointF &pointPos = QPointF() );
    virtual ~DRRectangleBase();

    virtual QRectF boundingRect() const;
    virtual QPainterPath shape() const;

    virtual void setRect( const QRectF & );

    virtual QRectF      getRect() const override { return r.normalized(); }
    virtual QImage      getImage() override;
    virtual LHandle *   getGrab( const QPointF &pointPos, bool bSizing = false ) override;

    virtual void        doMoveBy( const QPointF & ) override;
    virtual void        doMove( LHandle *, const QPointF & ) override;
    virtual void        doDrop( LHandle *, const QPointF &point = QPointF() ) override;
    // save/load
    virtual QDomElement doSave( QDomDocument *pdomDoc, QDomElement *pdomElemParent ) override;
    virtual bool        doLoad( QDomElement *pdomElem ) override;

protected:
    // settings
    // derived classes may or may not use these 
    // here - we only save/load/manipulate for rect and bBind 
    LSRectangle *   pSettingRectangle;
    bool            bBind           = false;            /*!< true = make squares/circles  */
    Qt::SizeMode    nSizeMode       = Qt::RelativeSize; /*!< for rounded rect             */
    qreal           nXRadius        = 0;                /*!< for rounded rect             */
    qreal           nYRadius        = 0;                /*!< for rounded rect             */

    QRectF r;

    // index of handles
    int nIndexHandleMove        = 0;
    int nIndexHandleTopLeft     = 1;
    int nIndexHandleBottomRight = 2;

    qreal   getXRadiusValidated( qreal nXRadius );
    qreal   getYRadiusValidated( qreal nXRadius );

    virtual bool doDrawText( QPainter * );

    virtual void doCreateHandlesStandard();
    virtual void doSyncHandlesStandard();

    virtual void doConnectSettings() override;
    virtual void doDisconnectSettings() override;

protected slots:
    virtual void slotRefreshRectangle();
};

#endif
