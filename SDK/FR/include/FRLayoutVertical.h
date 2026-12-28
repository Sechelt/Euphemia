#ifndef H_FRLayoutVertical
#define H_FRLayoutVertical

#include "FRLayoutLinear.h"

class FRLayoutVertical : public FRLayoutLinear
{
    Q_OBJECT
public:

    explicit FRLayoutVertical( FRForm *pForm, const QString &stringName = QString() );
    virtual ~FRLayoutVertical();

    virtual void setVisible( bool ) override {};

    virtual QPixmap getIcon() override;
    virtual QString getFriendlyClassName() override { return tr( "Layout Vertical" ); }
    virtual QPoint  getDropPoint( const QPoint &pointPos ) override;
    virtual QPoint  getDropIndex( const QPoint &pointDropPoint ) override;

    virtual bool doDrop( FRCanvasObject *p, const QPoint &pointDropPoint ) override;
    virtual bool doTake( FRCanvasObject *p ) override;
    virtual void doCreateObject( FRFormEditorCanvas *pParent ) override;
};
 
#endif


