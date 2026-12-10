// Handy Slicer: stand-ins for features that are left out of the mobile build (SLIC3R_MOBILE).
//
// The mobile build does not link OpenCASCADE (STEP), assimp (glTF/FBX), OpenCV (texture to
// colour) or the SVG/text-shape importers. The functions below keep the rest of libslic3r
// linking; each one reports that the feature is unavailable instead of doing the work.
#ifdef SLIC3R_MOBILE

#include "Format/STEP.hpp"
#include "Format/svg.hpp"
#include "Format/AssimpImport.hpp"
#include "TexturePainting.hpp"

#include <string>

namespace Slic3r {

// ---- STEP (OpenCASCADE) ------------------------------------------------------------

bool load_step(const char *, Model *, bool &, double, double, bool, ImportStepProgressFn, StepIsUtf8Fn, long &)
{
    return false;
}

bool StepPreProcessor::preprocess(const char *path, std::string &output_path)
{
    output_path = path ? path : "";
    return false;
}
bool StepPreProcessor::isUtf8File(const char *) { return true; }
bool StepPreProcessor::isUtf8(const std::string) { return true; }
bool StepPreProcessor::isGBK(const std::string) { return false; }
int  StepPreProcessor::preNum(const unsigned char) { return 0; }

Step::Step(fs::path path, ImportStepProgressFn stepFn, StepIsUtf8Fn isUtf8Fn)
    : m_path(path.string()), m_stepFn(std::move(stepFn)), m_utf8Fn(std::move(isUtf8Fn)) {}
Step::Step(std::string path, ImportStepProgressFn stepFn, StepIsUtf8Fn isUtf8Fn)
    : m_path(std::move(path)), m_stepFn(std::move(stepFn)), m_utf8Fn(std::move(isUtf8Fn)) {}
Step::~Step() = default;
Step::Step_Status Step::load() { return Step_Status::LOAD_ERROR; }
void Step::dump_structure_tree() const {}
unsigned int Step::get_triangle_num(double, double) { return 0; }
unsigned int Step::get_triangle_num_tbb(double, double) { return 0; }
void Step::clean_mesh_data() {}
Step::Step_Status Step::mesh(Model *, bool &, bool, double, double) { return Step_Status::MESH_ERROR; }
void Step::update_process(int, int, int, bool &) {}

// ---- SVG / assimp ------------------------------------------------------------------

bool load_svg(const char *, Model *, std::string &message)
{
    message = "SVG import is not available in this build.";
    return false;
}

bool load_assimp_textured_model(const std::string &, TexturedMesh &, std::string *error_message)
{
    if (error_message) *error_message = "glTF/FBX import is not available in this build.";
    return false;
}

// ---- Texture to colour (OpenCV) ----------------------------------------------------

namespace tex2color { struct MeshRepairCache {}; }

void MeshRepairCacheDeleter::operator()(tex2color::MeshRepairCache *p) const { delete p; }
MeshRepairCachePtr make_mesh_repair_cache() { return MeshRepairCachePtr(new tex2color::MeshRepairCache()); }

std::size_t texture_max_color_count() { return 0; }
bool mesh_repair_cache_can_skip_input(const MeshRepairCachePtr &, std::size_t, const TexturePaintingSettings &) { return false; }
bool mesh_repair_cache_win10_failed(const MeshRepairCachePtr &) { return false; }
bool copy_prepared_mesh_from_cache(const MeshRepairCachePtr &, PaintedMesh &) { return false; }
bool cluster_from_repair_cache(PaintedMesh &, const TexturePaintingSettings &, PaintProgressCallback, PaintCancelCallback) { return false; }
bool texture_to_painting(const TexturedMesh &, PaintedMesh &, const TexturePaintingSettings &, PaintProgressCallback, PaintCancelCallback) { return false; }
bool face_colors_to_painting(const TexturedMesh &, PaintedMesh &, const TexturePaintingSettings &, PaintProgressCallback, PaintCancelCallback) { return false; }
bool standard_3mf_colors_to_painting(const TexturedMesh &, PaintedMesh &, const TexturePaintingSettings &, PaintProgressCallback, PaintCancelCallback) { return false; }
std::vector<FilamentMatch> match_clusters_to_filaments(const std::vector<std::array<std::size_t, 3>> &,
                                                       const std::vector<std::array<float, 4>> &,
                                                       const std::vector<std::string> &)
{
    return {};
}
double compute_delta_e(const std::array<std::size_t, 3> &, const std::array<float, 4> &) { return 0.; }
double compute_delta_e(const std::array<std::size_t, 3> &, const std::array<std::size_t, 3> &) { return 0.; }
bool apply_painted_mesh_to_volume(const PaintedMesh &, const std::vector<FilamentMatch> &, ModelVolume &) { return false; }
bool decode_texture_to_pixels(const TextureImage &, std::vector<unsigned char> &, int &out_w, int &out_h)
{
    out_w = out_h = 0;
    return false;
}
bool sample_original_face_colors(const TexturedMesh &, std::vector<std::array<std::size_t, 3>> &) { return false; }

} // namespace Slic3r

#endif // SLIC3R_MOBILE
