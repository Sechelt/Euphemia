/*
 * Copyright (c) 2020-2027, Peter Harvey <pharvey@codebydesign.com>
 * License: GPLv3 or Commercial. 
 *
 * This file is part of the Blue codebase.
 * [placeholder]
 *
 */
#ifndef H_LSGeneral
#define H_LSGeneral

#include "SSettings.h"


/*!
 * \brief Preferences/Context settings for general use.
 * 
 * \author pharvey (3/15/23)
 */
class LSGeneral : public SSetting 
{
    Q_OBJECT
    Q_PROPERTY(bool bAutoCommit READ getAutoCommit WRITE setAutoCommit NOTIFY signalChanged)
    Q_PROPERTY(bool bPage READ getPage WRITE setPage NOTIFY signalChanged)
    Q_PROPERTY(bool bGrid READ getGrid WRITE setGrid NOTIFY signalChanged)
    Q_PROPERTY(bool bRuler READ getRuler WRITE setRuler NOTIFY signalChanged)
public:
    LSGeneral();

    void setAutoCommit( bool );
    void setPage( bool );
    void setGrid( bool );
    void setRuler( bool );
    void setSelected( bool, bool, bool, bool );

    bool    getAutoCommit()     { return bAutoCommit;       }
    bool    getPage()           { return bPage;             }
    bool    getGrid()           { return bGrid;             }
    bool    getRuler()          { return bRuler;            }

    virtual QWidget *getToolBar( QWidget *pParent ) override;
    virtual QWidget *getPanel( QWidget *pParent ) override;

    virtual void doDialog( QWidget *pParent ) override;
    virtual void doSave( QDomDocument *pdomDoc, QDomElement *pdomElem ) override;
    virtual void doLoad( QDomElement *pdomElem ) override;

protected:
    bool    bAutoCommit         = true;             /*!< objects derived from PRasterTool can be manipulated before committing to image - here you can turn it on/off        */
    bool    bPage               = true;
    bool    bGrid               = true;             /*!< true to show grid                      */
    bool    bRuler              = true;             /*!< true to show ruler                     */
};

/*!
 * \brief   Widget for editing \sa LSGeneral.
 * 
 * \author pharvey (3/14/23)
 */
class LSGeneralWidget : public QWidget
{
    Q_OBJECT
public:
    LSGeneralWidget( QWidget *pParent, Qt::Orientation n );

public slots:
    void slotRefresh();

protected:
    LSGeneral *             pSetting;
    //
    QCheckBox *             pAutoCommit;      
    QCheckBox *             pPage;
    QCheckBox *             pGrid;
    QCheckBox *             pRuler;

protected slots:
    void slotAutoCommit( Qt::CheckState );
    void slotPage( Qt::CheckState );
    void slotGrid( Qt::CheckState );
    void slotRuler( Qt::CheckState );
};

#endif


