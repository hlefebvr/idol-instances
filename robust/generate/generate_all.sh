#!/usr/bin/env bash
# Regenerates every robust collection from its generator.
#
# Usage: robust/generate/generate_all.sh <build_dir> [destination_dir] [collection...]
#
#   <build_dir>        CMake build directory of this repository (generators must be built)
#   [destination_dir]  where collections are written (default: robust/collection)
#   [collection...]    only regenerate these collections (default: all)
#
# Existing collection folders are deleted before being regenerated.

set -euo pipefail

HERE="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
BUILD_DIR="$(cd "$1" && pwd)"
DEST="${2:-$HERE/../collection}"
shift $(( $# >= 2 ? 2 : 1 ))
mkdir -p "$DEST"
DEST="$(cd "$DEST" && pwd)"

GEN="$BUILD_DIR/robust/generate"

# name | executable | arguments before destination (source folder, if any)
COLLECTIONS=(
  "uflp_Cheng_et_al_2021|uflp_Cheng_et_al_2021/uflp_Cheng_et_al_2021|$HERE/uflp_Cheng_et_al_2021/src"
  "cflp_Cheng_et_al_2021|cflp_Cheng_et_al_2021/cflp_Cheng_et_al_2021|$HERE/uflp_Cheng_et_al_2021/src"
  "cbp_Hanasusanto_et_al_2015|cbp_Hanasusanto_et_al_2015/cbp_Hanasusanto_et_al_2015|"
  "cbpl_Subramanyam_et_al_2020|cbp_Hanasusanto_et_al_2015/cbpl_Subramanyam_et_al_2020|"
  "kp_Arslan_et_al_2021|kp_Arslan_et_al_2021/kp_Arslan_et_al_2021|$HERE/kp_Arslan_et_al_2021/src"
  "mkp_Lefebvre_et_al_2024|mkp_Lefebvre_et_al_2024/mkp_Lefebvre_et_al_2024|$HERE/mkp_Lefebvre_et_al_2024/src"
  "srp_Subramanyam_2022|srp_Subramanyam_2022/srp_Subramanyam_2022|$HERE/srp_Subramanyam_2022/src"
  "ruc_Bertsimas_et_al_2013|ruc_Bertsimas_et_al_2013/ruc_Bertsimas_et_al_2013|$HERE/ruc_Bertsimas_et_al_2013/src"
  "ruc_cp_Bertsimas_et_al_2013|ruc_Bertsimas_et_al_2013/ruc_cp_Bertsimas_et_al_2013|$HERE/ruc_Bertsimas_et_al_2013/src"
  "rruflp_Alvarez_Miranda_et_al_2015|rruflp_Alvarez_Miranda_et_al_2015/rruflp_Alvarez_Miranda_et_al_2015|$HERE/rruflp_Alvarez_Miranda_et_al_2015/src"
  "scheduling_Rodriguez_Ballesteros_et_al_2026|scheduling_Rodriguez_Ballesteros_et_al_2026/scheduling_Rodriguez_Ballesteros_et_al_2026|$HERE/scheduling_Rodriguez_Ballesteros_et_al_2026/src"
  "spp_db_Lefebvre_et_al_2025|spp_db_Lefebvre_et_al_2025/spp_db_Lefebvre_et_al_2025|$HERE/spp_db_Lefebvre_et_al_2025/src"
  "spp_dkp_Lefebvre_et_al_2025|spp_dkp_Lefebvre_et_al_2025/spp_dkp_Lefebvre_et_al_2025|$HERE/spp_dkp_Lefebvre_et_al_2025/src"
  "uflp_Lefebvre_Thuerauf_2026|uflp_Lefebvre_Thuerauf_2026/uflp_Lefebvre_Thuerauf_2026|$HERE/uflp_Lefebvre_Thuerauf_2026/src"
  "mkp_Lefebvre_Thuerauf_2026|mkp_Lefebvre_Thuerauf_2026/mkp_Lefebvre_Thuerauf_2026|$HERE/mkp_Lefebvre_Thuerauf_2026/src"
  "fltp_Flambard_et_al_2026|fltp_Flambard_et_al_2026/fltp_Flambard_et_al_2026|$HERE/fltp_Flambard_et_al_2026/src"
  "ndp_Flambard_et_al_2026|ndp_Flambard_et_al_2026/ndp_Flambard_et_al_2026|$HERE/ndp_Flambard_et_al_2026/src"
  "cflp_Subramanyam_2022|cflp_Subramanyam_2022/cflp_Subramanyam_2022|$HERE/cflp_Subramanyam_2022/src"
  "rap_Lefebvre_et_al_2025|rap_Lefebvre_et_al_2025/rap_Lefebvre_et_al_2025|$HERE/rap_Lefebvre_et_al_2025/src"
  "rcpsp_Bold_Goerigk_2021|rcpsp_Bold_Goerigk_2021/rcpsp_Bold_Goerigk_2021|$HERE/rcpsp_Bold_Goerigk_2021/src"
  "wntj_Clautiaux_et_al_2023|wntj_Clautiaux_et_al_2023/wntj_Clautiaux_et_al_2023|$HERE/wntj_Clautiaux_et_al_2023/src"
  "wntjof_Clautiaux_et_al_2023|wntj_Clautiaux_et_al_2023/wntjof_Clautiaux_et_al_2023|$HERE/wntj_Clautiaux_et_al_2023/src"
  "spp_Hanasusanto_et_al_2015|spp_Hanasusanto_et_al_2015/spp_Hanasusanto_et_al_2015|"
  "pm_Subramanyam_et_al_2020|pm_Subramanyam_et_al_2020/pm_Subramanyam_et_al_2020|"
  "scd_Hanasusanto_et_al_2015|scd_Hanasusanto_et_al_2015/scd_Hanasusanto_et_al_2015|"
)

for entry in "${COLLECTIONS[@]}"; do
  IFS='|' read -r name exe src <<< "$entry"
  if [ $# -gt 0 ] && [[ ! " $* " == *" $name "* ]]; then
    continue
  fi
  echo "== $name"
  # keep the hand-written files (README.md, collection.toml) of the collection
  if [ -d "$DEST/$name" ]; then
    find "$DEST/$name" -mindepth 1 -maxdepth 1 -type d -exec rm -rf {} +
  fi
  mkdir -p "$DEST/$name"
  if [ -n "$src" ]; then
    "$GEN/$exe" "$src" "$DEST/$name"
  else
    "$GEN/$exe" "$DEST/$name"
  fi
done
