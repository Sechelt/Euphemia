#ifndef H_FRLayoutLinear
#define H_FRLayoutLinear

#include "FRLayout.h"

class FRLayoutLinear : public FRLayout
{
    Q_OBJECT
public:

    explicit FRLayoutLinear( FRForm *pForm, const QString &stringName = QString() );
    virtual ~FRLayoutLinear();

    virtual void setVisible( bool ) override;

    virtual QString getFriendlyClassName() override { return tr( "Layout Linear" ); }

    virtual QDomElement doSave( QDomDocument *pdomDoc, QDomElement *pdomElemParent ) override;
    virtual bool doLoad( QDomElement *pdomElem ) override;
    virtual void doPostLoad() override;                                                       

protected:
    // we need to know what we manage and which cell they are in even when the layout object does not exist
    // - could use Uses list and reorder as needed but this is easier...
    QVector<FRCanvasObject*>    vectorItems;    // used after load
    QVector<int>                vectorItemOIDs; // used during load (only) so we can resolve OID to pointer in doPostLoad
};
 
#endif


