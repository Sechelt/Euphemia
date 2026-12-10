#ifndef H_LMDataTypeWidget
#define H_LMDataTypeWidget

#include <AWObject.h>

class LMModel;
class LMDomain;
class LMDataItem;
class LMAttribute;
class LMDataTypeArgsWidget;

/*!
 * \class LMDataTypeWidget 
 * \brief An editor for specifying the data type. 
 *  
 * This is used by; \sa LMDomain, \sa LMDataItem, and \sa LMAttribute. 
 * 
 * LMDomain     - Edit data type.
 * LMDataItem   - Create/Select/Edit domain OR edit data type.
 * LMAttribute  - Create/Select/Edit data item.
 * 
 * \note Domains are unique within LMModel. They can be used by 0-n data items.
 * \note Data Items are unique within an LMEntity*.
 * \note Attributes are unique within an LMEntity*.
 * \note Attributes can not just have a domain.
 * 
 * The idea here is that data items can be created before any entities.
 * 
 * This is suported by; \sa LMDataTypeArgsWidget. 
 *  
 * \author pharvey (12/29/19)
 */
class LMDataTypeWidget : public QWidget
{
    Q_OBJECT
public:
    LMDataTypeWidget( QWidget *pParent, LMDomain *pDomain );
    LMDataTypeWidget( QWidget *pParent, LMDataItem *pDataItem );
    LMDataTypeWidget( QWidget *pParent, LMAttribute *pAttribute );
    virtual ~LMDataTypeWidget();

/*
signals:
    void signalDataItemChanged( LMDataItem *pDataItem );
    void signalDomainChanged( LMDomain *pDomain );
    void signalDataTypeChanged( const QString &s );
    void signalLengthChanged( const QString &s );
    void signalPrecision1Changed( const QString &s );
    void signalPrecision2Changed( const QString &s );
    void signalScaleChanged( const QString &s );
*/


protected slots:
    virtual void slotDataItemChanged( const QString &stringDataItem );
    virtual void slotDomainChanged( const QString &stringDomain );
    virtual void slotDataTypeChanged( const QString &stringDataType );
    virtual void slotLengthChanged( const QString &s );
    virtual void slotPrecision1Changed( const QString &s );
    virtual void slotPrecision2Changed( const QString &s );
    virtual void slotScaleChanged( const QString &s );

protected:
    // we must have one of these as per constructor 
    LMDomain *              pDomain     = nullptr;
    LMDataItem *            pDataItem   = nullptr;
    LMAttribute *           pAttribute  = nullptr;
    // this is retreived from one of the above
    LMModel *               pModel      = nullptr;
    // these are applied to the; domain, data item, or attribute as may be appropriate
    // an attribute will apply to its data item if it has one otherwise changes are discarded
    QComboBox *             pComboBoxDomain     = nullptr;        /*!< hidden when editing a domain                   */    
    QComboBox *             pComboBoxDataItem   = nullptr;      /*!< hidden when editing a domain or a data item    */    
    QComboBox *             pComboBoxDataType   = nullptr;
    QTextEdit *             pTextEditHelp       = nullptr;      
    LMDataTypeArgsWidget *  pDataTypeArgs       = nullptr;
    QList<ADObject*>        listDomains;          
    QList<ADObject*>        listDataItems;          
};

#endif 


