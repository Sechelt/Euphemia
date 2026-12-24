/*
 * Copyright (c) 2020-2027, Peter Harvey <pharvey@codebydesign.com>
 * License: GPLv3 or Commercial. 
 *
 * This file is part of the Blue codebase.
 * [placeholder]
 *
 */

#include "LibInfo.h"

#include "LSObject.h"

LSObject::LSObject()
{
    pPen         = (SPen*)g_SSettings->getSetting( "SPen" ); Q_ASSERT( pPen );
    pBrush       = (SBrush*)g_SSettings->getSetting( "SBrush" ); Q_ASSERT( pBrush );
    pTextFormat  = (SText*)g_SSettings->getSetting( "SText" ); Q_ASSERT( pTextFormat );
    pTextContent = (STextContent*)g_SSettings->getSetting( "STextContent" ); Q_ASSERT( pTextFormat );
    pRender      = (LSRender*)g_SSettings->getSetting( "LSRender" ); Q_ASSERT( pRender );

    // connect to settings individually or to our signalChanged/signalSync which emits when ANY of the settings emits theirs
    // the normal case would be to connect individually
    connect( pPen, SIGNAL(signalChanged()), SIGNAL(signalChanged()) );
    connect( pBrush, SIGNAL(signalChanged()), SIGNAL(signalChanged()) );
    connect( pTextFormat, SIGNAL(signalChanged()), SIGNAL(signalChanged()) );
    connect( pTextContent, SIGNAL(signalChanged()), SIGNAL(signalChanged()) );
    connect( pRender, SIGNAL(signalChanged()), SIGNAL(signalChanged()) );

    connect( pPen, SIGNAL(signalSync()), SIGNAL(signalSync()) );
    connect( pBrush, SIGNAL(signalSync()), SIGNAL(signalSync()) );
    connect( pTextFormat, SIGNAL(signalSync()), SIGNAL(signalSync()) );
    connect( pTextContent, SIGNAL(signalSync()), SIGNAL(signalSync()) );
    connect( pRender, SIGNAL(signalSync()), SIGNAL(signalSync()) );
}

QWidget *LSObject::getToolBar( QWidget *pParent )
{
    return new LSObjectToolBar( pParent );
}

QWidget *LSObject::getPanel( QWidget *pParent )
{
    return pTextContent->getPanel( pParent );
}

QWidget *LSObject::getAdditionalPanels( QWidget *pParent )
{
    QToolBox *p = new QToolBox( pParent );
    p->addItem( pTextFormat->getPanel( p ), QIcon(), "Text Format" );
    p->addItem( pPen->getPanel( p ), QIcon(), "Pen" );
    p->addItem( pBrush->getPanel( p ), QIcon(), "Brush" );
    p->addItem( pRender->getPanel( p ), QIcon(), "Render" );
    return p;
}

void LSObject::doDialog( QWidget *pParent )
{
    SDialog dialog( pParent, metaObject()->className(), tr("Object"), getPanelDialog( nullptr ) );
    dialog.exec();
}

void LSObject::doSave( QDomDocument *pdomDoc, QDomElement *pdomElem )
{
    Q_UNUSED( pdomDoc );
    Q_UNUSED( pdomElem );
    // we do not have our own properties so nothing to save
}

void LSObject::doLoad( QDomElement *pdomElem )
{
    Q_UNUSED( pdomElem );
    // we do not have our own properties so nothing to load
}

/**************************************************************************
 *
 **************************************************************************/
LSObjectToolBar::LSObjectToolBar( QWidget *pParent )
    : STextContentToolBar( pParent )
{
    setObjectName( "LSObjectToolBar" );
}

void LSObjectToolBar::slotMore()
{
    LSObject *pSetting = (LSObject*)g_SSettings->getSetting( "LSObject" ); Q_ASSERT( pSetting );
    pSetting->doDialog( this );
}

