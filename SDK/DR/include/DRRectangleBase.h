/*
 * Copyright 2020-2026, Peter Harvey <pharvey@codebydesign.com>
 * All rights reserved.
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
    DRSRectangleBase *pSettingRectangleBase;    /*!< we just use bBind here */
    bool bBind = false;                         /*!< bind x and y (ensure we have a square)     */

    QRectF r;

    // index of handles
    int nIndexHandleMove        = 0;
    int nIndexHandleTopLeft     = 1;
    int nIndexHandleBottomRight = 2;

    virtual bool doDrawText( QPainter * );

    virtual void doCreateHandlesStandard();
    virtual void doSyncHandlesStandard();

    virtual void doConnectSettings() override;
    virtual void doDisconnectSettings() override;

protected slots:
    virtual void slotRefreshRectangle();
};

/*!
 * \brief Extends \sa DRSObjectSettings because we want to provide different control widgets.
 * 
 * This does not contain its own settings - just brings in some useful settings from elsewhere.
 * Does not use all properties (ie Radius in \sa LSRectangle) and these are not shown in the
 * control widgets create here.
 * 
 * \author pharvey (2026-11-23)
 */
class DRSRectangleBase : public DRSObject 
{
    Q_OBJECT
public:
    DRSRectangleBase();

    LSRectangle *pRectangle;        /*!< we just use bBind here */

    QWidget *   getToolBar( QWidget *pParent ) override;
    QWidget *   getPanel( QWidget *pParent ) override;
    QWidget *   getPanelMax( QWidget *pParent ) override;

    void doSave( QDomDocument *pdomDoc, QDomElement *pdomElem ) override;   // does nothing
    void doLoad( QDomElement *pdomElem ) override;                          // does nothing

};

class DRSRectangleBaseToolBar : public QWidget
{
    Q_OBJECT
public:
    DRSRectangleBaseToolBar( QWidget *p );

public slots:
    void slotRefresh();

protected slots:
    void slotBind( Qt::CheckState );
    virtual void slotMore();

protected:
    DRSRectangleBase *    pSetting;

    QCheckBox * pBind;
    QToolButton *   pMore;
};

class DRSRectangleBasePanel : public QWidget
{
    Q_OBJECT
public:
    DRSRectangleBasePanel( QWidget *p );

public slots:
    void slotRefresh();

protected slots:
#if (QT_VERSION >= QT_VERSION_CHECK(6, 7, 0))
    void slotBind( Qt::CheckState );
#else
    void slotBind( int );
#endif

protected:
    DRSRectangleBase *    pSetting;

    QCheckBox * pBind;
};

#endif
