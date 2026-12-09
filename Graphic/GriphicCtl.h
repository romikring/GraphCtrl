// GriphicCtl.h : Declaration of the CGriphicCtl
#pragma once
#include <cmath>
#include "resource.h"       // main symbols
#include <atlctl.h>
#include "Graphic_i.h"
#include "_IGriphicCtlEvents_CP.h"

#if defined(_WIN32_WCE) && !defined(_CE_DCOM) && !defined(_CE_ALLOW_SINGLE_THREADED_OBJECTS_IN_MTA)
#error "Single-threaded COM objects are not properly supported on Windows CE platform, such as the Windows Mobile platforms that do not include full DCOM support. Define _CE_ALLOW_SINGLE_THREADED_OBJECTS_IN_MTA to force ATL to support creating single-thread COM object's and allow use of it's single-threaded COM object implementations. The threading model in your rgs file was set to 'Free' as that is the only threading model supported in non DCOM Windows CE platforms."
#endif

using namespace ATL;



// CGriphicCtl
class ATL_NO_VTABLE CGriphicCtl :
	public CComObjectRootEx<CComSingleThreadModel>,
	public CStockPropImpl<CGriphicCtl, IGriphicCtl>,
	public IPersistStreamInitImpl<CGriphicCtl>,
	public IOleControlImpl<CGriphicCtl>,
	public IOleObjectImpl<CGriphicCtl>,
	public IOleInPlaceActiveObjectImpl<CGriphicCtl>,
	public IViewObjectExImpl<CGriphicCtl>,
	public IOleInPlaceObjectWindowlessImpl<CGriphicCtl>,
	public ISupportErrorInfo,
	public IConnectionPointContainerImpl<CGriphicCtl>,
	public CProxy_IGriphicCtlEvents<CGriphicCtl>,
	public IObjectWithSiteImpl<CGriphicCtl>,
	public IServiceProviderImpl<CGriphicCtl>,
	public IPersistStorageImpl<CGriphicCtl>,
	public ISpecifyPropertyPagesImpl<CGriphicCtl>,
	public IQuickActivateImpl<CGriphicCtl>,
#ifndef _WIN32_WCE
	public IDataObjectImpl<CGriphicCtl>,
