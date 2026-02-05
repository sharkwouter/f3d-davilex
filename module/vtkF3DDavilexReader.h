#ifndef vtkF3DDavilexReader_h
#define vtkF3DDavilexReader_h

#include <vtkPolyDataAlgorithm.h>

/**
 * @class   vtkF3DExampleReader
 * @brief   Simple Example reader
 *
 * This reader is a very simple reader which illustrate how to create
 * a new VTK reader to integrate it into F3D.
 * It reads a text file (extension must be ".expl") which contains a point cloud.
 * Point coordinates are separated by spaces, tabs, or new lines.
 */
class vtkF3DDavilexReader : public vtkPolyDataAlgorithm
{
public:
  static vtkF3DDavilexReader* New();
  vtkTypeMacro(vtkF3DDavilexReader, vtkPolyDataAlgorithm);
  void PrintSelf(ostream& os, vtkIndent indent) override;

  ///@{
  /**
   * Get/Set the file name.
   */
  vtkSetMacro(FileName, std::string);
  vtkGetMacro(FileName, std::string);
  ///@}

protected:
  vtkF3DDavilexReader();
  ~vtkF3DDavilexReader() override;

  /**
   * Since the reader generate a vtkPolyData, we just have to derive from vtkPolyDataAlgorithm
   * and override this function.
   */
  int RequestData(vtkInformation*, vtkInformationVector**, vtkInformationVector*) override;

private:
  vtkF3DDavilexReader(const vtkF3DDavilexReader&) = delete;
  void operator=(const vtkF3DDavilexReader&) = delete;

  std::string FileName;
};

#endif
