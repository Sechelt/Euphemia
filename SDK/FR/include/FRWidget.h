#ifndef H_FRWidget
#define H_FRWidget

#include "FRObject.h"

/*!
 * \brief A wrapper for a QWidget.
 * 
 * This looks after things which are common for all QWidget based features.
 * The actual widget object only exists when the form/dialog/widget editor is open. 
 * 
 * Another way too look at this wrapper is as a proxy interface between the
 * ADObject domain (app storage) and the QWidget domain.
 * 
 * \author pharvey (2026-12-19)
 */
class FRWidget : public FRCanvas
{
    Q_OBJECT
public:

    explicit FRWidget( FRForm *pForm, const QString &stringName = QString() );
    virtual ~FRWidget();

    virtual void setVisible( bool ) override;
    virtual void setGeometry( const QRect &r ) override;
    virtual void setSizePolicy( const QSizePolicy &sizePolicy );
    virtual void setSizeConstraints( const QSize &sizeMin, const QSize &sizeMax );
    virtual void setSizeIncrement( const QSize & );
    virtual void setMargins( const QMargins & );

    virtual QString         getFriendlyClassName() override { return tr( "Widget" ); }
    virtual AWDataWidget *  getObjectWidget( QWidget *pWidgetParent = nullptr ) override;
    virtual AWPropWidget *  getPropWidget( QWidget *pWidgetParent = nullptr ) override;
    virtual QSizePolicy     getSizePolicy()     { return sizePolicy;   }
    virtual QSize           getSizeMinimum()    { return sizeMinimum;   }
    virtual QSize           getSizeMaximum()    { return sizeMaximum;   }
    virtual QSize           getSizeIncrement()  { return sizeIncrement; }
    virtual QMargins        getMargins()        { return margins;       }
    virtual QLayout *       getLayout() override;

    virtual QDomElement doSave( QDomDocument *pdomDoc, QDomElement *pdomElemParent ) override;
    virtual bool doLoad( QDomElement *pdomElem ) override;

signals:
    void signalChangedSizePolicy( const QSizePolicy &sizePolicy );
    void signalChangedSizeConstraints( const QSize &, const QSize & );
    void signalChangedSizeIncrement( const QSize & );
    void signalChangedMargins( const QMargins & );

public slots:
    virtual void slotGeometry( const QRect &r ) override;
    virtual void slotSizePolicy( const QSizePolicy &sizePolicy );
    virtual void slotSizeConstraints( const QSize &, const QSize & );
    virtual void slotSizeIncrement( const QSize & );
    virtual void slotMargins( const QMargins & );

protected:
    bool        bSizeConstraintsNull = true;    // we try to init with widget defaults when widget created
    QSizePolicy sizePolicy;                     //
    QSize       sizeMinimum;                    // minimum width/height 
    QSize       sizeMaximum;                    // maximum width/height
    QSize       sizeIncrement;                  // step size
    QMargins    margins;                        // space around our content

    virtual QLayout *getParentLayout( QWidget *pWidget, QLayout *pLayout = nullptr );

    virtual void doPostCreateObject( FRFormEditorCanvas *pParent );
    virtual bool eventFilter( QObject *pObject, QEvent *pEvent ) override;
};

#endif


