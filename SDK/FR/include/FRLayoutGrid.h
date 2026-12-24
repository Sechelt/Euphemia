#ifndef H_FRLayoutGrid
#define H_FRLayoutGrid

#include "FRLayout.h"

class FRLayoutGrid : public FRLayout
{
    Q_OBJECT
public:

    explicit FRLayoutGrid( FRForm *pForm, const QString &stringName = QString() );
    virtual ~FRLayoutGrid();

    virtual void setVisible( bool ) override {};

    virtual QPixmap getIcon() override;
    virtual QString getFriendlyClassName() override { return tr( "Layout Grid" ); }
    virtual QPoint  getDropPoint( const QPoint &pointPos );

    virtual bool doDrop( FRCanvas *p, const QPoint &pointDropPoint );
    virtual void doCreateObject( FRFormEditorCanvas *pParent ) override;
};
 
#endif


