set(classes
  vtkF3DDavilexReader
  )

vtk_module_add_module(davilex::VTKExtensionsDavilexReader
  FORCE_STATIC
  CLASSES ${classes})
