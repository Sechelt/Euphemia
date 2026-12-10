#include "LibInfo.h"
#include "LMDataTypeWidget.h"

#include "LMModel.h"
#include "LMDomain.h"
#include "LMDataItem.h"
#include "LMAttribute.h"
#include "LMDataTypeArgsWidget.h"

LMDataTypeWidget::LMDataTypeWidget( QWidget *pParent, LMDomain *pDomain )
    : QWidget( pParent )
{
    Q_ASSERT( pDomain );
    this->pDomain = pDomain;
    pModel = (LMModel*)pDomain->getParent( "LMModel" );
    Q_ASSERT( pModel );

    QVBoxLayout *playoutTop = new QVBoxLayout( this );                                                      

    // row 1
    {
        QHBoxLayout *pLayout = new QHBoxLayout();

        // DATA TYPE                                                                                                 
        // (syntax formatted)                                                                                        
        int nDataType = pModel->getDataType( pDomain->getDataType() );                                             
                                                                                                                     
        pLayout->addWidget( new QLabel( tr("Data Type"), this ) );                                                                                                            
        pComboBoxDataType = new QComboBox( this );                                                                   
        pComboBoxDataType->addItem( "" );
        const char **ap = pModel->getDataTypeSyntax();
        while ( *ap )
        {
            pComboBoxDataType->addItem( *ap );
            ap++;
        }
        pComboBoxDataType->setCurrentIndex( nDataType + 1 );                                                          
        pComboBoxDataType->setToolTip( tr("select a data type here, edit any arguments below") );                     
        pLayout->addWidget( pComboBoxDataType );                                                             
        pLayout->addStretch( 10 );                                                                           

        playoutTop->addLayout( pLayout );                                                           
    }
                                                                                                                     
    //                                                                                                           
    pDataTypeArgs = new LMDataTypeArgsWidget( this, pDomain->getLength(), pDomain->getPrecision1(), pDomain->getPrecision2(), pDomain->getScale() );                                     
    playoutTop->addWidget( pDataTypeArgs );                                                                
                                                                                                                 
    //                                                                                                           
    pTextEditHelp = new QTextEdit( this );                                                                       
    pTextEditHelp->setReadOnly( true );                                                                          
    playoutTop->addWidget( pTextEditHelp );                                                                      
                                                                                                                 
    slotDataTypeChanged( pComboBoxDataType->currentText() );                                                 

    connect( pComboBoxDomain, SIGNAL(currentTextChanged(const QString &)), SLOT(slotDomainChanged(const QString &)) );    
    connect( pComboBoxDataType, SIGNAL(currentTextChanged(const QString &)), SLOT(slotDataTypeChanged(const QString &)) );

    connect( pDataTypeArgs, SIGNAL(signalLengthChanged(const QString&)), SLOT(slotLengthChanged(const QString&)) );
    connect( pDataTypeArgs, SIGNAL(signalPrecision1Changed(const QString&)), SLOT(slotPrecision1Changed(const QString&)) );
    connect( pDataTypeArgs, SIGNAL(signalPrecision2Changed(const QString&)), SLOT(slotPrecision2Changed(const QString&)) );
    connect( pDataTypeArgs, SIGNAL(signalScaleChanged(const QString&)), SLOT(slotScaleChanged(const QString&)) );
}

