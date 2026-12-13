// UML class diagram in GOST style with full type coverage and zero crossings.
// Usage: #import "drawings/classes.typ": diagram
//        #diagram()  or  #diagram(scale: 118%)

#let _row(body, align-to: left) = block(
  width: 100%, height: 13.50pt, inset: (x: 6.00pt), clip: true,
  align(align-to + horizon, body),
)
#let _member(t, is-static, is-abstract) = _row({
  set text(style: if is-abstract { "italic" } else { "normal" })
  if is-static { underline(t) } else { t }
})
#let _section(items) = block(width: 100%, inset: (y: 3.00pt), spacing: 0pt, {
  if items.len() == 0 { block(height: 13.50pt) }
  for (t, st, ab) in items { _member(t, st, ab) }
})
#let _calc-h(stereo, attrs, methods, hide-attrs, hide-methods) = {
  let h = (if stereo != none { 33.0pt } else { 19.5pt }) + 3.5pt
  if not hide-attrs {
    h += 0.75pt + calc.max(1, attrs.len()) * 13.5pt + 6.0pt
  }
  if not hide-methods {
    h += 0.75pt + calc.max(1, methods.len()) * 13.5pt + 6.0pt
  }
  h
}
#let _class(
  x, y, cw, ch-override, stereo, name, is-abstract, attrs, methods,
  hide-attrs: false, hide-methods: false,
) = {
  let ch = if ch-override == auto {
    _calc-h(stereo, attrs, methods, hide-attrs, hide-methods)
  } else {
    ch-override
  }
  place(dx: x, dy: y, block(
    width: cw, height: ch, stroke: 0.75pt + rgb("#000000"),
    fill: rgb("#ffffff"), radius: 0.00pt, clip: true, inset: 0.75pt,
    stack(
      block(width: 100%, fill: rgb("#ffffff"), inset: (y: 3.00pt), spacing: 0pt, {
        if stereo != none { _row(align-to: center, text(size: 8.25pt, stereo)) }
        _row(align-to: center, {
          text(
            size: 10.50pt, weight: "bold",
            style: if is-abstract { "italic" } else { "normal" },
            name,
          )
        })
      }),
      if not hide-attrs { block(width: 100%, height: 0.75pt, fill: rgb("#000000")) },
      if not hide-attrs { _section(attrs) },
      if not hide-methods { block(width: 100%, height: 0.75pt, fill: rgb("#000000")) },
      if not hide-methods { _section(methods) },
    ),
  ))
}
#let _corner(x, y, w, h, content) = place(dx: x, dy: y, block(
  width: w, height: h,
  stroke: (paint: rgb("#000000"), thickness: 0.75pt, dash: (4.50pt, 3.00pt)),
  fill: rgb("#ffffff"), clip: true, inset: (x: 4pt, y: 2pt),
  align(center + horizon, text(size: 8.25pt, content)),
))
#let _edge(..pts) = {
  let pts = pts.pos()
  for i in range(pts.len() - 1) {
    place(line(
      start: pts.at(i), end: pts.at(i + 1),
      stroke: (paint: rgb("#000000"), thickness: 0.75pt),
    ))
  }
}
#let _dashed-edge(..pts) = {
  let pts = pts.pos()
  for i in range(pts.len() - 1) {
    place(line(
      start: pts.at(i), end: pts.at(i + 1),
      stroke: (paint: rgb("#000000"), thickness: 0.75pt, dash: (4.50pt, 3.00pt)),
    ))
  }
}
// Open V-shaped arrowhead pointing into (x, y) from dir in ("up", "down", "left", "right").
#let _arrow-head(x, y, dir) = {
  let s = 6.5pt
  let w = 3.5pt
  let (a, b) = if dir == "up" {
    ((x - w, y + s), (x + w, y + s))
  } else if dir == "down" {
    ((x - w, y - s), (x + w, y - s))
  } else if dir == "left" {
    ((x + s, y - w), (x + s, y + w))
  } else {
    ((x - s, y - w), (x - s, y + w))
  }
  _edge(a, (x, y))
  _edge((x, y), b)
}
// Hollow triangle inheritance head pointing up into (x, y).
#let _inherit-head(x, y) = place(polygon(
  fill: white,
  stroke: 0.75pt + rgb("#000000"),
  (x, y),
  (x + 4.5pt, y + 9pt),
  (x - 4.5pt, y + 9pt),
))
// Filled composition diamond attached at (x, y) extending into dir in ("up", "down", "left", "right").
#let _comp-diamond(x, y, dir) = {
  let l = 9.0pt
  let w = 4.0pt
  let pts = if dir == "up" {
    ((x, y), (x - w, y - l / 2), (x, y - l), (x + w, y - l / 2))
  } else if dir == "down" {
    ((x, y), (x - w, y + l / 2), (x, y + l), (x + w, y + l / 2))
  } else if dir == "left" {
    ((x, y), (x - l / 2, y - w), (x - l, y), (x - l / 2, y + w))
  } else {
    ((x, y), (x + l / 2, y - w), (x + l, y), (x + l / 2, y + w))
  }
  place(polygon(fill: rgb("#000000"), stroke: 0.75pt + rgb("#000000"), ..pts))
}

