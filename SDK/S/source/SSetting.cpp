/*
 * Copyright (c) 2020-2027, Peter Harvey <pharvey@codebydesign.com>
 * License: GPLv3 or Commercial. 
 *
 * This file is part of the Blue codebase.
 * [placeholder]
 *
 */

#include "LibInfo.h"
#include "SSetting.h"

#include "SSettings.h"

SSetting::SSetting( QObject *pParent )
    : QObject( pParent )
{
}

QWidget *SSetting::getButton( QWidget * )
{
    return nullptr;
}

QWidget *SSetting::getToolBar( QWidget * )
{
    return nullptr;
}

QWidget *SSetting::getPanel( QWidget * )
{
    return nullptr;
}

QWidget *SSetting::getAdditionalPanels( QWidget * )
{
    return nullptr;
}

QWidget *SSetting::getSwatch( QWidget * )
{
    return nullptr;
}

QWidget *SSetting::getPanelPopUp( QWidget *pParent )
{
    return getPanel( pParent );
}

QWidget *SSetting::getPanelDialog( QWidget *pParent )
{
    //
    QWidget *pPanel = getPanel( pParent );
    //
    QWidget *pPanels = getAdditionalPanels( pParent );
    // empty!
    if ( !pPanel && !pPanels ) return nullptr;

    if ( !pPanel ) return pPanels;
    if ( !pPanels ) return pPanel;

    // put it together
    if ( pPanels->inherits( "QToolBox" ) )
    {
        // add panel to 'additional' tool box
        QToolBox *pToolBox = (QToolBox*)pPanels;
        pToolBox->insertItem( 0, pPanel, QIcon(), ( pPanel->windowTitle().isEmpty() ? tr("Panel") : pPanel->windowTitle() ) );
        return pToolBox;
    }

    // add both to a new tool box (this could be QVBoxLayout based widget but tool box to be more consistent)
    // derived class can override to get different result
    QToolBox *pToolBox = new QToolBox( pParent );
    pToolBox->addItem( pPanel, ( pPanel->windowTitle().isEmpty() ? tr("Panel") : pPanel->windowTitle() ) );
    pToolBox->addItem( pPanels, ( pPanels->windowTitle().isEmpty() ? tr("Additional") : pPanels->windowTitle() ) );
    return pToolBox;
}

/****************************************************************
 * SDialog
 ****************************************************************/
/*
SDialog::SDialog( QWidget *pParent, const QString &stringKey, const QString &stringTitle )
    : QDialog( pParent )
{
    this->stringKey = stringKey;

    setWindowTitle( stringTitle.isEmpty() ? stringKey : stringTitle );

    QVBoxLayout *pLayoutTop = new QVBoxLayout( this );
    {
        SSetting *pSetting = g_SSettings->getSetting( stringKey ); Q_ASSERT( pSetting );
        QWidget *pPanel = pSetting->getAdditionalPanels( this );
        pLayoutTop->addWidget( pPanel );
    }

    {
        QDialogButtonBox *pButtonBox = new QDialogButtonBox( QDialogButtonBox::Ok, this );
        pLayoutTop->addWidget( pButtonBox ); 
        connect( pButtonBox, &QDialogButtonBox::accepted, this, &QDialog::accept );
    }

    doLoadState();
}

SDialog::SDialog( QWidget *pParent, SSetting *pSetting, const QString &stringTitle )
    : QDialog( pParent )
{
    Q_ASSERT( pSetting );

    this->stringKey = pSetting->metaObject()->className();

    setWindowTitle( stringTitle.isEmpty() ? stringKey : stringTitle );

    QVBoxLayout *pLayoutTop = new QVBoxLayout( this );
    {
        QWidget *pPanel = pSetting->getAdditionalPanels( this );
        pLayoutTop->addWidget( pPanel );
    }

    {
        QDialogButtonBox *pButtonBox = new QDialogButtonBox( QDialogButtonBox::Ok, this );
        pLayoutTop->addWidget( pButtonBox ); 
        connect( pButtonBox, &QDialogButtonBox::accepted, this, &QDialog::accept );
    }

    doLoadState();
}
*/

SDialog::SDialog( QWidget *pParent, const QString &stringKey, const QString &stringTitle, QWidget *pPanel /* we take ownership of this */ )
    : QDialog( pParent )
{
    Q_ASSERT( pPanel );

    this->stringKey = stringKey;
    setWindowTitle( stringTitle.isEmpty() ? stringKey : stringTitle );

    pPanel->setParent( this );

    QVBoxLayout *pLayoutTop = new QVBoxLayout( this );
    pLayoutTop->addWidget( pPanel );

    {
        QDialogButtonBox *pButtonBox = new QDialogButtonBox( QDialogButtonBox::Ok, this );
        pLayoutTop->addWidget( pButtonBox ); 
        connect( pButtonBox, &QDialogButtonBox::accepted, this, &QDialog::accept );
    }

    doLoadState();
}

SDialog::~SDialog()
{
    doSaveState();
}

void SDialog::doSaveState()
{
    QSettings settings;
    settings.setValue( stringKey + "/Dialog" + QString("/width"), width() );
    settings.setValue( stringKey + "/Dialog" + QString("/height"), height() );
}

void SDialog::doLoadState()
{
    QSettings settings;
    int nWidth = settings.value( stringKey + "/Dialog" + QString("/width"), width() ).toInt();
    int nHeight= settings.value( stringKey + "/Dialog" + QString("/height"), height() ).toInt();
    resize( nWidth, nHeight );
}

