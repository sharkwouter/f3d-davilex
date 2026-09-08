#include "vtkF3DDavilexReader.h"

#include <cstdio>


#include <vtkFloatArray.h>
#include <vtkPointData.h>
#include <vtkPoints.h>
#include <vtkPolyData.h>

//----------------------------------------------------------------------------
vtkStandardNewMacro(vtkF3DDavilexReader);

//----------------------------------------------------------------------------
vtkF3DDavilexReader::vtkF3DDavilexReader()
{
  // All the readers have no input, this have to be specified to the VTK pipeline
  this->SetNumberOfInputPorts(0);
}

//----------------------------------------------------------------------------
vtkF3DDavilexReader::~vtkF3DDavilexReader() = default;

//----------------------------------------------------------------------------
void vtkF3DDavilexReader::PrintSelf(ostream& os, vtkIndent indent)
{
  this->Superclass::PrintSelf(os, indent);
  os << indent << "FileName: " << (this->FileName.empty() ? "(none)" : this->FileName) << "\n";
}

//----------------------------------------------------------------------------
int vtkF3DDavilexReader::RequestData(
  vtkInformation*, vtkInformationVector**, vtkInformationVector* outputVector)
{
  // vtkPolyData is the VTK class of surfacic mesh
  // Other data structure exists for volumetric mesh like vtkImageData or vtkUnstructuredGrid
  vtkPolyData* output = vtkPolyData::GetData(outputVector);

  std::ifstream f(this->FileName, std::ios::binary);

  if (f.is_open()) {
    int32_t starting_bytes = 0;
    f.read(reinterpret_cast<char*>(&starting_bytes), sizeof(int32_t));
    bool has_color = starting_bytes == -1;
    if (!has_color) {
      f.seekg(0, std::ios_base::beg);
    }

    uint32_t vertexCount = 0;
	  uint32_t triangleCount = 0;
    f.read(reinterpret_cast<char*>(&vertexCount), sizeof(uint32_t));
    f.read(reinterpret_cast<char*>(&triangleCount), sizeof(uint32_t));

    if (vertexCount > 2 && triangleCount > 0) {
      vtkNew<vtkPoints> vertices;
      vertices->Allocate(vertexCount);

      vtkNew<vtkFloatArray> normals;
      normals->SetNumberOfComponents(3);
      normals->SetNumberOfTuples(vertexCount);

      vtkNew<vtkCellArray> triangles;

      vtkNew<vtkFloatArray> textureCoordinates;
      textureCoordinates->SetNumberOfComponents(2);
      textureCoordinates->SetNumberOfTuples(vertexCount);

      for (int i = 0; i < vertexCount; i++) {
        float vertex[3], normal[3];
        f.read(reinterpret_cast<char*>(&vertex[0]), sizeof(float));
        f.read(reinterpret_cast<char*>(&vertex[1]), sizeof(float));
        f.read(reinterpret_cast<char*>(&vertex[2]), sizeof(float));
        vertices->InsertPoint(i, vertex);

        f.read(reinterpret_cast<char*>(&normal[0]), sizeof(float));
        f.read(reinterpret_cast<char*>(&normal[1]), sizeof(float));
        f.read(reinterpret_cast<char*>(&normal[2]), sizeof(float));
        normals->SetTypedTuple(i, normal);

        float texture_uv[2];
        f.read(reinterpret_cast<char*>(&texture_uv[1]), sizeof(float));
        f.read(reinterpret_cast<char*>(&texture_uv[0]), sizeof(float));
        textureCoordinates->SetTypedTuple(i, texture_uv);

        if (has_color) {
          // For now we ignore the colors
          f.seekg(16, std::ios_base::cur);
        }
        f.seekg(1, std::ios_base::cur);
      }

      for (int i = 0; i < triangleCount; i++)
      {
        uint16_t triangle[3], normalEdge;
        f.read(reinterpret_cast<char*>(&triangle[0]), sizeof(uint16_t));
        f.read(reinterpret_cast<char*>(&triangle[1]), sizeof(uint16_t));
        f.read(reinterpret_cast<char*>(&triangle[2]), sizeof(uint16_t));
        vtkIdType cell[3] = { triangle[0], triangle[1], triangle[2] };
        triangles->InsertNextCell(3, cell);

        f.seekg(3, std::ios_base::cur);
      }

      output->SetPoints(vertices);
      output->SetPolys(triangles);
      output->GetPointData()->SetNormals(normals);
      output->GetPointData()->SetTCoords(textureCoordinates);

      f.close();
    }
  } else {
    vtkErrorMacro("File " << this->FileName << " cannot be found.");
    return 0;
  }

  return 1;
}