#let diagram(scale: 100%) = {
  set text(font: ("GOST type A", "Times New Roman"), size: 10.5pt, fill: rgb("#000000"), lang: "be")
  set block(spacing: 0pt)
  let body = box(width: 1870pt, height: 960pt, {
    // =========================================================================
    // 1. EXCEPTION HIERARCHY, CLI SIGNALS, SERVICES & DEPARTMENT (top-left)
    // =========================================================================
    // InventoryException: h = 70.25pt (y = 15..85.25), bottom center (222.5, 85.25)
    _class(135pt, 15pt, 175pt, auto, "«struct»", "InventoryException", false, (), (
      ("+ InventoryException()", false, false),
      ("+ what(): const char*", false, false),
    ), hide-attrs: true)

    // Sub-exceptions: h = 56.75pt (y = 132..188.75)
    _class(15pt, 132pt, 125pt, auto, "«struct»", "FileException", false, (), (
      ("+ FileException()", false, false),
    ), hide-attrs: true)

    _class(152pt, 132pt, 140pt, auto, "«struct»", "ValidationException", false, (), (
      ("+ ValidationException()", false, false),
    ), hide-attrs: true)

    _class(304pt, 132pt, 157pt, auto, "«struct»", "NotFoundException", false, (), (
      ("+ NotFoundException()", false, false),
    ), hide-attrs: true)

    // Inheritance: FileException, ValidationException, NotFoundException -> InventoryException
    _edge((77.5pt, 132pt), (77.5pt, 109pt), (222.5pt, 109pt), (222.5pt, 85.25pt))
    _edge((222pt, 132pt), (222pt, 109pt))
    _edge((382.5pt, 132pt), (382.5pt, 109pt), (222.5pt, 109pt))
    _inherit-head(222.5pt, 85.25pt)

    // CLI types & ComponentFactory (y = 220..291)
    _class(15pt, 220pt, 112pt, auto, "«struct»", "EndOfInput", false, (), (
      ("+ EndOfInput()", false, false),
    ), hide-attrs: true)

    _class(139pt, 220pt, 98pt, auto, "«enumeration»", "Role", false, (
      ("Admin", false, false),
      ("User", false, false),
    ), (), hide-methods: true)

    // ComponentFactory: h = 43.25pt (y = 234..277.25)
    _class(249pt, 234pt, 212pt, auto, none, "ComponentFactory", false, (), (
      ("+ create(): std::unique_ptr<Component>", true, false),
    ), hide-attrs: true)
    // Dependency: ComponentFactory - - -> Component
    _dashed-edge((461pt, 256pt), (495pt, 256pt))
    _arrow-head(495pt, 256pt, "right")

    // Logger & Department (y = 320..404)
    _class(15pt, 320pt, 175pt, auto, none, "Logger", false, (), (
      ("+ set_file(): void", true, false),
      ("+ set_role(): void", true, false),
      ("+ log(): void", true, false),
    ), hide-attrs: true)

    // Menu<Context>: шаблонны клас кансольнага меню (y = 455..625, x = 15..193)
    _class(15pt, 455pt, 178pt, auto, none, "Menu", false, (
      ("- title_: std::string", false, false),
      ("- items_: std::vector<Item>", false, false),
    ), (
      ("+ Menu()", false, false),
      ("+ add(): void", false, false),
      ("+ count(): size_t", false, false),
      ("+ print(): void", false, false),
      ("+ run(): void", false, false),
    ))
    _corner(125pt, 443pt, 68pt, 22pt, "Context")

    // Department: h = 70.25pt (y = 320..390.25)
    _class(296pt, 320pt, 165pt, auto, "«enumeration»", "Department", false, (
      ("Peripheral", false, false),
      ("Internal", false, false),
    ), (), hide-methods: true)
    // Dependency: Component - - -> Department
    _dashed-edge((495pt, 355pt), (461pt, 355pt))
    _arrow-head(461pt, 355pt, "left")

    // =========================================================================
    // 2. COMPONENT HIERARCHY (3 levels, center-left)
    // =========================================================================
    // Component: h = 360.5pt (y = 15..375.5), bottom center (610, 375.5)
    _class(495pt, 15pt, 230pt, auto, none, "Component", true, (
      ("# id_: int", false, false),
      ("# article_: std::string", false, false),
      ("# name_: std::string", false, false),
      ("# manufacturer_: std::string", false, false),
      ("# price_: double", false, false),
      ("# quantity_: int", false, false),
    ), (
      ("+ ~Component()", false, false),
      ("+ id(): int", false, false),
      ("+ article(): const std::string&", false, false),
      ("+ name(): const std::string&", false, false),
      ("+ manufacturer(): const std::string&", false, false),
      ("+ price(): double", false, false),
      ("+ quantity(): int", false, false),
      ("+ total(): double", false, false),
      ("+ category_id(): int {abstract}", false, true),
      ("+ category_name(): std::string {abstract}", false, true),
      ("+ department(): Department {abstract}", false, true),
      ("+ field_names(): std::vector<std::string>", false, false),
      ("+ set_field(): void", false, false),
      ("+ serialize(): void", false, false),
      ("+ deserialize(): void", false, false),
      ("+ print_header(): void", false, false),
      ("+ print_row(): void", false, false),
      ("+ clone(): std::unique_ptr<Component> {abstract}", false, true),
    ))

    // Level 2: abstract intermediate classes (h = 171.5pt, y = 455..626.5)
    _class(213pt, 455pt, 220pt, auto, none, "PeripheralDevice", true, (
      ("# connection_: std::string", false, false),
    ), (
      ("+ department(): Department", false, false),
      ("+ connection(): const std::string&", false, false),
      ("+ set_connection(): void", false, false),
      ("+ field_names(): std::vector<std::string>", false, false),
      ("+ set_field(): void", false, false),
      ("+ serialize(): void", false, false),
      ("+ deserialize(): void", false, false),
      ("+ print_header(): void", false, false),
      ("+ print_row(): void", false, false),
    ))

    _class(754pt, 455pt, 220pt, auto, none, "InternalHardware", true, (
      ("# tdp_: int", false, false),
    ), (
      ("+ department(): Department", false, false),
      ("+ tdp(): int", false, false),
      ("+ set_tdp(): void", false, false),
      ("+ field_names(): std::vector<std::string>", false, false),
      ("+ set_field(): void", false, false),
      ("+ serialize(): void", false, false),
      ("+ deserialize(): void", false, false),
      ("+ print_header(): void", false, false),
      ("+ print_row(): void", false, false),
    ))

    // Inheritance: PeripheralDevice & InternalHardware -> Component
    _edge((323pt, 455pt), (323pt, 416pt), (610pt, 416pt), (610pt, 375.5pt))
    _edge((864pt, 455pt), (864pt, 416pt), (610pt, 416pt))
    _inherit-head(610pt, 375.5pt)

    // Level 3: 5 concrete classes (h = 198.5pt, y = 695..893.5)
    _class(15pt, 695pt, 196pt, auto, none, "Mouse", false, (
      ("- dpi_: int", false, false),
    ), (
      ("+ dpi(): int", false, false),
      ("+ set_dpi(): void", false, false),
      ("+ category_id(): int", false, false),
      ("+ category_name(): std::string", false, false),
      ("+ field_names(): std::vector<std::string>", false, false),
      ("+ set_field(): void", false, false),
      ("+ serialize(): void", false, false),
      ("+ deserialize(): void", false, false),
      ("+ print_header(): void", false, false),
      ("+ print_row(): void", false, false),
      ("+ clone(): std::unique_ptr<Component>", false, false),
    ))

    _class(225pt, 695pt, 196pt, auto, none, "Keyboard", false, (
      ("- switch_type_: std::string", false, false),
    ), (
      ("+ switch_type(): const std::string&", false, false),
      ("+ set_switch_type(): void", false, false),
      ("+ category_id(): int", false, false),
      ("+ category_name(): std::string", false, false),
      ("+ field_names(): std::vector<std::string>", false, false),
      ("+ set_field(): void", false, false),
      ("+ serialize(): void", false, false),
      ("+ deserialize(): void", false, false),
      ("+ print_header(): void", false, false),
      ("+ print_row(): void", false, false),
      ("+ clone(): std::unique_ptr<Component>", false, false),
    ))

    _class(435pt, 695pt, 196pt, auto, none, "Monitor", false, (
      ("- refresh_rate_: int", false, false),
    ), (
      ("+ refresh_rate(): int", false, false),
      ("+ set_refresh_rate(): void", false, false),
      ("+ category_id(): int", false, false),
      ("+ category_name(): std::string", false, false),
      ("+ field_names(): std::vector<std::string>", false, false),
      ("+ set_field(): void", false, false),
      ("+ serialize(): void", false, false),
      ("+ deserialize(): void", false, false),
      ("+ print_header(): void", false, false),
      ("+ print_row(): void", false, false),
      ("+ clone(): std::unique_ptr<Component>", false, false),
    ))

    _class(661pt, 695pt, 196pt, auto, none, "Processor", false, (
      ("- clock_mhz_: int", false, false),
    ), (
      ("+ clock_mhz(): int", false, false),
      ("+ set_clock_mhz(): void", false, false),
      ("+ category_id(): int", false, false),
      ("+ category_name(): std::string", false, false),
      ("+ field_names(): std::vector<std::string>", false, false),
      ("+ set_field(): void", false, false),
      ("+ serialize(): void", false, false),
      ("+ deserialize(): void", false, false),
      ("+ print_header(): void", false, false),
      ("+ print_row(): void", false, false),
      ("+ clone(): std::unique_ptr<Component>", false, false),
    ))

    _class(871pt, 695pt, 196pt, auto, none, "RAM", false, (
      ("- capacity_gb_: int", false, false),
    ), (
      ("+ capacity_gb(): int", false, false),
      ("+ set_capacity_gb(): void", false, false),
      ("+ category_id(): int", false, false),
      ("+ category_name(): std::string", false, false),
      ("+ field_names(): std::vector<std::string>", false, false),
      ("+ set_field(): void", false, false),
      ("+ serialize(): void", false, false),
      ("+ deserialize(): void", false, false),
      ("+ print_header(): void", false, false),
      ("+ print_row(): void", false, false),
      ("+ clone(): std::unique_ptr<Component>", false, false),
    ))

    // Inheritance: Mouse, Keyboard, Monitor -> PeripheralDevice (bottom center 323, 626.5)
    _edge((113pt, 695pt), (113pt, 661pt), (323pt, 661pt), (323pt, 626.5pt))
    _edge((323pt, 695pt), (323pt, 661pt))
    _edge((533pt, 695pt), (533pt, 661pt), (323pt, 661pt))
    _inherit-head(323pt, 626.5pt)

    // Inheritance: Processor, RAM -> InternalHardware (bottom center 864, 626.5)
    _edge((759pt, 695pt), (759pt, 661pt), (864pt, 661pt), (864pt, 626.5pt))
    _edge((969pt, 695pt), (969pt, 661pt), (864pt, 661pt))
    _inherit-head(864pt, 626.5pt)

    // =========================================================================
    // 3. DOMAIN BRIDGE TYPES (SkuRecord, CategoryInfo, SortKey)
    // =========================================================================
    // SkuRecord: h = 104pt (y = 44..148)
    _class(805pt, 44pt, 190pt, auto, "«struct»", "SkuRecord", false, (
      ("+ article: std::string", false, false),
      ("+ component: const Component*", false, false),
    ), (
      ("+ operator<(): bool", false, false),
      ("+ operator==(): bool", false, false),
    ))
    // Association: SkuRecord ——> Component
    _edge((805pt, 96pt), (725pt, 96pt))
    _arrow-head(725pt, 96pt, "left")

    // CategoryInfo: h = 83.75pt (y = 168..251.75)
    _class(805pt, 168pt, 190pt, auto, "«struct»", "CategoryInfo", false, (
      ("+ id: int", false, false),
      ("+ name: std::string", false, false),
      ("+ file: std::string", false, false),
    ), (), hide-methods: true)

    // SortKey: h = 97.25pt (y = 272..369.25)
    _class(805pt, 272pt, 190pt, auto, "«enumeration»", "SortKey", false, (
      ("Price", false, false),
      ("Name", false, false),
      ("Quantity", false, false),
      ("TotalValue", false, false),
    ), (), hide-methods: true)

    // =========================================================================
    // 4. COMMAND HIERARCHY (top-right)
    // =========================================================================
    // Command: h = 83.75pt (y = 15..98.75), bottom center (1482.5, 98.75)
    _class(1390pt, 15pt, 185pt, auto, none, "Command", true, (), (
      ("+ ~Command()", false, false),
      ("+ execute(): void {abstract}", false, true),
      ("+ undo(): void {abstract}", false, true),
      ("+ description(): std::string {abstract}", false, true),
    ), hide-attrs: true)

    // Concrete commands (y = 150..321.5)
    _class(1155pt, 150pt, 200pt, auto, none, "AddCommand", false, (
      ("- items_: Items&", false, false),
      ("- item_: std::unique_ptr<Component>", false, false),
      ("- article_: std::string", false, false),
    ), (
      ("+ AddCommand()", false, false),
      ("+ execute(): void", false, false),
      ("+ undo(): void", false, false),
      ("+ description(): std::string", false, false),
    ))

    _class(1380pt, 150pt, 205pt, auto, none, "EditCommand", false, (
      ("- items_: Items&", false, false),
      ("- index_: size_t", false, false),
      ("- field_: int", false, false),
      ("- value_: std::string", false, false),
      ("- article_: std::string", false, false),
      ("- old_: std::unique_ptr<Component>", false, false),
    ), (
      ("+ EditCommand()", false, false),
      ("+ execute(): void", false, false),
      ("+ undo(): void", false, false),
      ("+ description(): std::string", false, false),
    ))

    _class(1610pt, 150pt, 205pt, auto, none, "RemoveCommand", false, (
      ("- items_: Items&", false, false),
      ("- index_: size_t", false, false),
      ("- article_: std::string", false, false),
      ("- removed_: std::unique_ptr<Component>", false, false),
    ), (
      ("+ RemoveCommand()", false, false),
      ("+ execute(): void", false, false),
      ("+ undo(): void", false, false),
      ("+ description(): std::string", false, false),
    ))

    // Inheritance: AddCommand, EditCommand, RemoveCommand -> Command
    _edge((1255pt, 150pt), (1255pt, 125pt), (1482.5pt, 125pt), (1482.5pt, 98.75pt))
    _edge((1482.5pt, 150pt), (1482.5pt, 125pt))
    _edge((1712.5pt, 150pt), (1712.5pt, 125pt), (1482.5pt, 125pt))
    _inherit-head(1482.5pt, 98.75pt)

    // =========================================================================
    // 5. INVENTORY MANAGER & TEMPLATE CONTAINERS + NESTED TYPES (bottom-right)
    // =========================================================================
    // InventoryManager: h = ~549pt (y = 385..934)
    _class(1120pt, 385pt, 245pt, auto, none, "InventoryManager", false, (
      ("- dir_: std::string", false, false),
      ("- items_: Items", false, false),
      ("- categories_: std::map<int, CategoryInfo>", false, false),
      ("- history_: std::stack<std::unique_ptr<Command>>", false, false),
      ("- redo_: std::stack<std::unique_ptr<Command>>", false, false),
      ("- modified_: bool", false, false),
      ("- sku_tree_: BinaryTree<SkuRecord>", false, false),
    ), (
      ("- path(): std::string", false, false),
      ("- has_article(): bool", false, false),
      ("- index_of(): size_t", false, false),
      ("- push_done(): void", false, false),
      ("- rebuild_tree(): void", false, false),
      ("+ InventoryManager()", false, false),
      ("+ load_all(): size_t", false, false),
      ("+ save_all(): void", false, false),
      ("+ next_id(): int", false, false),
      ("+ categories(): const std::map<...>&", false, false),
      ("+ add(): void", false, false),
      ("+ remove(): void", false, false),
      ("+ edit(): void", false, false),
      ("+ undo(): void", false, false),
      ("+ redo(): void", false, false),
      ("+ find_by_article(): const Component&", false, false),
      ("+ find_by_article_bst(): const Component*", false, false),
      ("+ display_sku_tree(): void", false, false),
      ("+ all(): std::vector<const Component*>", false, false),
      ("+ filter_by_category(): std::vector<...>", false, false),
      ("+ filter_by_department(): std::vector<...>", false, false),
      ("+ filter_low_stock(): std::vector<...>", false, false),
      ("+ filter_by_attributes(): std::vector<...>", false, false),
      ("+ search_by_manufacturer(): std::vector<...>", false, false),
      ("+ search_by_name(): std::vector<...>", false, false),
      ("+ search_by_price(): std::vector<...>", false, false),
      ("+ sorted(): std::vector<const Component*>", false, false),
      ("+ write_report(): void", false, false),
      ("+ size(): size_t", false, false),
      ("+ can_undo(): bool", false, false),
      ("+ can_redo(): bool", false, false),
      ("+ modified(): bool", false, false),
    ))

    // Non-crossing nested L-connections on the left/top of InventoryManager:
    // (a) InventoryManager ◆—> Command (via x = 1132, left of AddCommand)
    _comp-diamond(1132pt, 385pt, "up")
    _edge((1132pt, 376pt), (1132pt, 57pt), (1390pt, 57pt))
    _arrow-head(1390pt, 57pt, "right")

    // (b) InventoryManager ◆—> Component (innermost x = 1102, above SkuRecord)
    _comp-diamond(1120pt, 396pt, "left")
    _edge((1111pt, 396pt), (1102pt, 396pt), (1102pt, 24pt), (725pt, 24pt))
    _arrow-head(725pt, 24pt, "left")

    // (c) InventoryManager - - -> SkuRecord (x = 1080)
    _dashed-edge((1120pt, 416pt), (1080pt, 416pt), (1080pt, 96pt), (995pt, 96pt))
    _arrow-head(995pt, 96pt, "left")

    // (d) InventoryManager ◆—> CategoryInfo (x = 1058)
    _comp-diamond(1120pt, 436pt, "left")
    _edge((1111pt, 436pt), (1058pt, 436pt), (1058pt, 210pt), (995pt, 210pt))
    _arrow-head(995pt, 210pt, "left")

    // (e) InventoryManager - - -> SortKey (outermost x = 1036)
    _dashed-edge((1120pt, 456pt), (1036pt, 456pt), (1036pt, 321pt), (995pt, 321pt))
    _arrow-head(995pt, 321pt, "left")

    // BinaryTree<T>: h = 279.5pt (y = 405..684.5)
    _class(1420pt, 405pt, 185pt, auto, none, "BinaryTree", false, (
      ("- root: Node*", false, false),
      ("- count: int", false, false),
    ), (
      ("- copyNode(): Node*", false, false),
      ("- clearNode(): void", false, false),
      ("- insertNode(): Node*", false, false),
      ("- findMin(): Node*", false, false),
      ("- removeNode(): Node*", false, false),
      ("- findNode(): const Node*", false, false),
      ("+ BinaryTree()", false, false),
      ("+ ~BinaryTree()", false, false),
      ("+ operator=(): BinaryTree&", false, false),
      ("+ add(): bool", false, false),
      ("+ remove(): bool", false, false),
      ("+ find(): const T*", false, false),
      ("+ print(): void", false, false),
      ("+ clear(): void", false, false),
      ("+ size(): int", false, false),
      ("+ isEmpty(): bool", false, false),
    ))
    _corner(1550pt, 390pt, 62pt, 22pt, "T")

    // Node (nested struct of BinaryTree<T>): h = 104pt (y = 740..844)
    _class(1420pt, 740pt, 185pt, auto, "«struct»", "Node", false, (
      ("+ data: T", false, false),
      ("+ left: Node*", false, false),
      ("+ right: Node*", false, false),
    ), (
      ("+ Node()", false, false),
    ))
    // Composition: BinaryTree ◆—> Node
    _comp-diamond(1512.5pt, 684.5pt, "down")
    _edge((1512.5pt, 693.5pt), (1512.5pt, 740pt))
    _arrow-head(1512.5pt, 740pt, "down")

    // Self-association on Node (left, right pointers)
    _edge((1482pt, 844pt), (1482pt, 868pt), (1543pt, 868pt), (1543pt, 844pt))
    _arrow-head(1543pt, 844pt, "up")

    // Composition: InventoryManager ◆—> BinaryTree
    _comp-diamond(1365pt, 520pt, "right")
    _edge((1374pt, 520pt), (1420pt, 520pt))
    _arrow-head(1420pt, 520pt, "right")

    // VectorContainer<T>: h = 252.5pt (y = 405..657.5)
    _class(1655pt, 405pt, 190pt, auto, none, "VectorContainer", false, (
      ("- data_: T*", false, false),
      ("- size_: size_t", false, false),
      ("- cap_: size_t", false, false),
    ), (
      ("- reserve(): void", false, false),
      ("+ VectorContainer()", false, false),
      ("+ ~VectorContainer()", false, false),
      ("+ operator=(): VectorContainer&", false, false),
      ("+ push_back(): void", false, false),
      ("+ insert(): void", false, false),
      ("+ erase(): T", false, false),
      ("+ operator[](): T&", false, false),
      ("+ size(): size_t", false, false),
      ("+ empty(): bool", false, false),
      ("+ data(): T*", false, false),
      ("+ begin(): Iterator", false, false),
      ("+ end(): Iterator", false, false),
    ))
    _corner(1790pt, 390pt, 62pt, 22pt, "T")

    // BasicIterator<U> (nested iterator of VectorContainer<T>): h = 131pt (y = 735..866)
    _class(1655pt, 735pt, 190pt, auto, none, "BasicIterator", false, (
      ("- p_: U*", false, false),
    ), (
      ("+ BasicIterator()", false, false),
      ("+ operator*(): U&", false, false),
      ("+ operator->(): U*", false, false),
      ("+ operator++(): BasicIterator&", false, false),
      ("+ operator==(): bool", false, false),
      ("+ operator!=(): bool", false, false),
    ))
    _corner(1790pt, 720pt, 62pt, 22pt, "U")

    // Dependency: VectorContainer - - -> BasicIterator
    _dashed-edge((1720pt, 657.5pt), (1720pt, 735pt))
    _arrow-head(1720pt, 735pt, "down")

    // Composition: InventoryManager ◆—> VectorContainer (via open channel y = 360)
    _comp-diamond(1340pt, 385pt, "up")
    _edge((1340pt, 376pt), (1340pt, 360pt), (1720pt, 360pt), (1720pt, 405pt))
    _arrow-head(1720pt, 405pt, "down")
  })
  layout(_ => {
    let m = measure(body)
    box(width: m.width * scale, height: m.height * scale, clip: true,
      place(top + left, std.scale(scale, origin: top + left, body)))
  })
}
