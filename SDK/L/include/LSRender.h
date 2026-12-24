/*
 * Copyright (c) 2020-2027, Peter Harvey <pharvey@codebydesign.com>
 * License: GPLv3 or Commercial. 
 *
 * This file is part of the Blue codebase.
 * [placeholder]
 *
 */
#ifndef H_LSRender
#define H_LSRender

#include "SSetting.h"

/*!
 * \brief Preferences/Context settings for PPaint.
 * 
 * \author pharvey (4/21/23)
 */
class LSRender : public SSetting 
{
    Q_OBJECT
    Q_PROPERTY(int nAntialiasing READ getRenderAntialiasing WRITE setRenderAntialiasing NOTIFY signalChanged)
    Q_PROPERTY(int nTextAntialiasing READ getRenderTextAntialiasing WRITE setRenderTextAntialiasing NOTIFY signalChanged)
    Q_PROPERTY(int nSmoothPixmapTransform READ getRenderSmoothPixmapTransform WRITE setRenderSmoothPixmapTransform NOTIFY signalChanged)
    Q_PROPERTY(int nLosslessImageRendering READ getRenderLosslessImageRendering WRITE setRenderLosslessImageRendering NOTIFY signalChanged)
public:
    LSRender();

    void setRenderAntialiasing( int );
    void setRenderTextAntialiasing( int );
    void setRenderSmoothPixmapTransform( int );
    void setRenderLosslessImageRendering( int );
    void setSelected( int, int, int, int );

    int getRenderAntialiasing()             { return nAntialiasing;             }
    int getRenderTextAntialiasing()         { return nTextAntialiasing;         }
    int getRenderSmoothPixmapTransform()    { return nSmoothPixmapTransform;    }
    int getRenderLosslessImageRendering()   { return nLosslessImageRendering;   }

    virtual QWidget *getToolBar( QWidget *pParent ) override;
    virtual QWidget *getPanel( QWidget *pParent ) override;

    virtual void doDialog( QWidget *pParent ) override;
    virtual void doSave( QDomDocument *pdomDoc, QDomElement *pdomElem ) override;
    virtual void doLoad( QDomElement *pdomElem ) override;

protected:
    // RenderHints
    //      QPainter::setRenderHints()
    //      QGraphicsView::setRenderHints() 
    int nAntialiasing           = 1;
    int nTextAntialiasing       = 1;
    int nSmoothPixmapTransform  = 1;
    int nLosslessImageRendering = 1;
};

class LSRenderToolBar : public QWidget
{
    Q_OBJECT
public:
    LSRenderToolBar( QWidget *p );

public slots:
    void slotRefresh();

protected:
    LSRender *       pSetting;
    // nRenderHint
    QCheckBox *     pAntialiasing;
    QCheckBox *     pTextAntialiasing;
    QCheckBox *     pSmoothPixmapTransform;
    QCheckBox *     pLosslessImageRendering;

protected slots:
    void slotRenderAntialiasing( Qt::CheckState );
    void slotRenderTextAntialiasing( Qt::CheckState );
    void slotRenderSmoothPixmapTransform( Qt::CheckState );
    void slotRenderLosslessImageRendering( Qt::CheckState );
};

/*!
 * \brief Widget to edit LSRender.
 * 
 * \author pharvey (4/21/23)
 */
class LSRenderPanel : public QWidget
{
    Q_OBJECT
public:
    LSRenderPanel( QWidget *p );

public slots:
    void slotRefresh();

protected:
    LSRender *       pSetting;
    // nRenderHint
    QCheckBox *     pAntialiasing;
    QCheckBox *     pTextAntialiasing;
    QCheckBox *     pSmoothPixmapTransform;
    QCheckBox *     pLosslessImageRendering;

protected slots:
    void slotRenderAntialiasing( Qt::CheckState );
    void slotRenderTextAntialiasing( Qt::CheckState );
    void slotRenderSmoothPixmapTransform( Qt::CheckState );
    void slotRenderLosslessImageRendering( Qt::CheckState );
};

#endif


