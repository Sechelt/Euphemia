/*
 * Copyright (c) 2020-2027, Peter Harvey <pharvey@codebydesign.com>
 * License: GPLv3 or Commercial. 
 *
 * This file is part of the Blue codebase.
 * [placeholder]
 *
 */
#ifndef H_LSPolygon
#define H_LSPolygon

#include "SSetting.h"

/*!
 * \brief Preferences/Context settings for SPolygon.
 * 
 * \author pharvey (3/15/23)
 */
class LSPolygon : public SSetting 
{
    Q_OBJECT
    Q_PROPERTY(Qt::FillRule nFillRule READ getFillRule WRITE setFillRule NOTIFY signalChanged)
public:
    LSPolygon();

    void setFillRule( Qt::FillRule );
    void setSelected( Qt::FillRule );


    Qt::FillRule getFillRule()  { return nFillRule; }

    virtual QWidget *getToolBar( QWidget *pParent ) override;
    virtual QWidget *getPanel( QWidget *pParent ) override;
    virtual QWidget *getAdditionalPanels( QWidget *pParent ) override;

    virtual void doDialog( QWidget *pParent ) override;
    virtual void doSave( QDomDocument *pdomDoc, QDomElement *pdomElem ) override;
    virtual void doLoad( QDomElement *pdomElem ) override;

protected:
    Qt::FillRule nFillRule = Qt::OddEvenFill;
};

/*!
 * \brief   Edit widget for use in a tool bar. 
 *          Edits SPolygon.
 *  
 * Horizontal layout - no labels.
 * 
 * \author pharvey (3/14/23)
 */
class LSPolygonToolBar : public QWidget
{
    Q_OBJECT
public:
    LSPolygonToolBar( QWidget *p );

public slots:
    void slotRefresh();

protected slots:
    void slotFillRule( int );
    virtual void slotMore();

protected:
    LSPolygon *    pSetting;
    QComboBox *     pFillRule;
    QToolButton *   pMore;
};

/*!
 * \brief   Edit widget for use in a panel.
 *          Edits SPolygon.
 *  
 * Form (Vertical) layout with labels. 
 *  
 * \author pharvey (3/14/23)
 */
class LSPolygonPanel : public QWidget
{
    Q_OBJECT
public:
    LSPolygonPanel( QWidget *p );

public slots:
    void slotRefresh();

protected slots:
    void slotFillRule( int );

protected:
    LSPolygon *pSetting;
    QComboBox * pFillRule;
};

/*!
 * \brief Preferences/Context settings for LSRectangle which does not allow fill. 
 * 
 * \author pharvey (2026-12-05)
 */
class LSPolygonNoFill : public LSPolygon 
{
    Q_OBJECT
public:
    LSPolygonNoFill();

    virtual QWidget *getToolBar( QWidget *pParent ) override;
    virtual QWidget *getAdditionalPanels( QWidget *pParent ) override;

    virtual void doDialog( QWidget *pParent ) override;
};

/*!
 * \brief Tool bar widget.
 * 
 * We need to use LSPolygonNoFill not LSPolygon.
 * 
 * \author pharvey (2026-12-05)
 */
class LSPolygonNoFillToolBar : public LSPolygonToolBar
{
    Q_OBJECT
public:
    LSPolygonNoFillToolBar( QWidget *p );
};

#endif


