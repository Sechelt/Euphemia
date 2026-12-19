#ifndef H_FROpenGLWidget
#define H_FROpenGLWidget

#include <QOpenGLWidget>

#include "FRObject.h"

class FRForm;

class FROpenGLWidget : public FRWidget
{
    Q_OBJECT
public:

    explicit FROpenGLWidget( FRForm *pForm, const QString &stringName = QString() );
    virtual ~FROpenGLWidget();

    virtual QPixmap         getIcon() override;
    virtual QString         getFriendlyClassName() override { return tr( "Open GL Widget" ); }

    virtual void doCreateObject( FRFormEditorCanvas *pParent ) override;
};


#endif


