/*
 * Copyright (c) 2020-2027, Peter Harvey <pharvey@codebydesign.com>
 * License: GPLv3 or Commercial. 
 *
 * This file is part of the Blue codebase.
 * [placeholder]
 *
 */
#ifndef H_LSRectangle
#define H_LSRectangle

#include "SSetting.h"

/*!
 * \brief Preferences/Context settings for LSRectangle.
 * 
 * \author pharvey (3/15/23)
 */
class LSRectangle : public SSetting 
{
    Q_OBJECT
    Q_PROPERTY(bool bBind READ getBind WRITE setBind NOTIFY signalChanged)
    Q_PROPERTY(Qt::SizeMode nSizeMode READ getSizeMode WRITE setSizeMode NOTIFY signalChanged)
    Q_PROPERTY(qreal nXRadius READ getXRadius WRITE setXRadius NOTIFY signalChanged)
    Q_PROPERTY(qreal nYRadius READ getYRadius WRITE setYRadius NOTIFY signalChanged)
public:
    LSRectangle();

    void setBind( bool );
    void setSizeMode( Qt::SizeMode );     
    void setXRadius( qreal );      
    void setYRadius( qreal );      
    void setSelected( bool );
    void setSelected( Qt::SizeMode, qreal, qreal );

    bool            getBind()       { return bBind;     }
    Qt::SizeMode    getSizeMode()   { return nSizeMode; }   
    qreal           getXRadius()    { return nXRadius;  }   
    qreal           getYRadius()    { return nYRadius;  }   

    virtual QWidget *   getToolBar( QWidget *pParent ) override;
    virtual QWidget *   getPanel( QWidget *pParent ) override;
    virtual QWidget *   getAdditionalPanels( QWidget *pParent ) override;

    virtual void doDialog( QWidget *pParent ) override;
    virtual void doReset() override;
    virtual void doSave( QDomDocument *pdomDoc, QDomElement *pdomElem ) override;
    virtual void doLoad( QDomElement *pdomElem ) override;

protected:
    // values last set by a object
    bool            bBind           = false;            /*!< true = make squares/circles                                */
    Qt::SizeMode    nSizeMode       = Qt::RelativeSize; /*!< for rounded rect                                           */
    qreal           nXRadius        = 0;                /*!< for rounded rect                                           */
    qreal           nYRadius        = 0;                /*!< for rounded rect                                           */
    // values last set by a control
    bool            bBind2          = false;
    Qt::SizeMode    nSizeMode2      = Qt::RelativeSize;
    qreal           nXRadius2       = 0;
    qreal           nYRadius2       = 0;
};

/*!
 * \brief   Edit widget for use in a tool bar. 
 *          Edits LSRectangle.
 *  
 * Horizontal layout.
 * 
 * \author pharvey (3/14/23)
 */
class LSRectangleToolBar : public QWidget
{
    Q_OBJECT
public:
    LSRectangleToolBar( QWidget *p );

public slots:
    void slotRefresh();

protected slots:
    void slotBind( Qt::CheckState );
    void slotMode( int );
    void slotXRadius( qreal );
    void slotYRadius( qreal );
    virtual void slotMore();

protected:
    LSRectangle *    pSetting;

    QCheckBox *     pBind;
    QComboBox *     pMode       = nullptr;
    QDoubleSpinBox *pXRadius    = nullptr;
    QDoubleSpinBox *pYRadius    = nullptr;
    QToolButton *   pMore;
};

/*!
 * \brief   Edit widget for use in a dialog or a dock.
 *          Edits LSRectangle.
 *  
 * Form (Vertical) layout with labels.
 * 
 * \author pharvey (3/14/23)
 */
class LSRectanglePanel : public QWidget
{
    Q_OBJECT
public:
    LSRectanglePanel( QWidget *p );

public slots:
    void slotRefresh();

protected slots:
    void slotBind( Qt::CheckState );
    void slotMode( int );
    void slotXRadius( qreal );
    void slotYRadius( qreal );

protected:
    LSRectangle *    pSetting;

    QCheckBox *     pBind;
    QComboBox *     pMode       = nullptr;
    QDoubleSpinBox *pXRadius    = nullptr;
    QDoubleSpinBox *pYRadius    = nullptr;
};

/*!
 * \brief Preferences/Context settings for LSRectangle which does not allow fill. 
 * 
 * This used to support \sa PARectangle (which has no fill).
 * 
 * \author pharvey (2026-12-05)
 */
class LSRectangleNoFill : public LSRectangle 
{
    Q_OBJECT
public:
    LSRectangleNoFill();

    virtual QWidget *getToolBar( QWidget *pParent ) override;           // to get LSRectangleNoFillToolBar
    virtual QWidget *getAdditionalPanels( QWidget *pParent ) override;  // to exclude brush

    virtual void doDialog( QWidget *pParent ) override;                 // to change title
};

/*!
 * \brief Tool bar widget.
 * 
 * We need to use LSRectangleNoFill not LSRectangle.
 * 
 * \author pharvey (2026-12-05)
 */
class LSRectangleNoFillToolBar : public LSRectangleToolBar
{
    Q_OBJECT
public:
    LSRectangleNoFillToolBar( QWidget *p ); // to switch to our setting LSRectangleNoFill so we get LSRectangleNoFill::getAdditionalPanels from slotMore 
};


#endif


