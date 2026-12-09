// dllmain.h : Declaration of module class.

class CGraphicModule : public ATL::CAtlDllModuleT< CGraphicModule >
{
public :
	DECLARE_LIBID(LIBID_GraphicLib)
	DECLARE_REGISTRY_APPID_RESOURCEID(IDR_GRAPHIC, "{4aeb3795-cb3e-4eef-a09f-8c28d65258f0}")
};

extern class CGraphicModule _AtlModule;
