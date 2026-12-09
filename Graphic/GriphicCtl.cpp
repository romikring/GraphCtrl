// GriphicCtl.cpp : Implementation of CGriphicCtl
#include "pch.h"
#include "GriphicCtl.h"


STDMETHODIMP CGriphicCtl::get_A(double* pVal)
{
    *pVal = m_A;

    return S_OK;
}

STDMETHODIMP CGriphicCtl::put_A(double newVal)
{
    m_A = newVal;

    return S_OK;
}

STDMETHODIMP CGriphicCtl::get_B(double* pVal)
{
    *pVal = m_B;

    return S_OK;
}

STDMETHODIMP CGriphicCtl::put_B(double newVal)
{
    m_B = newVal;

    return S_OK;
}

void CGriphicCtl::calcCoords(const RECT& rc)
{
    m_nPoints = 0;

    if (m_eMaxX <= m_eMinX || m_eMaxY <= m_eMinY) return;
    if (m_B <= m_A) return;

    const int N = 200;
    for (int i = 0; i < N; ++i)
    {
        double t = (double)i / (N - 1);
        double x = m_A + t * (m_B - m_A);
        double y = log(x) - 5.0 * pow(sin(x), 2.0);

        int px = worldToPx(x, rc);
        int py = worldToPy(y, rc);

        // Клиппинг по рамке контрола
        if (px < rc.left)   px = rc.left;
        if (px > rc.right)  px = rc.right;
        if (py < rc.top)    py = rc.top;
        if (py > rc.bottom) py = rc.bottom;

        m_Points[i].x = px;
        m_Points[i].y = py;
    }
    m_nPoints = N;
}

void CGriphicCtl::drawAxes(HDC hdc, const RECT& rc)
{
    if (m_eMaxX <= m_eMinX || m_eMaxY <= m_eMinY) return;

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
}

void CGriphicCtl::computeBounds()
{
    m_eMinX = m_MinX;
    m_eMaxX = m_MaxX;

    if (m_A < m_eMinX) m_eMinX = m_A;
    if (m_B > m_eMaxX) m_eMaxX = m_B;
    if (m_eMinX > 0.0) m_eMinX = 0.0;
    if (m_eMaxX < 0.0) m_eMaxX = 0.0;

    m_eMinY = m_MinY;
    m_eMaxY = m_MaxY;
    if (m_eMinY > 0.0) m_eMinY = 0.0;
    if (m_eMaxY < 0.0) m_eMaxY = 0.0;
}
