import Lean

/- An independently written finite graph search for the unique size-24
   section. Anchoring any point of a new layer at 0 preserves differences.
   A 49-point completion needs 25 other points among three layers, so one
   layer would supply at least eight further (nonzero) vertices. -/
namespace Sidon11.Class24
set_option maxRecDepth 8192
set_option maxHeartbeats 0

def sectionPoints : List Nat := [0,1,2,4,8,16,32,64,128,256,15,51,85,106,150,171,219,279,297,374,430,457,464,485]

def forbidden (d : Nat) := (0xc6566bbab573b73d401fe6a30c1c2277afc066480e1426d43c86b5b95ed8bb75a040d21cf791a8b8a4ace794bddc9d744694de7aeb3ad37f8af9f1f83ffffff : Nat).testBit d

private def pairId (d : Nat) := (0x6517500000001132dc0000212000d6000f425c00001573540015c0005c375d8001ddd3558007cc004c0002d4960017700076000560d816000001d61115400054350015535db400000254b6748b4001f1001b600000000000000000000001970d01484c544bc7444800000943dc006d40055000000005d19500000000004452e0000000000000f66dcd400000000003d4000000065800001f274509000936c5927d80054c000cc138505375c730000000000000000012d3c800000b345c00001f500000754000000000000000003c4d34b0000000000116001f7000000000045400001d65cc006c991000e90021700000000002c9d4344f3000004ac0000000001141c8001480004832001520017164c00248c924400001b3001720015104431144001c615000a94a8000000085800348892c4007d069000490a4090018f001ae34000958000000000000002370000000000000003bd0d00170000004dc0000000002551c235000000403014274000ee43150240000013600000002572c0004d4008d80000000638006bce89d400000002bc008d000000ce0000042c006c0001bd340000003c2f13c00002765b94f23c00000c80008e000003c0005396f0b80e0004e9dc6e000a8429900000033c0000088950ae00068000480a0080029600000000ad0000000133330003ac00001f00006d000000b40d0004da556c534000008d8ccc794c00230004414c5b400130000302c000001b0a73a80074000a5ccd00087000002b0670004709c076363273d4b22c00000001ac00b5c0002c2b12ca632800002b743ced4c88600000000662ac46098062a8000000000000ad8854c50e3b06532c45094050282a128641a844090042284308c030880200400 >>> (10*d)) % 1024
private def first (d : Nat) : Fin 24 := Fin.ofNat (pairId d / 32)
private def last (d : Nat) : Fin 24 := Fin.ofNat (pairId d % 32)
private def point (i : Fin 24) := sectionPoints.get! i.val

private theorem decode_blocked : ∀ d : Fin 512, forbidden d.val = true →
    d.val = 0 ∨ (first d.val < last d.val ∧
    point (first d.val) ^^^ point (last d.val) = d.val) := by decide

private theorem encode_blocked : ∀ i j : Fin 24, i < j →
    forbidden (point i ^^^ point j) = true := by decide

theorem mask_exact (d : Fin 512) : forbidden d.val = true ↔
    d.val = 0 ∨ ∃ i j : Fin 24, i < j ∧ point i ^^^ point j = d.val := by
  constructor
  · intro h
    rcases decode_blocked d h with zero | pair
    · exact Or.inl zero
    · exact Or.inr ⟨_,_,pair⟩
  · intro h
    rcases h with zero | ⟨i,j,hij,eq⟩
    · rw [zero]; decide
    · rw [←eq]; exact encode_blocked i j hij

def edge (x y : Nat) : Bool := decide (x < y) && !(forbidden (x ^^^ y))
def vertices := (List.range 512).filter (fun x => !forbidden x)

def clique : List Nat → Prop
  | [] => True
  | x :: xs => (∀ y ∈ xs, edge x y = true) ∧ clique xs

def containsClique : Nat → List Nat → Bool
  | 0, _ => true
  | k+1, candidates => candidates.any (fun x =>
      containsClique k (candidates.filter (edge x)))

theorem search_complete (xs candidates : List Nat) (cl : clique xs)
    (subset : ∀ x ∈ xs, x ∈ candidates) : containsClique xs.length candidates = true := by
  induction xs generalizing candidates with
  | nil => rfl
  | cons x xs ih =>
    apply List.any_eq_true.mpr
    refine ⟨x, subset x (by simp), ih _ cl.2 ?_⟩
    intro y hy
    exact List.mem_filter.mpr ⟨subset y (by simp [hy]), cl.1 y hy⟩

private theorem graph_result : containsClique 8 vertices = false := by native_decide

theorem no_anchored_nine (xs : List Nat) (size : xs.length = 8)
    (admissible : ∀ x ∈ xs, x ∈ vertices) : ¬ clique xs := by
  intro h
  have hit := search_complete xs vertices h admissible
  rw [size, graph_result] at hit
  contradiction

#print axioms mask_exact
#print axioms no_anchored_nine
end Sidon11.Class24