LMDataTypeWidget::LMDataTypeWidget( QWidget *pParent, LMDataItem *pDataItem )
    : QWidget( pParent )
{
    Q_ASSERT( pDataItem );
    this->pDataItem = pDataItem;
    pModel = (LMModel*)pDataItem->getParent( "LMModel" );
    Q_ASSERT( pModel );

    QVBoxLayout *playoutTop = new QVBoxLayout( this );                                                      

    // row 1
    {
        QHBoxLayout *pLayout = new QHBoxLayout();

        // DOMAIN
        {
            pLayout->addWidget( new QLabel( tr("Domain"), this ) );                                                                                                            

            pComboBoxDomain = new QComboBox( this );                                                                 
            pComboBoxDomain->addItem( "" );                                                                       
            listDomains     = pModel->getObjects( QString(), QString(), "LMDomain" );                                
            ADObject *pObject;
            foreach( pObject, listDomains )
            {                                                                                                        
                pComboBoxDomain->addItem( ((LMDomain*)pObject)->getName() );                                                   
            }                                                                                                        

            if ( pDataItem->getDomain() )                                                                            
                pComboBoxDomain->setCurrentIndex( listDomains.indexOf( pDataItem->getDomain() ) + 1 );                    
            else                                                                                                     
                pComboBoxDomain->setCurrentIndex( 0 );  // default is none                                            
        }                                                                                                            
        pComboBoxDomain->setToolTip( tr("custom data type") );                                                        
        pLayout->addWidget( pComboBoxDomain );                                                             

        // DATA TYPE                                                                                                 
        // (syntax formatted)                                                                                        
        int nDataType = pModel->getDataType( pDataItem->getDataType() );                                             
                                                                                                                     
        pLayout->addWidget( new QLabel( tr("Data Type"), this ) );                                                                                                            
        pComboBoxDataType = new QComboBox( this );                                                                   
        pComboBoxDataType->addItem( "" );
        const char **ap = pModel->getDataTypeSyntax();
        while ( *ap )
        {
            pComboBoxDataType->addItem( *ap );
            ap++;
        }
        pComboBoxDataType->setCurrentIndex( nDataType + 1 );                                                          
        pComboBoxDataType->setToolTip( tr("select a data type here, edit any arguments below") );                     
        pLayout->addWidget( pComboBoxDataType );                                                             
        pLayout->addStretch( 10 );                                                                           

        playoutTop->addLayout( pLayout );                                                           
    }
                                                                                                                 
    //                                                                                                           
    pDataTypeArgs = new LMDataTypeArgsWidget( this, pDataItem->getLength(), pDataItem->getPrecision1(), pDataItem->getPrecision2(), pDataItem->getScale() );                                     
    playoutTop->addWidget( pDataTypeArgs );                                                                
                                                                                                                 
    //                                                                                                           
    pTextEditHelp = new QTextEdit( this );                                                                       
    pTextEditHelp->setReadOnly( true );                                                                          
    playoutTop->addWidget( pTextEditHelp );                                                                      
                                                    
    if ( pDataItem->getDomain() )                                                                                
        slotDomainChanged( pComboBoxDomain->currentText() );                                                     
    else                                                                                                         
        slotDataTypeChanged( pComboBoxDataType->currentText() );                                                 

    connect( pComboBoxDomain, SIGNAL(currentTextChanged(const QString &)), SLOT(slotDomainChanged(const QString &)) );    
    connect( pComboBoxDataType, SIGNAL(currentTextChanged(const QString &)), SLOT(slotDataTypeChanged(const QString &)) );

    connect( pDataTypeArgs, SIGNAL(signalLengthChanged(const QString&)), SLOT(slotLengthChanged(const QString&)) );
    connect( pDataTypeArgs, SIGNAL(signalPrecision1Changed(const QString&)), SLOT(slotPrecision1Changed(const QString&)) );
    connect( pDataTypeArgs, SIGNAL(signalPrecision2Changed(const QString&)), SLOT(slotPrecision2Changed(const QString&)) );
    connect( pDataTypeArgs, SIGNAL(signalScaleChanged(const QString&)), SLOT(slotScaleChanged(const QString&)) );
}

