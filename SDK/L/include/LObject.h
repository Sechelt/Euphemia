/*
 * Copyright (c) 2020-2027, Peter Harvey <pharvey@codebydesign.com>
 * License: GPLv3 or Commercial. 
 *
 * This file is part of the Blue codebase.
 * [placeholder]
 *
 */

#ifndef H_LObject
#define H_LObject

#include "L.h"

#include <AWObject.h>
#include "LSObject.h"

class LGraphicsLayer;
class LGraphicsObject;
class LGraphicsScene;
class LGraphicsView;
class LLayer;

/*!
 * \brief Base class for objects which can be a child of \sa LLayer.
 *  
 * These objects use a \sa LGraphicsObject, when needed, to represent themselves 
 * on a \sa LGraphicsLayer.
 *  
 * We will call LGraphicsObject::doPrepareGeometryChange() when we are changing 
 * our shape info. 
 *  
 * LGraphicsObject will call our methods to; get the bounding rect, get the shape, 
 * and/or to have us paint ourself. 
 *  
 * The LLayer will call us to create our LGraphicsObject when being initialized 
 * for editing - *after* a \sa LGraphicsScene has been created.
 *  
 * The LLayer will call us to delete our LGraphicsObject *before* the LGraphicsScene 
 * is destroyed. Failing to do this will certianly result in bad things happening 
 * even if not observable.
 * 
 * This is inherited by \sa DRObject but, notably, \sa PATool does not inherit this.
 *  
 * \author pharvey (4/6/23)
 */
class LObject : public AWObject
{
    Q_OBJECT
public:
    LObject( LLayer *pParent, const QString &stringName = QString() );
    ~LObject();

    // Graphics...
    virtual QRectF boundingRect() const;
    virtual QPainterPath shape() const = 0;
    virtual void paint( QPainter *pPainter, const QStyleOptionGraphicsItem *nOption, QWidget *pWidget ) = 0;

    virtual void setPen( const QPen &pen );
    virtual void setBrush( const QBrush &brush );
    virtual void setTextFormat( const CBD::CBDText &text );
    virtual void setTextDisplayCode( bool bCode );
    virtual void setTextDisplayName( bool bName );
    virtual void setTextDisplayComment( bool bComment );

    virtual LGraphicsObject *   getGraphics();
    virtual LGraphicsScene *    getScene();
    virtual LGraphicsView *     getView();
    virtual QPen                getPen()                { return pen; }
    virtual QBrush              getBrush()              { return brush; }
    virtual CBD::CBDText        getTextFormat()         { return text; }
    virtual bool                getTextDisplayCode()    { return bDisplayCode; }
    virtual bool                getTextDisplayName()    { return bDisplayName; }
    virtual bool                getTextDisplayComment() { return bDisplayComment; }

    virtual QDomElement doSave( QDomDocument *pdomDoc, QDomElement *pdomElemParent );
    virtual bool doLoad( QDomElement *pdomElem );

    virtual void doGraphicsCreate( LGraphicsLayer *pParent );
    virtual void doGraphicsCreate( LGraphicsObject *pParent );
    virtual void doGraphicsDelete();

protected slots:
    virtual void slotRefreshRender();
    virtual void slotRefreshPen();
    virtual void slotRefreshBrush();
    virtual void slotRefreshTextFormat();
    virtual void slotRefreshTextContent();

protected:
    LGraphicsObject *pGraphics = nullptr;

    //
    // SETTINGS
    //
    LSObject *pSettingObject;

    // Rendering
    int nAntialiasing           = 1;
    int nTextAntialiasing       = 1;
    int nSmoothPixmapTransform  = 1;
    int nLosslessImageRendering = 1;
    // pen etc
    QPen            pen;        // line (incl. color)
    QBrush          brush;      // fill (incl. color)
    // text
    CBD::CBDText        text;   // text format (incl pen for text and brush for background of text)
    bool bDisplayCode   = false;
    bool bDisplayName   = false;
    bool bDisplayComment= false;

    virtual void doConnectSettings();
    virtual void doDisconnectSettings();
};

#endif
