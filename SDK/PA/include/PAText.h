/*
 * Copyright 2020-2026, Peter Harvey <pharvey@codebydesign.com>
 * All rights reserved.
 *
 * This file is part of the Blue codebase.
 * [placeholder]
 *
 */

#ifndef H_PAText
#define H_PAText

#include <SText.h>

#include "PARectangle.h"

class PASText;

class PAText : public PARectangle
{
    Q_OBJECT
public:
    PAText( PAPaint *pLayer );

    virtual void doRelease( PMouseEvent *pEvent ) override;
    virtual void doCommit() override;

protected:
    PASText *       pSetting;
    CBD::CBDText    textFormat;
    QString         stringText; // need way to edit this

    virtual void doPaint( QPainter *, bool bCommit = true );

protected slots:
    void slotRefresh();
};

class PASText : public SSetting 
{
    Q_OBJECT
public:
    PASText();

    void setText( const QString & );
    void setTextFormat( CBD::CBDText & );

    void setSelectedText( const QString & );
    void setSelectedTextFormat( const CBD::CBDText & );

    QString getText() { return stringText; }
    CBD::CBDText getTextFormat() { return pSettingTextFormat->getValue(); }

    virtual QWidget *   getButton( QWidget *pParent ) override;
    virtual QWidget *   getToolBar( QWidget *pParent ) override;
    virtual QWidget *   getPanel( QWidget *pParent ) override;
    virtual QWidget *   getSwatch( QWidget *pParent ) override;
    virtual QWidget *   getAdditionalPanels( QWidget *pParent ) override;

    virtual void doDialog( QWidget *pParent ) override;
    virtual void doReset() override;
    virtual void doSave( QDomDocument *pdomDoc, QDomElement *pdomElem ) override;
    virtual void doLoad( QDomElement *pdomElem ) override;                       

protected:
    SText *pSettingTextFormat;
    // values last set by a object
    QString stringText;
    // values last set by a control
    QString stringText2;
};

class PASTextButton : public STextButton
{
    Q_OBJECT
public:
    PASTextButton( QWidget *pParent );

protected slots:
    void slotClicked();
};

class PASTextToolBar : public QWidget
{
    Q_OBJECT
public:
    PASTextToolBar( QWidget *pParent );

public slots:
    void slotRefresh();

protected:
    PASText *       pSetting;
    QLineEdit *     pLineEdit;
    QToolButton *   pMore;

protected slots:
    void slotTextChanged( const QString & );
    virtual void slotMore();
};

class PASTextPanel : public QWidget
{
    Q_OBJECT
public:
    PASTextPanel( QWidget *pParent = nullptr );

public slots:
    void slotRefresh();

protected:
    PASText *   pSetting;
    QLineEdit * pLineEdit;

protected slots:
    void slotTextChanged( const QString & );
};


#endif