LMDataTypeWidget::LMDataTypeWidget( QWidget *pParent, LMAttribute *pAttribute )
    : QWidget( pParent )
{
    Q_ASSERT( pAttribute );
    this->pAttribute = pAttribute;
    pModel = (LMModel*)pAttribute->getParent( "LMModel" );
    Q_ASSERT( pModel );

    QVBoxLayout *playoutTop = new QVBoxLayout( this );                                                      

    // row 1
    {
        QHBoxLayout *pLayout = new QHBoxLayout();

        // DATA ITEM
        {
            pLayout->addWidget( new QLabel( tr("Data Item"), this ) );                                                                                                            

            pComboBoxDataItem = new QComboBox( this );                                                                 
            pComboBoxDataItem->addItem( "" );                                                                       
            listDataItems     = pModel->getObjects( QString(), QString(), "LMDataItem" );                                
            ADObject *pObject;
            foreach( pObject, listDataItems )
            {                                                                                                        
                pComboBoxDataItem->addItem( ((LMDataItem*)pObject)->getName() );                                                   
            }                                                                                                        

            if ( pAttribute->getDataItem() )                                                                            
                pComboBoxDataItem->setCurrentIndex( listDataItems.indexOf( pAttribute->getDataItem() ) + 1 );                    
            else                                                                                                     
                pComboBoxDataItem->setCurrentIndex( 0 );  // default is none                                            
        }                                                                                                            
        pComboBoxDataItem->setToolTip( tr("data item") );                                                        
        pLayout->addWidget( pComboBoxDataItem );                                                             

        // DOMAIN
        {
            pLayout->addWidget( new QLabel( tr("Domain"), this ) );                                                                                                            

            pComboBoxDomain = new QComboBox( this );                                                                 
            pComboBoxDomain->addItem( "" );                                                                       
            listDomains     = pModel->getObjects( QString(), QString(), "LMDomain" );                                
            ADObject *pObject;
            foreach( pObject, listDomains )
            {                                                                                                        
                pComboBoxDomain->addItem( ((LMDomain*)pObject)->getName() );                                                   
            }                                                                                                        

            if ( pAttribute->getDomain() )                                                                            
                pComboBoxDomain->setCurrentIndex( listDomains.indexOf( pAttribute->getDomain() ) + 1 );                    
            else                                                                                                     
                pComboBoxDomain->setCurrentIndex( 0 );  // default is none                                            
        }                                                                                                            
        pComboBoxDomain->setToolTip( tr("custom data type") );                                                        
        pLayout->addWidget( pComboBoxDomain );                                                             

        // DATA TYPE                                                                                                 
        // (syntax formatted)                                                                                        
        int nDataType = pModel->getDataType( pAttribute->getDataType() );                                             

        pLayout->addWidget( new QLabel( tr("Data Type"), this ) );                                                                                                            
        pComboBoxDataType = new QComboBox( this );                                                                   
        pComboBoxDataType->addItem( "" );
        const char **ap = pModel->getDataTypeSyntax();
        while ( *ap )
        {
            pComboBoxDataType->addItem( *ap );
            ap++;
        }
        pComboBoxDataType->setCurrentIndex( nDataType + 1 );                                                          
        pComboBoxDataType->setToolTip( tr("select a data type here, edit any arguments below") );                     
        pLayout->addWidget( pComboBoxDataType );                                                             
        pLayout->addStretch( 10 );                                                                           

        playoutTop->addLayout( pLayout );                                                           
    }

    //                                                                                                           
    pDataTypeArgs = new LMDataTypeArgsWidget( this, pAttribute->getLength(), pAttribute->getPrecision1(), pAttribute->getPrecision2(), pAttribute->getScale() );                                     
    playoutTop->addWidget( pDataTypeArgs );                                                                

    //                                                                                                           
    pTextEditHelp = new QTextEdit( this );                                                                       
    pTextEditHelp->setReadOnly( true );                                                                          
    playoutTop->addWidget( pTextEditHelp );                                                                      

    slotDataItemChanged( pComboBoxDataItem->currentText() );                                                     

    connect( pComboBoxDataItem, SIGNAL(currentTextChanged(const QString &)), SLOT(slotDataItemChanged(const QString &)) );    
    connect( pComboBoxDomain, SIGNAL(currentTextChanged(const QString &)), SLOT(slotDomainChanged(const QString &)) );    
    connect( pComboBoxDataType, SIGNAL(currentTextChanged(const QString &)), SLOT(slotDataTypeChanged(const QString &)) );

    connect( pDataTypeArgs, SIGNAL(signalLengthChanged(const QString&)), SLOT(slotLengthChanged(const QString&)) );
    connect( pDataTypeArgs, SIGNAL(signalPrecision1Changed(const QString&)), SLOT(slotPrecision1Changed(const QString&)) );
    connect( pDataTypeArgs, SIGNAL(signalPrecision2Changed(const QString&)), SLOT(slotPrecision2Changed(const QString&)) );
    connect( pDataTypeArgs, SIGNAL(signalScaleChanged(const QString&)), SLOT(slotScaleChanged(const QString&)) );
}

