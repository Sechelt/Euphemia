/*
 * Copyright (c) 2020-2027, Peter Harvey <pharvey@codebydesign.com>
 * License: GPLv3 or Commercial. 
 *
 * This file is part of the Blue codebase.
 * [placeholder]
 *
 */
#ifndef H_STextContent
#define H_STextContent

#include <CBD.h>
#include <ADObject.h>
#include <SSettings.h>

/*!
 * \brief Settings for ADObject - OID (read-only), Code, Name, and Comment.
 * 
 * \author pharvey (2026-11-26)
 */
class STextContent : public SSetting 
{
    Q_OBJECT
    Q_PROPERTY(QString stringCode READ getCode WRITE setCode NOTIFY signalChanged)
    Q_PROPERTY(QString stringName READ getName WRITE setName NOTIFY signalChanged)
    Q_PROPERTY(QString stringComment READ getComment WRITE setComment NOTIFY signalChanged)
public:
    STextContent();

    void setCode( const QString & );
    void setName( const QString & );
    void setComment( const QString & );
    void setDisplayCode( bool );
    void setDisplayName( bool );
    void setDisplayComment( bool );

    void setSelectedCode( const QString & );
    void setSelectedName( const QString & );
    void setSelectedComment( const QString & );
    void setSelectedDisplayCode( bool );
    void setSelectedDisplayName( bool );
    void setSelectedDisplayComment( bool );


    QString getCode()       { return stringCode; }
    QString getName()       { return stringName; }
    QString getComment()    { return stringComment; }
    bool    getDisplayCode()    { return bDisplayCode; }
    bool    getDisplayName()    { return bDisplayName; }
    bool    getDisplayComment() { return bDisplayComment; }

    virtual QWidget *       getButton( QWidget *pParent ) override;
    virtual QWidget *       getToolBar( QWidget *pParent ) override;
    virtual QWidget *       getPanel( QWidget *pParent ) override;

    virtual void doDialog( QWidget *pParent ) override;
    virtual void doReset() override;
    virtual void doSave( QDomDocument *pdomDoc, QDomElement *pdomElem ) override;
    virtual void doLoad( QDomElement *pdomElem ) override;

protected:
    // these always reset to empty
    QString stringCode;
    QString stringName;
    QString stringComment;

    // values last set by a object
    bool bDisplayCode       = false;
    bool bDisplayName       = false;
    bool bDisplayComment    = false;
    // values last set by a control
    bool bDisplayCode2      = false;
    bool bDisplayName2      = false;
    bool bDisplayComment2   = false;
};

class STextContentToolBar : public QWidget
{
    Q_OBJECT
public:
    STextContentToolBar( QWidget *pParent );

public slots:
    void slotRefresh();

protected:
    STextContent *  pSetting;
    QLabel *        pLabel;
    QLineEdit *     pLineEdit;
    QToolButton *   pMore;

protected slots:
    virtual void slotLineEdit( const QString & );
    virtual void slotMore();
};

class STextContentPanel : public QWidget
{
    Q_OBJECT
public:
    STextContentPanel( QWidget *p );

public slots:
    void slotRefresh();

protected slots:
    void slotName( const QString & );
    void slotCode( const QString & );
    void slotComment( const QString & );
    void slotDisplayName( bool );
    void slotDisplayCode( bool );
    void slotDisplayComment( bool );

protected:
    STextContent *  pSetting;
    QLineEdit *     pCode = nullptr;
    QLineEdit *     pName = nullptr;
    QLineEdit *     pComment = nullptr;
    QCheckBox *     pDisplayCode = nullptr;
    QCheckBox *     pDisplayName = nullptr;
    QCheckBox *     pDisplayComment = nullptr;
};

#endif

