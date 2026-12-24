/*
 * Copyright (c) 2020-2027, Peter Harvey <pharvey@codebydesign.com>
 * License: GPLv3 or Commercial. 
 *
 * This file is part of the Blue codebase.
 * [placeholder]
 *
 */

#ifndef H_DRObject
#define H_DRObject

#include "DR.h"

#include <CBDPersist.h>
#include <LObject.h>
#include <LHandle.h>

class DRDraw;

/*!
 * \brief Extends LObject to provide methods/properties common to all DR shapes/lines.
 * 
 * Notable properties; pen, brush, text format, and text display.
 * 
 * Uses \sa DRSObject for settings.
 * 
 * \author pharvey (2026-11-28)
 */
class DRObject : public LObject
{
    Q_OBJECT
public:
    // dictates what, if any, handles are available
    enum SelectionStates
    {
        SelectionStateNone,         /*!< not selected                                                   */
        SelectionStateMinimal,      /*!< multi-object selection: - no DRObject handles                  */
        SelectionStateMove,         /*!< multi-object selection: - selector reduced to only move handle */
        SelectionStateStandard,     /*!< manipulation: size, move, plus class dependent                 */
        SelectionStateScale,        /*!< transform: scale                                               */
        SelectionStateShear,        /*!< transform: shear                                               */
        SelectionStateRotate,       /*!< transform: rotate                                              */
        SelectionStateGradient      /*!< gradient fill: on/off/adjust                                   */
    };

    DRObject( DRDraw *pLayer, const QPointF &pointPos = QPointF(), const QString &stringName = QString() ); /*!< IF pointPos.isNull() THEN assume we are going to be calling doLoad ELSE being setup for initial sizing */
    virtual ~DRObject();

    virtual QRectF boundingRect() const override;
    virtual void paint( QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget = 0 ) override;

    virtual void setSelected( bool b = true ) override;
    virtual void setSelected( SelectionStates );
    virtual void setTransparentHandles( bool b = true, LHandle *pHandleGrabbed = nullptr );
     
    virtual SelectionStates getSelectionState()     { return nSelectionState;   }
    virtual QImage          getImage() = 0;
    virtual QRectF          getRect() const = 0;
    virtual LHandle *       getGrab( const QPointF &pointPos, bool bSizing = false );
    virtual LHandle *       getHandle( const QPointF &pointPos );
    virtual QString         getSelectionStateString( SelectionStates n );

    virtual void doMoveBy( const QPointF & );
    virtual void doMove( LHandle *, const QPointF & );
    virtual void doDrop( LHandle *, const QPointF &point = QPointF() ) = 0;

    virtual void doSelectionStateCycle();
    virtual void doCut() {}
    virtual void doCopy();
    virtual bool doScale( int, int, Qt::AspectRatioMode )   { return false; }
    virtual bool doFlipX()          { return false; }
    virtual bool doFlipY()          { return false; }
    virtual bool doRotate( int )    { return false; }
    virtual void doZoom();
    virtual void doScrolled();
    // save/load
    virtual QDomElement doSave( QDomDocument *pdomDoc, QDomElement *pdomElemParent ) override;
    virtual bool        doLoad( QDomElement *pdomElem ) override;

    virtual bool isSelector() { return false; } /*!< concept of a selector is introduced here               */

signals:
   void signalChanged();                        /*!< echoed to app via DRDraw so app can update menus ect   */ 
   void signalPreCommit();                      /*!< so DRDraw can push to undo stack                       */
   void signalCommitted();                      /*!< so DRDraw can update modified status                   */

protected:
    //
    SelectionStates     nSelectionState = SelectionStateNone;   /*!< this is independent of ADObject::bSelected but SelectionStateNone should be eq to false    */
    DRDraw *            pLayer;                                 /*!< layer we are drawing on (which is a QGraphicsObject)                                       */
    QVector<LHandle*>   vectorHandles;                          /*!< Handles are children of canvas widget and are shown on top of shape due to z-order.        */
    LHandle *           pHandle = nullptr;                      /*!< Handle being moved.                                                                        */
    int                 nHandlesAlloc = 0;                      /*!< number of handles when SelectionStateStandard                              */

    // transform handle positions relative to center
    // - they need to be realtive so we can restore even if the rect has moved or changed size
    QPointF pointRotateDelta;
    QPointF pointShearHDelta;
    QPointF pointShearVDelta;
    bool    bInitTransform      = false;   // is transform init
    // transform values
    qreal nAngle    = 0;          // rotation
    qreal nShearH   = 0;          // shear horizontal
    qreal nShearV   = 0;          // shear vertical

    virtual void doDraw( QPainter *pPainter ) = 0;

    virtual LHandle *  getHandleUnder( LHandle *pHandle, LHandle::Type n );
    virtual LHandle *  getHandleNext( LHandle *pHandle, LHandle::Type n );
    virtual LHandle *  getHandlePrev( LHandle *pHandle, LHandle::Type n );

    virtual void doCreateHandles();
    virtual void doDeleteHandles();
    virtual void doSyncHandles();                   /*!< usually called after view zoom/scale change    */
    virtual void doSyncHandleTypes();

    virtual void doCreateHandlesStandard() = 0;
    virtual void doCreateHandlesMove();
    virtual void doCreateHandlesTransform();
    virtual void doSyncHandlesStandard() = 0;
    virtual void doSyncHandlesMove();
    virtual void doSyncHandlesTransform();
};

#endif
