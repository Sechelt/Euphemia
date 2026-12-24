#ifndef H_FRLayoutHorizontal
#define H_FRLayoutHorizontal

#include "FRLayoutLinear.h"

class FRLayoutHorizontal : public FRLayoutLinear
{
    Q_OBJECT
public:

    explicit FRLayoutHorizontal( FRForm *pForm, const QString &stringName = QString() );
    virtual ~FRLayoutHorizontal();

    virtual void setVisible( bool ) override {};

    virtual QPixmap getIcon() override;
    virtual QString getFriendlyClassName() override { return tr( "Layout Horizontal" ); }
    virtual QPoint  getDropPoint( const QPoint &pointPos );

    virtual bool doDrop( FRCanvas *p, const QPoint &pointDropPoint );
    virtual void doCreateObject( FRFormEditorCanvas *pParent ) override;
};
 
#endif


