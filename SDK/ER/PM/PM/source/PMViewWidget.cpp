#include "LibInfo.h"
#include "PMViewWidget.h"

PMViewWidget::PMViewWidget( PMView *pView, QWidget *pParent )
: QWidget( pParent )
{
    setObjectName( metaObject()->className() );
    this->pView = pView;

    QVBoxLayout *pLayout = new QVBoxLayout( this );

    // add editor
    {
        pEditor = new DATASqlWidget( this );
        new WSQL92Highlighter( pEditor->document() );
        pEditor->setText( pView->getDef() );
        pLayout->addWidget( pEditor );
    }

    // add an Apply button to parse and create the columns
    {
        QHBoxLayout *pLayoutButtons = new QHBoxLayout();
        QPushButton *pButtonApply = new QPushButton( tr("Apply"), this );
        pLayoutButtons->addStretch( 10 );
        pLayoutButtons->addWidget( pButtonApply );
        connect( pButtonApply, SIGNAL(clicked()), SLOT(slotApply()) );
        pLayout->addLayout( pLayoutButtons );
    }
}

void PMViewWidget::slotApply()
{
    pView->setDef( pEditor->getText() );
}