#endif
	public IProvideClassInfo2Impl<&CLSID_GriphicCtl, &__uuidof(_IGriphicCtlEvents), &LIBID_GraphicLib>,
	public IPropertyNotifySinkCP<CGriphicCtl>,
	public IObjectSafetyImpl<CGriphicCtl, INTERFACESAFE_FOR_UNTRUSTED_CALLER>,
	public CComCoClass<CGriphicCtl, &CLSID_GriphicCtl>,
	public CComControl<CGriphicCtl>
{
public:

	CGriphicCtl() : m_Points{}, m_bgColor{ RGB(0x85, 0x14, 0x4B) }, m_fgColor{ RGB(0x01, 0xFF, 0x70) }
	{
		m_A = 3.0;
		m_B = 6.0;
		m_nPoints = 0;
		m_MinX = 0.1;
		m_MaxX = 8.0;
		m_MinY = -6.0;
		m_MaxY = 3.0;
		m_bGraphVisible = false;
	}

DECLARE_OLEMISC_STATUS(OLEMISC_RECOMPOSEONRESIZE |
	OLEMISC_CANTLINKINSIDE |
	OLEMISC_INSIDEOUT |
	OLEMISC_ACTIVATEWHENVISIBLE |
	OLEMISC_SETCLIENTSITEFIRST
)

DECLARE_REGISTRY_RESOURCEID(IDR_GRIPHICCTL)


BEGIN_COM_MAP(CGriphicCtl)
	COM_INTERFACE_ENTRY(IGriphicCtl)
	COM_INTERFACE_ENTRY(IDispatch)
	COM_INTERFACE_ENTRY(IViewObjectEx)
	COM_INTERFACE_ENTRY(IViewObject2)
	COM_INTERFACE_ENTRY(IViewObject)
	COM_INTERFACE_ENTRY(IOleInPlaceObjectWindowless)
	COM_INTERFACE_ENTRY(IOleInPlaceObject)
	COM_INTERFACE_ENTRY2(IOleWindow, IOleInPlaceObjectWindowless)
	COM_INTERFACE_ENTRY(IOleInPlaceActiveObject)
	COM_INTERFACE_ENTRY(IOleControl)
	COM_INTERFACE_ENTRY(IOleObject)
	COM_INTERFACE_ENTRY(IPersistStreamInit)
	COM_INTERFACE_ENTRY2(IPersist, IPersistStreamInit)
	COM_INTERFACE_ENTRY(ISupportErrorInfo)
	COM_INTERFACE_ENTRY(IConnectionPointContainer)
	COM_INTERFACE_ENTRY(ISpecifyPropertyPages)
	COM_INTERFACE_ENTRY(IQuickActivate)
	COM_INTERFACE_ENTRY(IPersistStorage)
#ifndef _WIN32_WCE
	COM_INTERFACE_ENTRY(IDataObject)
#endif
	COM_INTERFACE_ENTRY(IProvideClassInfo)
	COM_INTERFACE_ENTRY(IProvideClassInfo2)
	COM_INTERFACE_ENTRY(IObjectWithSite)
	COM_INTERFACE_ENTRY(IServiceProvider)
	COM_INTERFACE_ENTRY_IID(IID_IObjectSafety, IObjectSafety)
END_COM_MAP()

BEGIN_PROP_MAP(CGriphicCtl)
	PROP_DATA_ENTRY("_cx", m_sizeExtent.cx, VT_UI4)
	PROP_DATA_ENTRY("_cy", m_sizeExtent.cy, VT_UI4)
#ifndef _WIN32_WCE
	PROP_ENTRY_TYPE("BackColor", DISPID_BACKCOLOR, CLSID_StockColorPage, VT_UI4)
#endif
#ifndef _WIN32_WCE
	PROP_ENTRY_TYPE("ForeColor", DISPID_FORECOLOR, CLSID_StockColorPage, VT_UI4)
#endif
	// Example entries
	// PROP_ENTRY_TYPE("Property Name", dispid, clsid, vtType)
	// PROP_PAGE(CLSID_StockColorPage)
END_PROP_MAP()

BEGIN_CONNECTION_POINT_MAP(CGriphicCtl)
	CONNECTION_POINT_ENTRY(IID_IPropertyNotifySink)
	CONNECTION_POINT_ENTRY(__uuidof(_IGriphicCtlEvents))
END_CONNECTION_POINT_MAP()

BEGIN_MSG_MAP(CGriphicCtl)
	CHAIN_MSG_MAP(CComControl<CGriphicCtl>)
	DEFAULT_REFLECTION_HANDLER()
	MESSAGE_HANDLER(WM_LBUTTONDOWN, OnLButtonDown)
	MESSAGE_HANDLER(WM_RBUTTONDOWN, OnRButtonDown)
END_MSG_MAP()
// Handler prototypes:
//  LRESULT MessageHandler(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled);
//  LRESULT CommandHandler(WORD wNotifyCode, WORD wID, HWND hWndCtl, BOOL& bHandled);
//  LRESULT NotifyHandler(int idCtrl, LPNMHDR pnmh, BOOL& bHandled);

// ISupportsErrorInfo
	STDMETHOD(InterfaceSupportsErrorInfo)(REFIID riid)
	{
		static const IID* const arr[] =
		{
			&IID_IGriphicCtl,
		};

		for (int i=0; i<sizeof(arr)/sizeof(arr[0]); i++)
		{
			if (InlineIsEqualGUID(*arr[i], riid))
				return S_OK;
		}
		return S_FALSE;
	}

// IViewObjectEx
	DECLARE_VIEW_STATUS(VIEWSTATUS_SOLIDBKGND | VIEWSTATUS_OPAQUE)

// IGriphicCtl
public:
	int worldToPx(double x, const RECT& rc) const
	{
		int w = rc.right - rc.left;
		return rc.left + (int)((x - m_eMinX) * w / (m_eMaxX - m_eMinX));
	}

	int worldToPy(double y, const RECT& rc) const
	{
		int h = rc.bottom - rc.top;
		return rc.bottom - (int)((y - m_eMinY) * h / (m_eMaxY - m_eMinY));
	}

	LRESULT OnLButtonDown(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled)
	{
		if (m_bGraphVisible) {
			CComBSTR bs(L"Error: Graph is visiable already.");
			Fire_OnGraphError(bs);
			return 0;
		}

		m_bGraphVisible = true;
		FireViewChange();
		return 0;
	}

	LRESULT OnRButtonDown(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled)
	{
		if (!m_bGraphVisible) {
			CComBSTR bs(L"Error: Graph is hidden already.");
			Fire_OnGraphError(bs);
			return 0;
		}

		m_bGraphVisible = false;
		FireViewChange();

		return 0;
	}

	HRESULT OnDraw(ATL_DRAWINFO& di)
	{
		RECT& rc = *(RECT*)di.prcBounds;

		HRGN hRgnOld = nullptr;
		if (GetClipRgn(di.hdcDraw, hRgnOld) != 1) {
			hRgnOld = nullptr;
		}
		bool bSelectOldRgn = false;

		HRGN hRgnNew = CreateRectRgn(rc.left, rc.top, rc.right, rc.bottom);
		if (hRgnNew != nullptr)
			bSelectOldRgn = (SelectClipRgn(di.hdcDraw, hRgnNew) != ERROR);

		Rectangle(di.hdcDraw, rc.left, rc.top, rc.right, rc.bottom);

		COLORREF colBack;
		OleTranslateColor(m_bgColor, NULL, &colBack);
		HBRUSH hbr = ::CreateSolidBrush(colBack);
		::FillRect(di.hdcDraw, &rc, hbr);
		::DeleteObject(hbr);

		HDC hdc = di.hdcDraw;

		if (m_bGraphVisible) {
			computeBounds();

			HPEN hPen = ::CreatePen(PS_SOLID, 1, RGB(128, 128, 128));
			HPEN hOldPen = (HPEN)::SelectObject(hdc, hPen);

			int py = worldToPy(0.0, rc);
			::MoveToEx(hdc, rc.left, py, nullptr);
			::LineTo(hdc, rc.right, py);

			int px = worldToPx(0.0, rc);
			::MoveToEx(hdc, px, rc.bottom, nullptr);
			::LineTo(hdc, px, rc.top);

			::SelectObject(hdc, hOldPen);
			::DeleteObject(hPen);

			calcCoords(rc);
			if (m_nPoints >= 2)
			{
				COLORREF colFore;
				OleTranslateColor(m_fgColor, NULL, &colFore);

				HPEN hPen = ::CreatePen(PS_SOLID, 4, colFore);
				HPEN hOldPen = (HPEN)::SelectObject(hdc, hPen);

				::Polyline(hdc, m_Points, m_nPoints);

				::SelectObject(hdc, hOldPen);
				::DeleteObject(hPen);
			}
		}

		if (bSelectOldRgn) {
			SelectClipRgn(di.hdcDraw, hRgnOld);
		}
		if (hRgnNew != nullptr) {
			DeleteObject(hRgnNew);
		}

		return S_OK;
	}

	void OnBackColorChanged()
	{
		ATLTRACE(_T("OnBackColorChanged\n"));
	}
	void OnForeColorChanged()
	{
		ATLTRACE(_T("OnForeColorChanged\n"));
	}
	STDMETHOD(_InternalQueryService)(REFGUID /*guidService*/, REFIID /*riid*/, void** /*ppvObject*/)
	{
		return E_NOTIMPL;
	}

	DECLARE_PROTECT_FINAL_CONSTRUCT()

	HRESULT FinalConstruct()
	{
		return S_OK;
	}

	void FinalRelease()
	{
	}
	STDMETHOD(get_A)(double* pVal);
	STDMETHOD(put_A)(double newVal);
	STDMETHOD(get_B)(double* pVal);
	STDMETHOD(put_B)(double newVal);

	void calcCoords(const RECT& rc);
	void drawAxes(HDC hdc, const RECT& rc);
	void computeBounds();

	public:
		OLE_COLOR m_clrBackColor;
		OLE_COLOR m_clrForeColor;
	private:
		COLORREF m_bgColor, m_fgColor;
		double m_eMinX, m_eMaxX;
		double m_eMinY, m_eMaxY;
		double m_MinX, m_MaxX;
		double m_MinY, m_MaxY;
		double m_A, m_B;
		bool m_bGraphVisible;

		POINT m_Points[200];
		int m_nPoints;
};

OBJECT_ENTRY_AUTO(__uuidof(GriphicCtl), CGriphicCtl)
