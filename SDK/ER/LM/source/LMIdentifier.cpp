#include "LibInfo.h"
#include "LMIdentifier.h"

#include <ADTransaction.h>

#include "LMModel.h" 
#include "LMEntityNormal.h"
#include "LMRule.h"

#include <AWObjectNameWidget.h>
#include "LMIdentifierOptionsWidget.h"
#include "LMAttributesUsedWidget.h"
#include "LMNotesWidget.h"
#include "LMRulesUsedWidget.h"
#include <AWObjectUsesWidget.h>
#include <AWObjectUsedByWidget.h>
#include <AWObjectChildrenWidget.h>

LMIdentifier::LMIdentifier( LMEntityNormal *pentity )
    : AWObject( pentity ), LMObject( this )
{
#ifdef DEBUG_DESTRUCTORS
    qDebug( "[PAH][%s][%d] CONSTRUCT BEGIN: %s %p", __FILE__, __LINE__, metaObject()->className(), this );
#endif

    bSelectable         = true;
    bPrimary = false;

#ifdef DEBUG_DESTRUCTORS
    qDebug( "[PAH][%s][%d] CONSTRUCT END: %s %p", __FILE__, __LINE__, metaObject()->className(), this );
#endif
}

LMIdentifier::~LMIdentifier()
{
#ifdef DEBUG_DESTRUCTORS
    qDebug( "[PAH][%s][%d] DESTRUCT BEGIN: %s %p", __FILE__, __LINE__, metaObject()->className(), this );
#endif


#ifdef DEBUG_DESTRUCTORS
    qDebug( "[PAH][%s][%d] DESTRUCT END: %s %p", __FILE__, __LINE__, metaObject()->className(), this );
#endif
}

/*
void LMIdentifier::setName( const QString &s )              
{                                                           
    AWObject::setName( s );                                 
                                                            
    ((LMModel*)getParent( "LMModel" ))->setModified( true );
}                                                           
*/


void LMIdentifier::setPrimary( bool b ) 
{
    if ( bPrimary == b ) return;
    bPrimary = b;
    setModified();
}

ADObjectSelectionManager *LMIdentifier::getSelectionManager()
{
    DDiagram *pDiagram = (DDiagram*)getParent( "DDiagram" );
    Q_ASSERT( pDiagram );

    return pDiagram->getSelectionManager();
}

/*!
    getIcon
    
    Return 16x16 icon for such things as browser (list view).
*/
QPixmap LMIdentifier::getIcon()
{
//    return QPixmap( ":Identifier16x16" );
    return QPixmap( ":LM/ID16x16" );
}

AWDataWidget *LMIdentifier::getObjectWidget( QWidget *pWidgetParent )
{
    // caller must delete and this is done nicely if used in a AWDataDialog with proper parent
    AWDataWidget *p = AWObject::getObjectWidget( pWidgetParent );
    p->setWindowIcon( getIcon() );
    p->setWindowTitle( tr("Identifier...") );
    
    p->removeByName( tr("Factory") );
    p->removeByName( tr("Children") );
        
    p->addTab( new LMIdentifierOptionsWidget( this, p ), tr("Options") );
    p->addTab( new LMAttributesUsedWidget( this, p ), tr( "Attributes" ) );
    p->addTab( new LMNotesWidget( this, p ), tr("Notes") );
    p->addTab( new LMRulesUsedWidget( this, p ), tr("Rules") );

    p->setCurrentIndex( 0 );

    return p;
}

AWPropWidget *LMIdentifier::getPropWidget( QWidget *pWidgetParent )
{
    AWPropWidget *p = AWObject::getPropWidget( pWidgetParent );

    p->addWidget( tr("Notes"), new LMNotesWidget( this, p ) );
    // LMRulesUsedWidget does not handle its objects being disconnected and/or delete from elsewhere
    // p->addWidget( tr("Rules"), new LMRulesUsedWidget( this, p ) );

    return p;

}