LMDataTypeWidget::~LMDataTypeWidget()
{
}

void LMDataTypeWidget::slotDataItemChanged( const QString & /* stringDataItem */ )
{
    Q_ASSERT( pAttribute );

    // none selected?
    if ( pComboBoxDataItem->currentIndex() < 1 )
    {
        pAttribute->setDataItem( nullptr );
//        emit signalDataItemChanged( nullptr );    
        pTextEditHelp->setText( QString( "<img src=\":AW/Information\"/>&nbsp;" ) );                                                                                                            
        return;
    }

    // selected one...
    LMDataItem *pDataItem = (LMDataItem*)listDataItems.at( pComboBoxDataItem->currentIndex() - 1 );                                                                                                           
    Q_ASSERT( pDataItem );
    pAttribute->setDataItem( pDataItem );
    pTextEditHelp->setText( QString( "<img src=\":AW/Information\"/>&nbsp; <B>" ) + pDataItem->getName() + "</B><BR>" + pDataItem->getDataTypeWithArgs() + "<BR><BR>" + pDataItem->getComment() );
//    emit signalDataItemChanged( pDataItem );    
}

void LMDataTypeWidget::slotDomainChanged( const QString & /* stringDomain */ )
{
    Q_ASSERT( !this->pDomain );

    // none selected?
    if ( pComboBoxDomain->currentIndex() < 1 )
    {
        pAttribute->setDomain( nullptr );
//        emit signalDomainChanged( nullptr );    
        pTextEditHelp->setText( QString( "<img src=\":AW/Information\"/>&nbsp;" ) );                                                                                                            
        return;
    }

    // selected one...
    LMDomain *pDomain = (LMDomain*)listDomains.at( pComboBoxDomain->currentIndex() - 1 );                                                                                                           
    Q_ASSERT( pDomain );
    pAttribute->setDomain( pDomain );
    pTextEditHelp->setText( QString( "<img src=\":AW/Information\"/>&nbsp; <B>" ) + pDomain->getName() + "</B><BR>" + pDomain->getDataTypeWithArgs() + "<BR><BR>" + pDomain->getComment() );
//    emit signalDomainChanged( pDomain );    
}

void LMDataTypeWidget::slotDataTypeChanged( const QString &stringDataType )
{
    // set value
    if ( pAttribute ) pAttribute->setDataType( stringDataType );
    else if ( pDataItem ) pDataItem->setDataType( stringDataType );
    else if ( pDomain ) pDomain->setDataType( stringDataType );

    // update syntax
    pDataTypeArgs->slotDataTypeSyntax( stringDataType );                                                           

    // update help
    if ( stringDataType.isEmpty() ) 
        pTextEditHelp->setText( QString( "<img src=\":AW/Information\"/>&nbsp;" ) );
    else
    {
        const char ** p = pModel->getDataTypeDescs();                                                                        
        pTextEditHelp->setText( QString( "<img src=\":AW/Information\"/>&nbsp;" ) + p[pComboBoxDataType->currentIndex() - 1] );
    }
}

void LMDataTypeWidget::slotLengthChanged( const QString &s )
{
    if ( pAttribute ) pAttribute->setLength( s );
    else if ( pDataItem ) pDataItem->setLength( s );
    else if ( pDomain ) pDomain->setLength( s );
}

void LMDataTypeWidget::slotPrecision1Changed( const QString &s )
{
    if ( pAttribute ) pAttribute->setPrecision1( s );
    else if ( pDataItem ) pDataItem->setPrecision1( s );
    else if ( pDomain ) pDomain->setPrecision1( s );
}

void LMDataTypeWidget::slotPrecision2Changed( const QString &s )
{
    if ( pAttribute ) pAttribute->setPrecision2( s );
    else if ( pDataItem ) pDataItem->setPrecision2( s );
    else if ( pDomain ) pDomain->setPrecision2( s );
}

void LMDataTypeWidget::slotScaleChanged( const QString &s )
{
    if ( pAttribute ) pAttribute->setScale( s );
    else if ( pDataItem ) pDataItem->setScale( s );
    else if ( pDomain ) pDomain->setScale( s );
}


