#set($form_action="update")
<div id="dialog-form-update" title="Aktualisierung bestätigen">
<form id="form-update" method="POST" action="update-action.vm">
<input type="hidden" id="key" name="key">
#if ($viaprofile)
<input type="hidden" id="profile" name="profile" value="$!params.profile">
#end
<p><span class="ui-icon ui-icon-alert" style="float: left; margin: 0 7px 20px 0;"></span>
#if($viaprofile)
Alle Repositories des ausgewählten Profils werden aktualisiert.
#else
Die ausgewählten Repositorys werden vom Vorgänger aktualisiert.
<p id="repoCount"></p>
#end
Dieser Vorgang lässt sich nicht rückgängig machen.</p>
<p>Bitte bestätigen Sie die Aktualisierung.</p>
</form>
</div>
<script type="text/javascript">
function form_update_load(o) {
#if(!$viaprofile)
	var rows = grid.getSelectedRows().toSorted();
	var repoids = [];

	for(const r of rows) {
		repoids.push(dataView.getItem(r).id);
	}

	$("#repoCount").text(repoids.length + " Repository"
		+ (repoids.length != 1 ? "s": "")
		+ " ausgewählt.");

	$("input#key").val(o.id);
#end
}
#if($viaprofile)
	#js_form_submit("update", "repos", "id", "profile=$params.profile")
#else
function form_${form_action}_submit() {
	var rows = grid.getSelectedRows().toSorted();
	var repoids = [];

	for(const r of rows) {
		repoids.push(dataView.getItem(r).id);
	}

	$.post("$root/$module/${form_action}-action.vm",
		{ "key[]": repoids })
	.done(function() {
		updateTaskStatus(true);
		forceRefresh();
	})
	.fail(function() {
		alert("POST error");
	});
}
#end
</script>