ADValidationDatabase LMIdentifier::getValidationConfiguration( ADValidationDatabase &mapClasses )
{
/*
    ADValidation *           pproperty;                                                               
                                                                                                      
    switch ( nValidationLevel )                                                                       
    {                                                                                                 
    case nValidationLevelLow:                                                                         
        pproperty = new ADValidation( ADValidation::PropertyCombo, "Identifier name missing" );       
        doInitValidationProperty( pproperty, "Information" );                                         
        plistValidations->append( pproperty );                                                        
                                                                                                      
        pproperty = new ADValidation( ADValidation::PropertyCombo, "Identifier code missing" );       
        doInitValidationProperty( pproperty, "" );                                                    
        plistValidations->append( pproperty );                                                        
                                                                                                      
        pproperty = new ADValidation( ADValidation::PropertyCombo, "Identifier comment missing" );    
        doInitValidationProperty( pproperty, "" );                                                    
        plistValidations->append( pproperty );                                                        
                                                                                                      
        pproperty = new ADValidation( ADValidation::PropertyCombo, "Identifier description missing" );
        doInitValidationProperty( pproperty, "" );                                                    
        plistValidations->append( pproperty );                                                        
                                                                                                      
        pproperty = new ADValidation( ADValidation::PropertyCombo, "Identifier name duplicate" );     
        doInitValidationProperty( pproperty, "Information" );                                         
        plistValidations->append( pproperty );                                                        
                                                                                                      
        pproperty = new ADValidation( ADValidation::PropertyCombo, "Identifier code duplicate" );     
        doInitValidationProperty( pproperty, "Information" );                                         
        plistValidations->append( pproperty );                                                        
                                                                                                      
        pproperty = new ADValidation( ADValidation::PropertyCombo, "Identifier attribute missing" );  
        doInitValidationProperty( pproperty, "Information" );                                         
        plistValidations->append( pproperty );                                                        
        break;                                                                                        
    case nValidationLevelMedium:                                                                      
        pproperty = new ADValidation( ADValidation::PropertyCombo, "Identifier name missing" );       
        doInitValidationProperty( pproperty, "Warning" );                                             
        plistValidations->append( pproperty );                                                        
                                                                                                      
        pproperty = new ADValidation( ADValidation::PropertyCombo, "Identifier code missing" );       
        doInitValidationProperty( pproperty, "Information" );                                         
        plistValidations->append( pproperty );                                                        
                                                                                                      
        pproperty = new ADValidation( ADValidation::PropertyCombo, "Identifier comment missing" );    
        doInitValidationProperty( pproperty, "Information" );                                         
        plistValidations->append( pproperty );                                                        
                                                                                                      
        pproperty = new ADValidation( ADValidation::PropertyCombo, "Identifier description missing" );
        doInitValidationProperty( pproperty, "" );                                                    
        plistValidations->append( pproperty );                                                        
                                                                                                      
        pproperty = new ADValidation( ADValidation::PropertyCombo, "Identifier name duplicate" );     
        doInitValidationProperty( pproperty, "Warning" );                                             
        plistValidations->append( pproperty );                                                        
                                                                                                      
        pproperty = new ADValidation( ADValidation::PropertyCombo, "Identifier code duplicate" );     
        doInitValidationProperty( pproperty, "Warning" );                                             
        plistValidations->append( pproperty );                                                        
                                                                                                      
        pproperty = new ADValidation( ADValidation::PropertyCombo, "Identifier attribute missing" );  
        doInitValidationProperty( pproperty, "Warning" );                                             
        plistValidations->append( pproperty );                                                        
        break;                                                                                        
    case nValidationLevelHigh:                                                                        
        pproperty = new ADValidation( ADValidation::PropertyCombo, "Identifier name missing" );       
        doInitValidationProperty( pproperty, "Error" );                                               
        plistValidations->append( pproperty );                                                        
                                                                                                      
        pproperty = new ADValidation( ADValidation::PropertyCombo, "Identifier code missing" );       
        doInitValidationProperty( pproperty, "Warning" );                                             
        plistValidations->append( pproperty );                                                        
                                                                                                      
        pproperty = new ADValidation( ADValidation::PropertyCombo, "Identifier comment missing" );    
        doInitValidationProperty( pproperty, "Warning" );                                             
        plistValidations->append( pproperty );                                                        
                                                                                                      
        pproperty = new ADValidation( ADValidation::PropertyCombo, "Identifier description missing" );
        doInitValidationProperty( pproperty, "Information" );                                         
        plistValidations->append( pproperty );                                                        
                                                                                                      
        pproperty = new ADValidation( ADValidation::PropertyCombo, "Identifier name duplicate" );     
        doInitValidationProperty( pproperty, "Error" );                                               
        plistValidations->append( pproperty );                                                        
                                                                                                      
        pproperty = new ADValidation( ADValidation::PropertyCombo, "Identifier code duplicate" );     
        doInitValidationProperty( pproperty, "Error" );                                               
        plistValidations->append( pproperty );                                                        
                                                                                                      
        pproperty = new ADValidation( ADValidation::PropertyCombo, "Identifier attribute missing" );  
        doInitValidationProperty( pproperty, "Error" );                                               
        plistValidations->append( pproperty );                                                        
        break;                                                                                        
    }                                                                                                 
*/
    return mapClasses;
}

