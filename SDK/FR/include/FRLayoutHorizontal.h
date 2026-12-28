#ifndef H_FRLayoutHorizontal
#define H_FRLayoutHorizontal

#include "FRLayoutLinear.h"

class FRLayoutHorizontal : public FRLayoutLinear
{
    Q_OBJECT
public:

    explicit FRLayoutHorizontal( FRForm *pForm, const QString &stringName = QString() );
    virtual ~FRLayoutHorizontal();

    virtual QPixmap getIcon() override;
    virtual QString getFriendlyClassName() override { return tr( "Layout Horizontal" ); }
    virtual QPoint  getDropPoint( const QPoint &pointPos );
    virtual QPoint  getDropIndex( const QPoint &pointDropPoint );

    virtual bool doDrop( FRCanvasObject *p, const QPoint &pointDropPoint );
    virtual bool doTake( FRCanvasObject *p );
    virtual void doCreateObject( FRFormEditorCanvas *pParent ) override;
};
 
/*!
 * \brief Capture when our geometry changes.
 * 
 * QWidgets in a QLayout have events we can filter to handle this but a QLayout within a QLayout
 * does not have these events. Fortunately; setGeometry is virtual so we intercept this here.
 * 
 * \note    Few methods in QHBoxLayout are virtual so this approach will not work for catching insert/remove
 *          via insertWidget or removeItem for example - that requires an event filter.
 * 
 * \author pharvey (2026-12-28)
 */
class FRHBoxLayout : public QHBoxLayout 
{
    Q_OBJECT
public:
    FRHBoxLayout( QWidget *pParent, FRLayoutHorizontal *p );
    FRHBoxLayout( FRLayoutHorizontal *p );

    void setGeometry( const QRect &rect ) override;

protected:
    FRLayoutHorizontal *pLayoutData = nullptr;
};

#endif


