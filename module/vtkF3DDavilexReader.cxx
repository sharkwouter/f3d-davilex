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

  std::FILE * fd = std::fopen(this->FileName.c_str(), "rb");

  if (fd)
  {
    uint32_t vertexCount = 0;
	  uint32_t triangleCount = 0;

    float* vertices = NULL;
    float* normals = NULL;
    float* textureVertices = NULL;

    uint16_t* vertexEdge = NULL;
    uint16_t* normalEdge = NULL;
    
		uint32_t size = 0;
		std::fread(&size, 1, sizeof(uint32_t), fd);
		if (size != 4294967295)
				std::fseek(fd, 0, SEEK_SET);

		std::fread((void *) &vertexCount, 1, sizeof(uint32_t), fd);
		std::fread((void *) &triangleCount, 1, sizeof(uint32_t), fd);
  
		if (vertexCount > 0 || triangleCount > 0)
		{
			vertices = new float[vertexCount * 3];
			normals = new float[vertexCount * 3];
			textureVertices = new float[vertexCount * 2];

			for (int i = 0; i < vertexCount; i++)
			{
				std::fread((void *) &vertices[i * 3], 1, sizeof(float), fd);
				std::fread((void *) &vertices[i * 3 + 1], 1, sizeof(float), fd);
				std::fread((void *) &vertices[i * 3 + 2], 1, sizeof(float), fd);

				std::fread((void *) &normals[i * 3], 1, sizeof(float), fd);
				std::fread((void *) &normals[i * 3 + 1], 1, sizeof(float), fd);
				std::fread((void *) &normals[i * 3 + 2], 1, sizeof(float), fd);

				std::fread((void *) &textureVertices[i * 2], 1, sizeof(float), fd);
				std::fread((void *) &textureVertices[i * 2 + 1], 1, sizeof(float), fd);

				std::fseek(fd, 17, SEEK_CUR);
			}

			normalEdge = new uint16_t[triangleCount];
			vertexEdge = new uint16_t[triangleCount * 3];

			for (int i = 0; i < triangleCount; i++)
			{
				std::fread((void *) &vertexEdge[i * 3], 1, sizeof(uint16_t), fd);
				std::fread((void *) &vertexEdge[i * 3 + 2], 1, sizeof(uint16_t), fd);
				std::fread((void *) &vertexEdge[i * 3 + 1], 1, sizeof(uint16_t), fd);
				std::fread((void *) &normalEdge[i], 1, sizeof(uint16_t), fd);

				std::fseek(fd, 1, SEEK_CUR);
			}
		}

    // Since this example is only for reading point clouds, we just have to fill a vtkPoints
    // In case you need polygons too, you would have to fill a vtkCellArray too
    // and give it to vtkPolyData::SetPolys
    vtkNew<vtkPoints> points;

    // points->SetNumberOfPoints(vertexCount);
    for (size_t i = 0; i < vertexCount; i ++)
    {
      // This is a simple call to add a new 3D point given 3 floating point values
      points->InsertNextPoint(vertices[i * 3], vertices[i * 3 + 2], vertices[i * 3 + 1]);
    }
    output->SetPoints(points);

    vtkNew<vtkFloatArray> normalArray;
    normalArray->SetNumberOfComponents(3);
    normalArray->SetName("Normal");
    normalArray->SetNumberOfTuples(vertexCount);
    for (unsigned int i = 0; i < vertexCount; i++)
    {
      float tuple[3] = { normals[i * 3], normals[i * 3 + 1], normals[i * 3 + 2] };
      normalArray->SetTypedTuple(i, tuple);
    }

    vtkNew<vtkCellArray> cells;
    cells->AllocateExact(triangleCount, 3 * triangleCount);

    for (unsigned int i = 0; i < triangleCount; i++)
    {
      vtkIdType triangle[3] = { vertexEdge[i * 3], vertexEdge[i * 3 + 2], vertexEdge[i * 3 + 1]};
      cells->InsertNextCell(3, triangle);
    }

    output->SetPolys(cells);
    output->GetPointData()->SetNormals(normalArray);


    std::fclose(fd);
  }
  else
  {
    vtkErrorMacro("File " << this->FileName << " cannot be found.");
    return 0;
  }

  return 1;
}