/*!
    getEntity
    
    Return the entity we belong to.
*/
LMEntityNormal *LMIdentifier::getEntity()
{
    return (LMEntityNormal*)getParent( "LMEntityNormal" );
}

/*!
    doSave
    
    Save ourself to the XML.
*/
QDomElement LMIdentifier::doSave( QDomDocument *pdomDoc, QDomElement *pdomElemParent )
{
    QDomElement domElemThis = AWObject::doSave( pdomDoc, pdomElemParent );
    
    doSaveLMObject( pdomDoc, &domElemThis );

    if ( isPrimary() ) domElemThis.setAttribute( "Primary", "1" );

    return domElemThis;
}

/*!
    doLoad
    
    Load ourself from the given XML.
*/
bool LMIdentifier::doLoad( QDomElement *pdomElemThis )
{
    AWObject::doLoad( pdomElemThis );

    doLoadLMObject( pdomElemThis );

    bPrimary = pdomElemThis->attribute( "Primary", "0" ).toInt();

    return true;
}

/*!
    doValidate
    
    Validate ourself.
*/
void LMIdentifier::doValidate( ADValidation::Strictness nStrictness, ADObjectPathItem::enumValueTypes nValueType, ADObjectPathList listObjectPathItems )
{
    Q_UNUSED(nStrictness);
    Q_UNUSED(nValueType);
    Q_UNUSED(listObjectPathItems);
/*
    QString     stringCheck;                                                                                                          
    QString     stringCheckLevel;                                                                                                     
    LMModel *   pmodel = (LMModel*)getParent( "LMModel" );                                                                      
                                                                                                                                      
    // Name...                                                                                                                        
    stringCheck         = "Identifier name missing";                                                                                  
    stringCheckLevel    = pmodel->getValidationSeverity( stringCheck );                                                          
    if ( !stringCheckLevel.isEmpty() )                                                                                                
    {                                                                                                                                 
        if ( getName().isEmpty() )                                                                                                    
            eventOutputValidate( listObjectPathItems, stringCheckLevel, stringCheck );                                         
    }                                                                                                                                 
                                                                                                                                      
    // Code...                                                                                                                        
    stringCheck         = "Identifier code missing";                                                                                  
    stringCheckLevel    = pmodel->getValidationSeverity( stringCheck );                                                          
    if ( !stringCheckLevel.isEmpty() )                                                                                                
    {                                                                                                                                 
        if ( getCode().isEmpty() )                                                                                                    
            eventOutputValidate( listObjectPathItems, stringCheckLevel, stringCheck + " (" + getName() + ")" );                
    }                                                                                                                                 
                                                                                                                                      
    // Comment...                                                                                                                     
    stringCheck         = "Identifier comment missing";                                                                               
    stringCheckLevel    = pmodel->getValidationSeverity( stringCheck );                                                          
    if ( !stringCheckLevel.isEmpty() )                                                                                                
    {                                                                                                                                 
        if ( getComment().isEmpty() )                                                                                                 
            eventOutputValidate( listObjectPathItems, stringCheckLevel, stringCheck + " (" + getName() + ")" );                
    }                                                                                                                                 
                                                                                                                                      
    // Description...                                                                                                                 
    stringCheck         = "Identifier description missing";                                                                           
    stringCheckLevel    = pmodel->getValidationSeverity( stringCheck );                                                          
    if ( !stringCheckLevel.isEmpty() )                                                                                                
    {                                                                                                                                 
        if ( getDescription().isEmpty() )                                                                                             
            eventOutputValidate( listObjectPathItems, stringCheckLevel, stringCheck + " (" + getName() + ")" );                
    }                                                                                                                                 
                                                                                                                                      
    // Duplicate?                                                                                                                     
    {                                                                                                                                 
        bool    bCheckName    = false;                                                                                                
        bool    bCheckCode    = false;                                                                                                
        bool *  pbCheckName   = 0;                                                                                                    
        bool *  pbCheckCode   = 0;                                                                                                    
        QString stringCheckName;                                                                                                      
        QString stringCheckLevelName;                                                                                                 
        QString stringCheckCode;                                                                                                      
        QString stringCheckLevelCode;                                                                                                 
                                                                                                                                      
        if ( !getName().isEmpty() )                                                                                                   
        {                                                                                                                             
            stringCheckName         = "Identifier name duplicate";                                                                    
            stringCheckLevelName    = pmodel->getValidationSeverity( stringCheckName );                                          
            if ( !stringCheckLevelName.isEmpty() )                                                                                    
                pbCheckName = &bCheckName;                                                                                            
        }                                                                                                                             
                                                                                                                                      
        if ( !getCode().isEmpty() )                                                                                                   
        {                                                                                                                             
            stringCheckCode         = "Identifier code duplicate";                                                                    
            stringCheckLevelCode    = pmodel->getValidationSeverity( stringCheckCode );                                          
            if ( !stringCheckLevelCode.isEmpty() )                                                                                    
                pbCheckCode = &bCheckCode;                                                                                            
        }                                                                                                                             
                                                                                                                                      
        if ( pbCheckName || pbCheckCode )                                                                                             
        {                                                                                                                             
            if ( pmodel->getDuplicate( this, pbCheckName, pbCheckCode ) )                                                             
            {                                                                                                                         
                if ( bCheckName )                                                                                                     
                    eventOutputValidate( listObjectPathItems, stringCheckLevelName, stringCheckName + " (" + getName() + ")" );
                if ( bCheckCode )                                                                                                     
                    eventOutputValidate( listObjectPathItems, stringCheckLevelCode, stringCheckCode + " (" + getName() + ")" );
            }                                                                                                                         
        }                                                                                                                             
    }                                                                                                                                 
                                                                                                                                      
    // Must have at least one Attribute...                                                                                            
    stringCheck         = "Identifier attribute missing";                                                                             
    stringCheckLevel    = pmodel->getValidationSeverity( stringCheck );                                                          
    if ( !stringCheckLevel.isEmpty() )                                                                                                
    {                                                                                                                                 
        if ( getUses( QString(), QString(), "LMAttribute" ).count() < 1 )                                                             
            eventOutputValidate( listObjectPathItems, stringCheckLevel, stringCheck + " (" + getName() + ")" );                
    }                                                                                                                                 
*/
}

/*!
    doGoToView
    
    Invoke our standard view.
*/
void LMIdentifier::doGoToView( ADObjectPathList, uint )
{
    slotObjectDialog();
}


