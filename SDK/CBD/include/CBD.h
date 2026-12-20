#ifndef CBD_H
#define CBD_H

#ifdef Q_OS_WIN
    #include <QtZlib/zlib.h>
#else
    #include <zlib.h>
#endif

#include <QtWidgets>
#include <QDomDocument>

#define cbdApprox( n1, n2, n ) ( abs( n1 - n2 ) <= n ? true : false )

namespace CBD 
{
    // 
	enum Standards
	{
		StandardISO92,
		StandardOpenGroup,
		StandardODBC
	};

    // 
    enum Edges
    {
        EdgeLeft = 0,
        EdgeRight,
        EdgeTop,
        EdgeBottom
    };

    enum EdgeCenters
    {
        EdgeCenterLeft = 0,
        EdgeCenterRight,
        EdgeCenterTop,
        EdgeCenterBottom,
        EdgeCenterCenter
    };

	// resize
	enum RectangleCorners
	{
		RectangleTopLeft = 0,
		RectangleTopRight,
		RectangleBottomRight,
		RectangleBottomLeft
	};

	// static sinks
	enum RectangleStaticSinks
	{
		RectangleStaticSinkTop = 0,
		RectangleStaticSinkBottom,
		RectangleStaticSinkLeft,
		RectangleStaticSinkRight,
		RectangleStaticSinkCenter
	};

	// compass directions
	enum DirectionTypes	// order is important
	{
		DirectionN = 0,
		DirectionE,
		DirectionS,
		DirectionW,
		DirectionNE,
		DirectionSE,
		DirectionSW,
		DirectionNW,
		DirectionUnknown // use as null
	};
	extern const char *DirectionTypeStrings[9];

	// line ends
	enum EOLTypes
	{
		EOLBegin,
		EOLEnd,
		EOLNeither		// use as null
	};
	extern const char *EOLTypeStrings[3];

    // a font with complete presentation info
    // convenient to return via a 'getter'
    typedef struct CBDText
    {
        QFont               font;
        QColor              color;   // foreground
        QBrush              brush;   // background
        Qt::AlignmentFlag   nVAlign;
        Qt::AlignmentFlag   nHAlign;

        // C++ 20 
        // bool operator==(const CBDText& other) const = default;

        // C++ 17
        bool operator==(const CBDText& other) const 
        {
            return  font    == other.font && 
                    color   == other.color &&
                    brush   == other.brush &&
                    nVAlign == other.nVAlign &&
                    nHAlign == other.nHAlign;
        }

    } CBDText;

    [[maybe_unused]]
    static QColor getContrastingColor( const QColor &c ) 
    {
        // Calculate relative luminance (perceived brightness)
        double luminance = (0.299 * c.redF()) + 
                           (0.587 * c.greenF()) + 
                           (0.114 * c.blueF());

        // Return black for bright backgrounds, white for dark backgrounds
        return (luminance > 0.5) ? QColor(Qt::black) : QColor(Qt::white);
    }

    [[maybe_unused]]
    static bool isPixmapEqual( const QPixmap &p1, const QPixmap &p2 )
    {
        if ( p1.cacheKey() == p2.cacheKey() ) return true;
        if ( p1.size() != p2.size() || p1.devicePixelRatio() != p2.devicePixelRatio() ) return false;
        return p1.toImage() == p2.toImage();
    }
};

#endif

