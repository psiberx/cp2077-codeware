public func Cast(value: CName) -> Uint64 = NameToHash(value)
public func Cast(value: Uint64) -> CName = HashToName(value)

public func Cast(value: CRUID) -> Uint64 = CRUIDToHash(value)
public func Cast(value: Uint64) -> CRUID = HashToCRUID(value)

public func Cast(value: EntityID) -> Uint64 = EntityID.ToHash(value)
public func Cast(value: Uint64) -> EntityID = EntityID.FromHash(value)

public func Cast(value: NodeRef) -> Uint64 = NodeRefToHash(value)
public func Cast(value: Uint64) -> NodeRef = HashToNodeRef(value)

public func Cast(value: NodeRef) -> EntityID = EntityID.FromHash(NodeRefToHash(value))
public func Cast(value: EntityID) -> NodeRef = HashToNodeRef(EntityID.ToHash(value))

public func Cast(value: TweakDBID) -> Uint64 = TDBID.ToNumber(value)
public func Cast(value: Uint64) -> TweakDBID = TDBID.FromNumber(value)

public func Cast(value: String) -> NodeRef = CreateNodeRef(value)

public func Cast(value: LocalizationString) -> String = ExtractLocalizationString(value)
public func Cast(value: String) -> LocalizationString = CreateLocalizationString(value)

public func Cast(value: ResourceAsyncRef) -> ResRef = ResourceAsyncRef.GetPath(value)
public func Cast(value: ResRef) -> ResourceAsyncRef = ResourceAsyncRef.FromPath(value)
